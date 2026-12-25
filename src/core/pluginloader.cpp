#include "pluginloader.hpp"
#include "library.hpp"

class mpp::PluginLoader::Private
{
    friend class PluginLoader;
private:
    /** 库 */
    std::unique_ptr<Library> library;

    /** 模块 */
    std::string mod;
};

std::shared_ptr<mpp::PluginLoader> mpp::PluginLoader::gen(const std::string &path, const std::string &mod, std::string &errorString)
{
    auto pluginLoader = std::shared_ptr<mpp::PluginLoader>(new PluginLoader(path, mod));
    if(!pluginLoader->d->library->load()) {
        errorString = pluginLoader->d->library->errorString();
        return nullptr;
    }

    errorString = "";
    return pluginLoader;
}

mpp::PluginLoader::~PluginLoader()
{
    d->library = nullptr;
}

std::string mpp::PluginLoader::mod() const
{
    return d->mod;
}

void mpp::PluginLoader::setMod(const std::string &mod)
{
    d->mod = mod;
}

std::string mpp::PluginLoader::errorString() const
{
    return d->library->errorString();
}

std::shared_ptr<mpp::Plugin> mpp::PluginLoader::instantiate()
{   
    using MPPTypeMod_t      = const char*(*)();
    using MPPTypeNew_t      = mpp::Plugin*(*)();
    using MPPTypeDelete_t   = void(*)(mpp::Plugin*);

    if(!d->mod.empty()) {
        auto MPPTypeMod = reinterpret_cast<MPPTypeMod_t>(d->library->resolve("MPPTypeMod"));
        if(!MPPTypeMod) {
            return nullptr;
        }

        auto mod = MPPTypeMod();
        if(!mod) {
            return nullptr;
        }

        if(mod != d->mod) {
            return nullptr;
        }
    }

    auto MPPTypeNew    = reinterpret_cast<MPPTypeNew_t>(d->library->resolve("MPPTypeNew"));
    auto MPPTypeDelete = reinterpret_cast<MPPTypeDelete_t>(d->library->resolve("MPPTypeDelete"));
    if(!MPPTypeNew || !MPPTypeDelete) {
        return nullptr;
    }

    auto plugin = MPPTypeNew();
    if(!plugin) {
        return nullptr;
    }

    auto self = shared_from_this();
    return std::shared_ptr<Plugin>(plugin, [self, MPPTypeDelete](Plugin* plugin){ MPPTypeDelete(plugin); });
}

mpp::PluginLoader::PluginLoader(const std::string &path, const std::string &mod)
    : d(std::unique_ptr<Private>(new Private()))
{
    d->mod     = mod;
    d->library = std::unique_ptr<Library>(new Library(path));
}
