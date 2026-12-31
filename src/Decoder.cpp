#include "Decoder.hpp"
#include "Factory.hpp"

class mpp::Decoder::Private
{
    friend class Decoder;
private:
    /** 编码格式 */
    Media media = Media::NONE;
    /** 输入尺寸 */
    int width = 0, height = 0;
    /** 运行状态 */
    bool isRunning = false;
    /** 队列容量 */
    int capacity = 0;
};

std::shared_ptr<mpp::Decoder> mpp::Decoder::generate(int width, int height, Media media, int capacity)
{
    if(width <= 0 || height <= 0 || media == Media::NONE || capacity < 2) {
        return nullptr;
    }

    return Factory::generate<Decoder>("MPP_DECODER_DIR", MPP_STR(MPP_REGISTER_DECODER_MOD), [&](Decoder* decoder){
        decoder->d->media    = media;
        decoder->d->width    = width;
        decoder->d->height   = height;
        decoder->d->capacity = capacity; 
    });
}

mpp::Decoder::~Decoder()
{
    /** 在派生类中调用stop() */
}

bool mpp::Decoder::start()
{
    return (d->isRunning = true);
}

bool mpp::Decoder::stop()
{
    return !(d->isRunning = false);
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

bool mpp::Decoder::isRunning() const
{
    return d->isRunning;
}

void mpp::Decoder::setRunning(bool isRunning)
{
    d->isRunning = isRunning;
}

mpp::Decoder::Decoder()
    : d(std::unique_ptr<Private>(new Private()))
{
}
