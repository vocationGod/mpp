#pragma once
#include <mpp/core/export.hpp>
#include <memory>
#include <string>

namespace mpp {

class Plugin;
class MPP_API PluginLoader final
{
public:
    explicit PluginLoader(const std::string& fileName, const std::string& moduleName = "");
    ~PluginLoader();

    PluginLoader(PluginLoader&&) = delete;
    PluginLoader(const PluginLoader&) = delete;

    PluginLoader& operator=(PluginLoader&&) = delete;
    PluginLoader& operator=(const PluginLoader&) = delete;

public:
    bool load();
    bool unload();
    bool isLoaded() const;

    std::string fileName() const;
    void setFileName(const std::string& fileName);

    std::string moduleName() const;
    void setModuleName(const std::string& moduleName);

    std::string errorString() const;

    std::shared_ptr<mpp::Plugin> instantiate();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}