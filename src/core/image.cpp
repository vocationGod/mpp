#include "image.hpp"
#include <mpp/utils>
#include <array>

/** 内部数据 */
class mpp::ImagePrivate
{
    friend class Image;
private:
    /** 图像内存句柄(physics/dma) */
    int handle = -1;

    /*图像平面数据*/
    std::array<uint8_t*, MPP_MAX_PLANES> bits = { nullptr };

    /** 图像平面步长 */
    std::array<int, MPP_MAX_PLANES> stride = { 0 };      

    /** 图像尺寸 */
    int width  = 0;
    int height = 0;

    /** 图像总大小 */
    int sizeInBytes = 0;

    /** 图像时间戳 */
    uint64_t timestamp = 0;

    /** 图像格式 */
    mpp::Format format = mpp::Format::NONE;

    /** 图像清理回调 */
    mpp::Image::CleanupFunction cleanup = nullptr;

    /** 图像清理回调参数 */
    void* opaque = nullptr;
};

mpp::Image::Image(int handle, uint8_t *bits[MPP_MAX_PLANES], int width, int height, mpp::Format format, int stride[MPP_MAX_PLANES], int sizeInBytes, uint64_t timestamp, CleanupFunction cleanup, void *opaque)
    : d(std::unique_ptr<ImagePrivate>(new ImagePrivate()))
{
    /** 图像内存句柄(physics/dma) */
    d->handle = handle;

    /*图像平面数据*/
    d->bits = { bits[0], bits[1], bits[2] };

    /** 图像平面步长 */
    d->stride = { stride[0], stride[1], stride[2] };

    /** 图像尺寸 */
    d->width  = width;
    d->height = height;

    /** 图像格式 */
    d->format = format;

    /** 图像时间戳 */
    d->timestamp = timestamp;

    /** 图像总大小 */
    d->sizeInBytes = sizeInBytes;

    /** 图像清理回调 */
    d->cleanup = cleanup;

    /** 图像清理回调参数 */
    d->opaque = opaque;

    /** 内部分配图像 */
    if(!isValid()) {
        
    }
}

mpp::Image::Image(uint8_t *bits[MPP_MAX_PLANES], int width, int height, mpp::Format format, int stride[MPP_MAX_PLANES], int sizeInBytes, uint64_t timestamp, CleanupFunction cleanup, void *opaque)
    : Image(-1, bits, width, height, format, stride, sizeInBytes, timestamp, cleanup, opaque)
{
}

mpp::Image::Image(int width, int height, mpp::Format format)
    : Image(-1, { nullptr, nullptr, nullptr }, width, height, format, { 0, 0, 0 }, 0)
{
}

mpp::Image::~Image()
{
    if(d->cleanup) {
        d->cleanup(d->opaque);
    }
}

int mpp::Image::width() const
{
    return d->width;
}

int mpp::Image::height() const
{
    return d->height;
}

int mpp::Image::handle() const
{
    return d->handle;
}

bool mpp::Image::isValid() const
{
    return !((d->sizeInBytes <= 0) || (d->width <= 0) || (d->height <= 0) || (d->bits[0] == nullptr) || (d->format == mpp::Format::NONE) || (planeCount() <= 0));
}

int mpp::Image::planeCount() const
{
    return planeCount(d->format);
}

uint64_t mpp::Image::timestamp() const
{
    return d->timestamp;
}

mpp::Format mpp::Image::format() const
{
    return d->format;
}

int mpp::Image::sizeInBytes() const
{
    return d->sizeInBytes;
}

int mpp::Image::stride(int plane) const
{
    return (plane < MPP_MAX_PLANES && plane >= 0) ? d->stride[plane] : 0;
}

uint8_t *mpp::Image::bits(int plane)
{
    return (plane < MPP_MAX_PLANES && plane >= 0) ? d->bits[plane] : nullptr;
}

const uint8_t *mpp::Image::bits(int plane) const
{
    return (plane < MPP_MAX_PLANES && plane >= 0) ? d->bits[plane] : nullptr;
}
