#include "fragment.hpp"

class mpp::Fragment::Private
{
    friend class Fragment;
private:
    /** 数据包类型 */
    mpp::Fragment::Type type = mpp::Fragment::NONE;

    /** 编解码类型 */
    mpp::Media media = mpp::Media::NONE;

    /** 大小 */
    int sizeInBytes = 0;

    /** 内存 */
    uint8_t* bits = nullptr;

    /** 时间戳 */
    int64_t pts = 0;

    /** 清理函数 */
    mpp::Fragment::CleanupFunction cleanup = nullptr;
};

mpp::Fragment::Fragment(uint8_t *bits, int sizeInBytes, Media media, Type type, CleanupFunction cleanup)
    : d(std::unique_ptr<Private>(new Private()))
{   
    /** 过滤无效包 */
    if(sizeInBytes <= 0) {
        return;
    }

    /** 内存 */
    d->bits = bits;

    /** 大小 */
    d->sizeInBytes = sizeInBytes;

    /** 编解码类型 */
    d->media = media;

    /** 数据包类型 */
    d->type = type;

    /** 清理函数 */
    d->cleanup = cleanup;

    /** 内部分配 */
    if(!d->bits) {
        d->bits     = new uint8_t[d->sizeInBytes];
        d->cleanup  = [this]() { delete [] d->bits; };
    }
} 

mpp::Fragment::Fragment(int sizeInBytes, Media media, Type type, CleanupFunction cleanup)
    : Fragment(nullptr, sizeInBytes, media, type, cleanup)
{
}

mpp::Fragment::~Fragment()
{
    if(d->cleanup) {
        d->cleanup();
    }
}

mpp::Fragment::Type mpp::Fragment::type() const
{
    return d->type;
}

mpp::Media mpp::Fragment::media() const
{
    return d->media;
}

int mpp::Fragment::sizeInBytes() const
{
    return d->sizeInBytes;
}

bool mpp::Fragment::isValid() const
{
    return !(d->sizeInBytes <= 0 || !d->bits);
}

uint8_t *mpp::Fragment::bits()
{
    return d->bits;
}

const uint8_t *mpp::Fragment::bits() const
{
    return d->bits;
}

int64_t mpp::Fragment::pts() const
{
    return d->pts;
}

void mpp::Fragment::setPts(const int64_t &pts)
{
    d->pts = pts;
}
