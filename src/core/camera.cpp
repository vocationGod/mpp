#include "camera.hpp"
#include "pluginfactory.hpp"
#include "frame.hpp"

class mpp::Camera::Private
{
    friend class Camera;
private:
    /** 尺寸 */
    int width  = 0;
    int height = 0;

    /** 队列深度 */
    int capacity = 0;

    /** 帧格式 */
    mpp::Format format = mpp::Format::NONE;

    /** 设备号 */
    std::string devname;

    /** 状态 */
    bool isRunning = false;
};

std::shared_ptr<mpp::Camera> mpp::Camera::gen(const std::string &devname, int width, int height, Format format, int capacity, const std::string &pluginDir)
{
    if(devname.empty() || (capacity < 2) || (width <= 0) || (height <= 0)|| (format == Format::NONE)) {
        return nullptr;
    }

    return PluginFactory::create<Camera>("MPP_PLUGIN_CAMERA_DIR", MPP_CAMERA_MOD, pluginDir, [&](Camera* camera){
        camera->d->width     =   width;
        camera->d->height    =   height;
        camera->d->format    =   format;
        camera->d->capacity  =   capacity;
        camera->d->devname   =   devname;
    });
}

mpp::Camera::~Camera()
{
}

bool mpp::Camera::start()
{
    if(isRunning()) {
        stop();
    }

    d->isRunning = resume();
    return d->isRunning;
}

void mpp::Camera::stop()
{
    if(isRunning()) {
        pause();
    }
}

int mpp::Camera::descriptor() const
{
    if(!isRunning()) {
        return -1;
    }

    return notifier();
}

bool mpp::Camera::isRunning() const
{
    return d->isRunning;
}

int mpp::Camera::width() const
{
    return d->width;
}

int mpp::Camera::height() const
{
    return d->height;
}

int mpp::Camera::capacity() const
{
    return d->capacity;
}

mpp::Format mpp::Camera::format() const
{
    return d->format;
}

std::string mpp::Camera::devname() const
{
    return d->devname;
}

std::shared_ptr<mpp::Frame> mpp::Camera::acquire(int timeout)
{
    if(!isRunning()) {
        return nullptr;
    }

    auto frame = recv(timeout);
    if(!frame || !frame->isValid()) {
        return nullptr;
    }

    return frame;
}

int mpp::Camera::notifier() const
{
    return -1;
}

mpp::Camera::Camera()
    : d(std::unique_ptr<Private>(new Private()))
{
}
