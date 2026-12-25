#pragma once
#include <mpp/core/pluginloader.hpp>
#include <mpp/core/plugin.hpp>
#include <functional>
#include <iostream>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

namespace mpp {

class PluginFactory final
{
public:
    template <typename T>
    static std::shared_ptr<T> create(const std::string& env, const std::string& mod, const std::string& pluginDir, const std::function<void(T*)>& handler)
    {
        const char* envir = std::getenv(env.c_str());
        if(!envir) {
            envir = std::getenv("MPP_PLUGIN_DIR");
        }

        std::string dir = pluginDir;
        if(envir) {
            dir = envir;
        }

        if(dir.empty()) {
            return nullptr;
        }
         
    #ifdef MPP_WIN_OS
        std::vector<std::string> patterns = {".dll"};
    #else 
        std::vector<std::string> patterns = {".so"};
    #endif

        auto pathList = scan(dir, patterns);
        if(pathList.empty()) {
            return nullptr;
        }

        for(const auto& path : pathList) {
            std::string errorString;
            auto loader = PluginLoader::gen(path, mod, errorString);
            if(!loader) {
                std::cerr << errorString << "\n";
                continue;
            }

            auto ins = loader->instantiate();
            if(!ins || !ins->query<T>()) {
                continue;
            }

            auto plugin = std::static_pointer_cast<T>(ins);
            if(handler) {
                handler(plugin.get());
            }

            return plugin;
        }

        return nullptr;
    }

    static std::vector<std::string> scan(const std::string& dir, const std::vector<std::string>& patterns, bool recurse = true);
};
}