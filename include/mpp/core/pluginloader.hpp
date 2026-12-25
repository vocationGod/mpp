#pragma once
#include <mpp/core/export.hpp>
#include <memory>
#include <string>

namespace mpp {

class Plugin;
class MPP_API PluginLoader final : public std::enable_shared_from_this<PluginLoader>
{
public:
    static std::shared_ptr<mpp::PluginLoader> gen(const std::string& path, const std::string& mod, std::string& errorString);
    ~PluginLoader();

public:
    std::string mod() const;
    void setMod(const std::string& mod);

    std::string errorString() const;
    std::shared_ptr<mpp::Plugin> instantiate();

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