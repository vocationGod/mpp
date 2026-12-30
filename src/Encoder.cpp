#include "Encoder.hpp"
#include "Factory.hpp"

class mpp::Encoder::Private
{
    friend class Encoder;
private:
    /** 输入格式 */
    Format format = Format::NONE;
    /** 编码格式 */
    Media media = Media::NONE;
    /** 输入尺寸 */
    int width = 0, height = 0;
    /** 运行状态 */
    bool isRunning = false;
    /** 队列容量 */
    int capacity = 0;
};

std::shared_ptr<mpp::Encoder> mpp::Encoder::generate(int width, int height, Format format, Media media, int capacity)
{
    if(width <= 0 || height <= 0 || format == Format::NONE || media == Media::NONE || capacity < 2) {
        return nullptr;
    }

    return Factory::generate<Encoder>("MPP_ENCODER_DIR", MPP_STR(MPP_REGISTER_ENCODER_MOD), [&](Encoder* encoder){
        encoder->d->media    = media;
        encoder->d->width    = width;
        encoder->d->height   = height;
        encoder->d->format   = format;
        encoder->d->capacity = capacity; 
    });
}

mpp::Encoder::~Encoder()
{
    /** 在派生类中调用stop() */
}

bool mpp::Encoder::start()
{
    return (d->isRunning = true);
}

bool mpp::Encoder::stop()
{
    return !(d->isRunning = false);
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

bool mpp::Encoder::isRunning() const
{
    return d->isRunning;
}

void mpp::Encoder::setRunning(bool isRunning)
{
    d->isRunning = isRunning;
}

mpp::Encoder::Encoder()
    : d(std::unique_ptr<Private>(new Private()))
{
}
