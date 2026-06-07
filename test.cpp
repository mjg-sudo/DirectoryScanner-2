#include <iostream>
#include <filesystem>
#include "DirectoryScanner-2.h"

namespace fs = std::filesystem;

int main(){

    std::cout << "当前目录: " << fs::current_path() << "\n";
    std::cout << ".gitignore 存在: "
          << (fs::exists(".gitignore") ? "是" : "否") << "\n";


    try{
        DirectoryScanner scanner(DirectoryScanner::ScanMode::Full);
        scanner.scan(fs::current_path());
        scanner.printFiles(10);
        scanner.printSummary();

        auto copFiles = scanner.findByExtension("cpp");
        std::cout << "\n Found .cpp Files" << copFiles.size() << std::endl;


    }catch(const std::exception &e){
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return 0;
}
