#include "DirectoryScanner-2.h"
#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include  <filesystem>

namespace fs = std::filesystem;

/*构造函数的实现*/
DirectoryScanner::DirectoryScanner(ScanMode mode)noexcept:mode_(mode){}

/*清空扫描的数据*/
void DirectoryScanner::reset()noexcept{
    files_.clear();
    fileCount_ = 0;
    totalSize_ = 0;

}

/*递归扫描所有的文件和目录*/
void DirectoryScanner::scan(const fs::path &root){
    //路径排查
    if(!fs::exists(root)){
        throw fs::filesystem_error(
            "Path does not exits",
            root,
            std::make_error_code(std::errc::no_such_file_or_directory)
        );
    }

    //重置扫描状态
    reset();

    //递归遍历
    try{
        for(auto && entry :fs::recursive_directory_iterator(
            root
        )){
            processEntry(entry);
        }
    }catch(const fs::filesystem_error&e){
        std::cerr << "[WARN]" << e.what() << "\n";
        throw;
    }
}

/*处理一个目录项*/
void DirectoryScanner::processEntry(const fs::directory_entry&entry){

    FileInfo info;
    info.path=entry.path();
    const auto status = entry.status();
    info.type = status.type();

    //仅统计普通文件大小
    if(fs::is_regular_file(status)){
        try{
            info.size = fs::file_size(entry);
            totalSize_ += info.size;
            ++fileCount_;
        }catch(...){
            info.size = 0;
        }
    }

    //根据扫描的结果决定是否保存
    if(mode_==ScanMode::Full){
        files_.push_back(std::move(info));
    }
}

/*找出所有扩展名为指定后缀的普通文件*/
std::vector<fs::path>DirectoryScanner::findByExtension(std::string ext)const{
    //空扩展名保护
    if(ext.empty())
        return {};

    //统一扩展名格式
    if(ext.front()!='.'){
        ext.insert(ext.begin(), '.');
    }

    //准备结果容器
    std::vector<fs::path> result;

    //遍历已经扫描的文件列表
    for(const auto&f:files_){

        //将非普通文件全部过滤
        if(f.type==fs::file_type::regular&&f.path.extension()==ext){
            result.push_back(f.path);
        }
    }

    return result;
}

/*一字节为单位的整数大小的文件可以转为人类可读模式*/
std::string DirectoryScanner::formatSize(std::uintmax_t bytes){
    //单位数组
    constexpr const char *units[] = {"B", "KB", "MB", "GB", "TB"};

    //转化为浮点数
    double size = static_cast<double>(bytes);
    std::size_t i = 0;
    while(size>=1024&&i+1<std::size(units)){
        size /=  1024;
        ++i;
    }

    //字符串格式输出
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << size << ' ' << units[i];

    return oss.str();
}

/*使用人类可读的模式打印当前文件扫描结果的统计摘要，包括文件数量和总大小*/
void DirectoryScanner::printSummary()const{
    std::cout << "\n===Summary===\n";

    //打印文件的数量
    std::cout << "Files: " << fileCount_ << std::endl;
    //打印文件的总大小
    std::cout << "TotalSize: " << formatSize(totalSize_) << std::endl;

    //区分是普通文件、目录还是其他
    std::size_t file = 0, dir = 0, others = 0;
    for(const auto f:files_){
        if(f.type==fs::file_type::regular)
            ++file;
        else if(f.type==fs::file_type::directory)
            ++dir;
        else
            ++others;
    }

    std::cout << "Files: " << file<<std::endl;
    std::cout << "Directory: " << dir << std::endl;
    std::cout << "Other: " << others << std::endl;

}

/*打印扫描文件的列表，最多限制输出maxItems个文件，并对不同的文件类型使用不同的标识*/
void DirectoryScanner::printFiles(std::size_t maxItems)const{
    std::cout << "\n===Files===\n";

    std::size_t count = 0;
    for(const auto&f:files_){
        if(count++>=maxItems)
            break;
        std::string type;

        switch(f.type){
            case fs::file_type::directory:
                type = "[DIR]";
                break;

            case fs::file_type::regular:
                    type = "[FIALE]";
                    break;

            default:
                        type = "[OTHER]";
                    }

        //格式化输出
                    std::cout << std::left
                              << std::setw(50) << f.path.filename().string()
                              << std::setw(10) << type
                              << (f.type == fs::file_type::regular ? formatSize(f.size) : " ")
                              << std::endl;
    }
}
