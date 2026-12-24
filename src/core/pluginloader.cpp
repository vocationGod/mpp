#include "pluginloader.hpp"
#include "plugin.hpp"

class mpp::PluginLoader::Private 
{
    friend class PluginLoader;
private:
    /** 库文件路径 */
    std::string fileName = "";

    /** 模块名称 */
    std::string moduleName = "";

    /** 错误信息 */
    std::string errorString = "";
};

mpp::PluginLoader::PluginLoader(const std::string &fileName, const std::string &moduleName)
    : d(std::unique_ptr<Private>(new Private()))
{
    /** 库文件路径 */
    setFileName(fileName);

    /** 模块名称 */
    setModuleName(moduleName);
}

mpp::PluginLoader::~PluginLoader()
{
    if(isLoaded()) {
        unload();
    }
}

bool mpp::PluginLoader::load()
{
    return false;
}

bool mpp::PluginLoader::unload()
{
    return false;
}

bool mpp::PluginLoader::isLoaded() const
{
    return false;
}

std::string mpp::PluginLoader::fileName() const
{
    return d->fileName;
}

void mpp::PluginLoader::setFileName(const std::string &fileName)
{
    d->fileName = fileName;
}

std::string mpp::PluginLoader::moduleName() const
{
    return d->moduleName;
}

void mpp::PluginLoader::setModuleName(const std::string &moduleName)
{
    d->moduleName = moduleName;
}

std::string mpp::PluginLoader::errorString() const
{
    return d->errorString;
}

std::shared_ptr<mpp::Plugin> mpp::PluginLoader::instantiate()
{
    return std::shared_ptr<mpp::Plugin>();
}
