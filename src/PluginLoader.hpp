#pragma once
#include <Compiler.hpp>
#include <memory>
#include <string>

namespace mpp {
class PluginLoader final : public std::enable_shared_from_this<PluginLoader>
{
public:
    static std::shared_ptr<PluginLoader> generate(const std::string& path, const std::string& mod, std::string& errorString);
    ~PluginLoader();

public:
    std::string mod() const;
    void setMod(const std::string& mod);

    void* resolve(const char *symbol);

    std::string errorString() const;

    template <typename IFace> 
    std::shared_ptr<IFace> instantiate()
    {
        using typeinfostr_t  = const char*(*)();
        using destructor_t   = void(*)(IFace*);
        using constructor_t  = IFace*(*)();
        
        auto type = mod();
        if(!type.empty()) {
            auto typeinfostr = reinterpret_cast<typeinfostr_t>(resolve(MPP_STR(MPP_REGISTER_TYPEINFO)));
            if(!typeinfostr) {
                return nullptr;
            }

            auto mod = typeinfostr();
            if(!mod) {
                return nullptr;
            }

            if(mod != type) {
                return nullptr;
            }
        }

        auto constructor = reinterpret_cast<constructor_t>(resolve(MPP_STR(MPP_REGISTER_CONSTRUCTOR)));
        auto destructor  = reinterpret_cast<destructor_t>(resolve(MPP_STR(MPP_REGISTER_DESTRUCTOR)));
        if(!constructor || !destructor) {
            return nullptr;
        }

        auto plugin = constructor();
        if(!plugin) {
            return nullptr;
        }

        auto self = shared_from_this();
        return std::shared_ptr<IFace>(plugin, [self, destructor](IFace* plugin){ destructor(plugin); });
    }

protected:
    explicit PluginLoader(const std::string& path, const std::string& mod);

    PluginLoader(PluginLoader&&) = delete;
    PluginLoader(const PluginLoader&) = delete;

    PluginLoader& operator=(PluginLoader&&) = delete;
    PluginLoader& operator=(const PluginLoader&) = delete;

private:
    class Private;
    std::unique_ptr<Private> d;
};
}