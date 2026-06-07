#ifndef DIRECTORY_SCANNER_V2_H
#define DIRECTORY_SCANNER_V2_H

#include <iostream>
#include <string>
#include <filesystem>
#include <sstream>
#include <functional>
#include <vector>

namespace fs = std::filesystem;

class DirectoryScanner{

    public:
    struct FileInfo{
        fs::path path;
        std::size_t size{0};
        fs::file_type type{fs::file_type::none};
    };

    enum class ScanMode
    {
        Full,//保存文件列表
        StatisticsOnly //仅统计
    };

    DirectoryScanner() = default;
    explicit DirectoryScanner(ScanMode mode) noexcept;

    //===核心接口
    void scan(const fs::path &root);
    void reset() noexcept;

    //===查询接口
    [[nodiscard]] std::size_t fileCount() const noexcept { return fileCount_; };
    [[nodiscard]] std::uintmax_t totalSize() const noexcept { return totalSize_; };
    [[nodiscard]] const std::vector<FileInfo> &files() const noexcept { return files_; };

    //===过滤
    [[nodiscard]]
    std::vector<fs::path> findByExtension(std::string ext) const;

    //===输出
    void printSummary() const;
    void printFiles(std::size_t maxItems = 20) const;

private:

    //===策略函数
    void processEntry(const fs::directory_entry &entry);

    //==工具
    static std::string formatSize(std::uintmax_t bytes);

private:

    ScanMode mode_{ScanMode::Full};

    std::vector<FileInfo> files_;
    std::size_t fileCount_{0};
    std::uintmax_t totalSize_{0};
};

#endif
