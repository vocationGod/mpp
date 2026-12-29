#pragma once
#include <PluginLoader.hpp>
#include <functional>
#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>

namespace mpp {
class Factory final
{
public:
    template <typename IFace>
    static std::shared_ptr<IFace> generate(const std::string& envir, const std::string& mod, std::function<void(IFace*)> setter)
    {
        const char* env = std::getenv(envir.c_str());
        if(!env) {
            env = std::getenv("MPP_PLUGIN_DIR");
        }

        std::string dir = (env ? env : "./plugins");
        if(dir.empty()) {
            return nullptr;
        }

    #ifdef MPP_WIN_OS
        std::string pattern = ".dll";
    #else 
        std::string pattern = ".so";
    #endif

        for(auto path : scan(dir, pattern)) {
            std::string errorString;
            auto loader = PluginLoader::generate(path, mod, errorString);
            if(!loader) {
                std::cerr << "error:" << errorString << "\n";
                continue;
            }

            auto ins = loader->instantiate<IFace>();
            if(!ins) {
                continue;
            }

            if(setter) {
                setter(ins.get());
            }

            return ins;
        }

        return nullptr;
    }

    static std::vector<std::string> scan(const std::string& dir, const std::string& pattern, bool recurse = true);
};
}