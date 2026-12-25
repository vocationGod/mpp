#include "encoder.hpp"
#include "pluginfactory.hpp"
#include "fragment.hpp"
#include "frame.hpp"

class mpp::Encoder::Private
{
    friend class Encoder;
private:
     /** 尺寸 */
    int width  = 0;
    int height = 0;

    /** 队列深度 */
    int capacity = 0;

    /** 编码类型 */
    mpp::Media media = mpp::Media::NONE;

    /** 帧格式 */
    mpp::Format format = mpp::Format::NONE;

    /** 状态 */
    bool isRunning = false;
};

std::shared_ptr<mpp::Encoder> mpp::Encoder::gen(int width, int height, Media media, Format format, int capacity, const std::string &pluginDir)
{
    if((capacity < 2) || (width <= 0) || (height <= 0)|| (media == Media::NONE) || (format == Format::NONE)) {
        return nullptr;
    }

    return PluginFactory::create<Encoder>("OPENV_PLUGIN_ENCODER_DIR", MPP_ENCODER_MOD, pluginDir, [&](Encoder* encoder) {                 
        encoder->d->media     =   media;
        encoder->d->width     =   width;
        encoder->d->height    =   height;
        encoder->d->format    =   format;
        encoder->d->capacity  =   capacity;
    });
}

mpp::Encoder::~Encoder()
{
}

bool mpp::Encoder::start()
{
    if(isRunning()) {
        stop();
    }

    d->isRunning = resume();
    return d->isRunning;
}

void mpp::Encoder::stop()
{
    if(isRunning()) {
        pause();
    }
}

int mpp::Encoder::descriptor() const
{
    if(!isRunning()) {
        return -1;
    }

    return notifier();
}

bool mpp::Encoder::isRunning() const
{
    return d->isRunning;
}

int mpp::Encoder::width() const
{
    return d->width;
}

int mpp::Encoder::height() const
{
    return d->height;
}

int mpp::Encoder::capacity() const
{
    return d->capacity;
}

mpp::Media mpp::Encoder::media() const
{
    return d->media;
}

mpp::Format mpp::Encoder::format() const
{
    return d->format;
}

std::shared_ptr<mpp::Fragment> mpp::Encoder::acquire(int timeout)
{
    if(!isRunning()) {
        return nullptr;
    }

    auto fragment = recv(timeout);
    if(!fragment || !fragment->isValid()) {
        return nullptr;
    }

    return fragment;
}

bool mpp::Encoder::submit(const std::shared_ptr<mpp::Frame> &frame, int timeout)
{
    if(!isRunning()) {
        return false;
    }

    if(!frame || !frame->isValid()) {
        return false;
    }

    return send(frame, timeout);
}

int mpp::Encoder::notifier() const
{
    return -1;
}

mpp::Encoder::Encoder()
    : d(std::unique_ptr<Private>(new Private()))
{
}
