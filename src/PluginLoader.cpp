#include "PluginLoader.hpp"
#include "Library.hpp"

class mpp::PluginLoader::Private
{
    friend class PluginLoader;
private:
    /** 库 */
    std::unique_ptr<Library> library;

    /** 模块 */
    std::string mod;
};

std::shared_ptr<mpp::PluginLoader> mpp::PluginLoader::generate(const std::string &path, const std::string &mod, std::string &errorString)
{
    auto pluginLoader = std::shared_ptr<PluginLoader>(new PluginLoader(path, mod));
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

void *mpp::PluginLoader::resolve(const char *symbol)
{
    return (d && d->library && d->library->isLoaded()) ? d->library->resolve(symbol) : nullptr;
}

std::string mpp::PluginLoader::errorString() const
{
    return d->library->errorString();
}

mpp::PluginLoader::PluginLoader(const std::string &path, const std::string &mod)
    : d(std::unique_ptr<Private>(new Private()))
{
    d->mod     = mod;
    d->library = std::unique_ptr<Library>(new Library(path));
}