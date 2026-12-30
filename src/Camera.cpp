#include "Camera.hpp"
#include "Factory.hpp"

class mpp::Camera::Private
{
    friend class Camera;
private:
    /** 输入格式 */
    Format format = Format::NONE;
    /** 输入尺寸 */
    int width = 0, height = 0;
    /** 运行状态 */
    bool isRunning = false;
    /** 输入节点 */
    std::string device;
    /** 队列容量 */
    int capacity = 0;
};

std::shared_ptr<mpp::Camera> mpp::Camera::generate(const std::string &device, int width, int height, Format format, int capacity)
{
    if(device.empty() || width <= 0 || height <= 0 || format == Format::NONE || capacity < 2) {
        return nullptr;
    }

    return Factory::generate<Camera>("MPP_CAMERA_DIR", MPP_STR(MPP_REGISTER_CAMERA_MOD), [&](Camera* camera){
        camera->d->width    = width;
        camera->d->height   = height;
        camera->d->format   = format;
        camera->d->device   = device;
        camera->d->capacity = capacity; 
    });
}

mpp::Camera::~Camera()
{
    /** 在派生类中调用stop() */
}

bool mpp::Camera::start()
{
    return (d->isRunning = true);
}

bool mpp::Camera::stop()
{
    return !(d->isRunning = false);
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

bool mpp::Camera::isRunning() const
{
    return d->isRunning;
}

std::string mpp::Camera::device() const
{
    return d->device;
}

void mpp::Camera::setRunning(bool isRunning)
{
    d->isRunning = isRunning;
}

mpp::Camera::Camera()
    : d(std::unique_ptr<Private>(new Private()))
{
}
