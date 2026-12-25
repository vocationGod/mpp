#include "window.hpp"
#include "pluginfactory.hpp"
#include "frame.hpp"

class mpp::Window::Private
{
    friend class Window;
private:
    /** 尺寸 */
    int width  = 0;
    int height = 0;

    /** 队列深度 */
    int capacity = 0;

    /** 帧格式 */
    mpp::Format format = mpp::Format::NONE;

    /** 链接器 */
    mpp::Window::Connector connector = mpp::Window::NONE;

    /** 状态 */
    bool isRunning = false;
};

std::shared_ptr<mpp::Window> mpp::Window::gen(Connector connector, int width, int height, Format format, int capacity, const std::string &pluginDir)
{
    if((capacity < 2) || (width <= 0) || (height <= 0)|| (connector == Connector::NONE) || (format == Format::NONE)) {
        return nullptr;
    }

    return PluginFactory::create<Window>("MPP_PLUGIN_WINDOW_DIR", MPP_WINDOW_MOD, pluginDir, [&](Window* window) {                 
        window->d->width      =   width;
        window->d->height     =   height;
        window->d->format     =   format;
        window->d->capacity   =   capacity;
        window->d->connector  =   connector;
    });
}

mpp::Window::~Window()
{
}

bool mpp::Window::start()
{
    if(isRunning()) {
        stop();
    }

    d->isRunning = resume();
    return d->isRunning;
}

void mpp::Window::stop()
{
    if(isRunning()) {
        pause();
    }
}

bool mpp::Window::isRunning() const
{
    return d->isRunning;
}

int mpp::Window::width() const
{
    return d->width;
}

int mpp::Window::height() const
{
    return d->height;
}

int mpp::Window::capacity() const
{
    return d->capacity;
}

mpp::Format mpp::Window::format() const
{
    return d->format;
}

mpp::Window::Connector mpp::Window::connector() const
{
    return d->connector;
}

bool mpp::Window::submit(const std::shared_ptr<mpp::Frame> &frame, int timeout)
{
    if(!isRunning()) {
        return false;
    }

    if(!frame || !frame->isValid()) {
        return false;
    }

    return send(frame, timeout);
}

mpp::Window::Window()
    : d(std::unique_ptr<Private>(new Private()))
{
}
