#include "decoder.hpp"
#include "pluginfactory.hpp"
#include "fragment.hpp"
#include "frame.hpp"

class mpp::Decoder::Private
{
    friend class Decoder;
private:
    /** 尺寸 */
    int width  = 0;
    int height = 0;

    /** 队列深度 */
    int capacity = 0;

    /** 解码类型 */
    mpp::Media media = mpp::Media::NONE;

    /** 状态 */
    bool isRunning = false;
};

std::shared_ptr<mpp::Decoder> mpp::Decoder::gen(int width, int height, Media media, int capacity, const std::string &pluginDir)
{
    if((capacity < 2) || (width <= 0) || (height <= 0)|| (media == Media::NONE)) {
        return nullptr;
    }

    return PluginFactory::create<Decoder>("OPENV_PLUGIN_DECODER_DIR", MPP_DECODER_MOD, pluginDir, [&](Decoder* decoder) {                 
        decoder->d->media     =   media;
        decoder->d->width     =   width;
        decoder->d->height    =   height;
        decoder->d->capacity  =   capacity;
    });
}

mpp::Decoder::~Decoder()
{
}

bool mpp::Decoder::start()
{
    if(isRunning()) {
        stop();
    }

    d->isRunning = resume();
    return d->isRunning;
}

void mpp::Decoder::stop()
{
    if(isRunning()) {
        pause();
    }
}

int mpp::Decoder::descriptor() const
{
    if(!isRunning()) {
        return -1;
    }

    return notifier();
}

bool mpp::Decoder::isRunning() const
{
    return d->isRunning;
}

int mpp::Decoder::width() const
{
    return d->width;
}

int mpp::Decoder::height() const
{
    return d->height;
}

int mpp::Decoder::capacity() const
{
    return d->capacity;
}

mpp::Media mpp::Decoder::media() const
{
    return d->media;
}

std::shared_ptr<mpp::Frame> mpp::Decoder::acquire(int timeout)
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

bool mpp::Decoder::submit(const std::shared_ptr<mpp::Fragment> &fragment, int timeout)
{
    if(!isRunning()) {
        return false;
    }

    if(!fragment || !fragment->isValid()) {
        return false;
    }

    return send(fragment, timeout);
}

int mpp::Decoder::notifier() const
{
    return -1;
}

mpp::Decoder::Decoder()
    : d(std::unique_ptr<Private>(new Private()))
{
}
