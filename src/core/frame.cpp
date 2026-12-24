#include "frame.hpp"
#ifndef MPP_WIN_OS
#include <linux/dma-heap.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#endif

#define MPP_FORMAT_CREATE_CASE(name, value, m0, m1, m2, m3, m4, m5)    case mpp::Format::name : planes = m0; bits = m1; hs = m2; vs = m3; wa = m4; ha = m5; break;
#define MPP_FORMAT_META_DATA(format, planes, bits, hs, vs, wa, ha) \
    switch(format) { \
        MPP_FORMAT_TOKENS(MPP_FORMAT_CREATE_CASE) \
    }

class mpp::Frame::Private
{
    friend class Frame;
private:
    /** 尺寸 */
    int width  = 0;
    int height = 0;

    /** 句柄 */
    int handle = -1;

    /** 大小 */
    int sizeInBytes = 0;

    /** 格式 */
    mpp::Format format = mpp::Format::NONE;

    /** 行距 */
    int linesize[3] = {0, 0, 0};

    /** 内存 */
    uint8_t* bits[3] = {nullptr, nullptr, nullptr};

    /** 时间戳 */
    int64_t pts = 0;

    /** 清理函数 */
    mpp::Frame::CleanupFunction cleanup = nullptr;
};

mpp::Frame::Frame(int handle, uint8_t *bits[3], int width, int height, Format format, int sizeInBytes, int linesize[3], CleanupFunction cleanup)
    : d(std::unique_ptr<Private>(new Private()))
{
    /** 过滤无效帧 */
    if(format == mpp::Format::NONE) {
        return;
    }

    /** 尺寸 */
    d->width  = width;
    d->height = height;

    /** 句柄 */
    d->handle = handle;

    /** 格式 */
    d->format = format;

    /** 大小 */
    d->sizeInBytes = sizeInBytes;

    /** 清理 */
    d->cleanup = cleanup;

    /** 内部分配 */
    if(d->sizeInBytes <= 0) {

        /** 提取元信息 */
        int planes = 0, bits = 0, hs = 0, vs = 0, wa = 0, ha = 0;
        MPP_FORMAT_META_DATA(format, planes, bits, hs, vs, wa, ha);

        /** 计算linesize与sizeInBytes */
        d->sizeInBytes      = 0;
        int lineheights[3] = {0, 0, 0};
        for(int i=0; i<planes; ++i) {
            auto mbits = (planes == 2 && i > 0) ? (bits * 2) : bits;
            auto mhs   = (planes == 1 || i > 0) ? hs : 0;
            auto mvs   = (planes == 1 || i > 0) ? vs : 0;

            d->linesize[i]  = (((((width + wa - 1) / wa * wa)) >> mhs) * mbits + 7) / 8;
            lineheights[i] = (((height + ha - 1) / ha * ha) >> mvs);

            d->sizeInBytes += d->linesize[i] * lineheights[i];
        }

#ifndef MPP_WIN_OS
        const char* paths[] = {
            "/dev/dma_heap/system-uncached-dma32",
            "/dev/dma_heap/system-uncached",
            "/dev/dma_heap/system-cached",
            "/dev/dma_heap/system"
        };

        std::string path;
        for(auto i=0; i<sizeof(paths)/sizeof(paths[0]); ++i) {
            if(access(paths[i], F_OK) == 0) {
                path = paths[i];
                break;
            }
        }

        do {
            if(!path.empty()) {
                auto fd = open(path.c_str(), O_RDWR | O_CLOEXEC);
                if(fd < 0) {
                    break;
                }

                dma_heap_allocation_data allocation = {};

                allocation.len      = d->sizeInBytes;
                allocation.fd_flags = O_RDWR | O_CLOEXEC;
                if(ioctl(fd, DMA_HEAP_IOCTL_ALLOC, &allocation) < 0) {
                    close(fd);
                    break;
                }

                void* va = mmap(nullptr, allocation.len, PROT_READ | PROT_WRITE, MAP_SHARED, allocation.fd, 0);
                if(va == MAP_FAILED) {
                    close(allocation.fd);
                    close(fd);
                    break;
                }

                d->bits[0]  = reinterpret_cast<uint8_t*>(va);
                d->handle   = allocation.fd;
                d->cleanup  = [this]() { munmap(d->bits[0], d->sizeInBytes); close(d->handle); };

                close(fd);
            }
        } while(0);
#endif

        if(!d->bits[0]) {
            d->bits[0]  = new uint8_t[d->sizeInBytes];
            d->handle   = -1;
            d->cleanup  = [this]() { delete [] d->bits[0];};
        }
        
        /** 填充bits */
        int offset       = 0;
        uint8_t* address = d->bits[0];
        for(int i=0; i<planes; ++i) {
            d->bits[i] = address + offset;
            offset += d->linesize[i] * lineheights[i];
        }
    } else {
        d->bits[0] = bits[0];
        d->bits[1] = bits[1];
        d->bits[2] = bits[2];

        d->linesize[0] = linesize[0];
        d->linesize[1] = linesize[1];
        d->linesize[2] = linesize[2];
    }
}

mpp::Frame::Frame(uint8_t *bits[3], int width, int height, Format format, int sizeInBytes, int linesize[3], CleanupFunction cleanup)
    : Frame(-1, bits, width, height, format, sizeInBytes, linesize, cleanup)
{
}

mpp::Frame::Frame(int width, int height, Format format)
    : Frame(-1, nullptr, width, height, format, 0, nullptr, nullptr)
{
}

mpp::Frame::~Frame()
{
    if(d->cleanup) {
        d->cleanup();
    }
}

int mpp::Frame::width() const
{
    return d->width;
}

int mpp::Frame::height() const
{
    return d->height;
}

int mpp::Frame::handle() const
{
    return d->handle;
}

bool mpp::Frame::isValid() const
{
    return !(d->width <= 0 || d->height <= 0 || d->sizeInBytes <= 0 || d->linesize[0] <= 0 || !d->bits[0] || d->format == mpp::Format::NONE);
}

int mpp::Frame::planeCount() const
{
    int planes = 0, bits = 0, hs = 0, vs = 0, wa = 0, ha = 0;
    MPP_FORMAT_META_DATA(d->format, planes, bits, hs, vs, wa, ha);
    return planes;
}

int mpp::Frame::sizeInBytes() const
{
    return d->sizeInBytes;
}

mpp::Format mpp::Frame::format() const
{
    return d->format;
}

int mpp::Frame::linesize(int plane) const
{
    return (plane >= 0 && plane < 3) ? d->linesize[plane] : 0;
}

uint8_t *mpp::Frame::bits(int plane)
{
    return (plane >= 0 && plane < 3) ? d->bits[plane] : 0;
}

const uint8_t *mpp::Frame::bits(int plane) const
{
    return (plane >= 0 && plane < 3) ? d->bits[plane] : 0;
}

int64_t mpp::Frame::pts() const
{
    return d->pts;
}

void mpp::Frame::setPts(const int64_t &pts)
{
    d->pts = pts;
}

bool mpp::Frame::fflush() const
{
    return false;
}

bool mpp::Frame::load(const std::string &path)
{
    if(path.empty() || !isValid()) {
        return false;
    }

    int planes = 0, bits = 0, hs = 0, vs = 0, wa = 0, ha = 0;
    MPP_FORMAT_META_DATA(d->format, planes, bits, hs, vs, wa, ha);

    FILE* fp = fopen(path.c_str(), "rb");
    if(!fp) {
        return false;
    }

    for(int i=0; i<planes; ++i) {
        if(!d->bits[i]) {
            continue;
        }

        auto mbits = (planes == 2 && i > 0) ? (bits * 2) : bits;
        auto mhs   = (planes == 1 || i > 0) ? hs : 0;
        auto mvs   = (planes == 1 || i > 0) ? vs : 0;

        auto width  = d->width  >> mhs;
        auto height = d->height >> mvs;
        
        auto bytes = (width * mbits + 7) / 8;

        auto ptr = d->bits[i];
        for(int y=0; y<height; ++y) {
            if(fread(ptr, 1, bytes, fp) != bytes) {
                fclose(fp);
                return false;
            }

            ptr += d->linesize[i];
        }
    }

    fclose(fp);
    return true;
}

bool mpp::Frame::save(const std::string &path)
{
    if(path.empty() || !isValid()) {
        return false;
    }

    int planes = 0, bits = 0, hs = 0, vs = 0, wa = 0, ha = 0;
    MPP_FORMAT_META_DATA(d->format, planes, bits, hs, vs, wa, ha);

    FILE* fp = fopen(path.c_str(), "wb");
    if(!fp) {
        return false;
    }

    for(int i=0; i<planes; ++i) {
        if(!d->bits[i]) {
            continue;
        }

        auto mbits = (planes == 2 && i > 0) ? (bits * 2) : bits;
        auto mhs   = (planes == 1 || i > 0) ? hs : 0;
        auto mvs   = (planes == 1 || i > 0) ? vs : 0;

        auto width  = d->width  >> mhs;
        auto height = d->height >> mvs;
        
        auto bytes = (width * mbits + 7) / 8;

        auto ptr = d->bits[i];
        for(int y=0; y<height; ++y) {
            if(fwrite(ptr, 1, bytes, fp) != bytes) {
                fclose(fp);
                return false;
            }

            ptr += d->linesize[i];
        }
    }

    fclose(fp);
    return true;
}
