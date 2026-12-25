#pragma once
#include <mpp/core/plugin.hpp>
#include <mpp/core/format.hpp>
#include <memory>
#include <string>

namespace mpp {

class Frame;
class MPP_API Camera : public Plugin
{
public:
    static std::shared_ptr<mpp::Camera> gen(const std::string& devname, int width, int height, Format format, int capacity = 5, const std::string& pluginDir = "./plugins");
    ~Camera();

public:
    bool start();
    void stop();

    int descriptor() const;
    bool isRunning() const;

    int width() const;
    int height() const;
    int capacity() const;

    mpp::Format format() const;
    std::string devname() const;

    std::shared_ptr<mpp::Frame> acquire(int timeout = -1);

protected:
    virtual bool resume() = 0;
    virtual void pause() = 0;

    virtual int notifier() const;
    virtual std::shared_ptr<mpp::Frame> recv(int timeout) = 0;

protected:
    explicit Camera();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}

#ifdef MPP_CAMERA_MOD
#undef MPP_CAMERA_MOD
#endif
#define MPP_CAMERA_MOD "VI"

#ifdef MPP_CAMERA_IID
#undef MPP_CAMERA_IID
#endif
#define MPP_CAMERA_IID "mpp.plugins.camera"
MPP_DECLARE_INTERFACE(mpp::Camera, MPP_CAMERA_IID)