#include "Factory.hpp"
#include <filesystem>
#include <algorithm>

/** 先用c++17的标准库实现，海思可能不支持c++17 */
std::vector<std::string> mpp::Factory::scan(const std::string &dir, const std::string &pattern, bool recurse)
{
    std::error_code code;
    std::vector<std::string> pathList;
    auto push_back = [&](const std::filesystem::directory_entry& entry) {
        if(entry.is_regular_file(code) && entry.path().extension() == pattern) {
            pathList.push_back(entry.path().string());
        }
    };

    auto options = std::filesystem::directory_options::skip_permission_denied;
    if(recurse) {
        for(auto& entry : std::filesystem::recursive_directory_iterator(dir, options, code)) {
            push_back(entry);
        }
    }else {
        for(auto& entry : std::filesystem::directory_iterator(dir, options, code)) {
            push_back(entry);
        }
    }

    std::sort(pathList.begin(), pathList.end());
    return pathList;
}