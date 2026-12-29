#include "Camera.hpp"

class mpp::Camera::Private
{
    friend class Private;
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

std::shared_ptr<Camera> mpp::Camera::gen(const std::string &device, int width, int height, Format format, int capacity)
{
    if(device.empty() || width <= 0 || height <= 0 || format == Format::NONE || capacity < 2) {
        return nullptr;
    }

    /** 构建插件 */

    return std::shared_ptr<Camera>();
}

mpp::Camera::~Camera()
{
    /** 在派生类中调用pause() */
}

bool mpp::Camera::resume()
{
    return (d->isRunning = true);
}

bool mpp::Camera::pause()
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
    return d->height;
}

bool mpp::Camera::isRunning() const
{
    return d->isRunning;
}

std::string mpp::Camera::device() const
{
    return d->device;
}

mpp::Camera::Camera()
    : d(std::unique_ptr<Private>(new Private()))
{
}
