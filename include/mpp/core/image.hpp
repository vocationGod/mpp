#pragma once
#include <mpp/format>
#include <functional>
#include <memory>

/** 图像帧 */
namespace mpp {

class ImagePrivate;
class Image final
{
public:
    /** 图像清理回调 */
    using CleanupFunction = std::function<void(void*)>;

public:
    /** 引用外部图像句柄内存 */
    explicit Image(int handle, uint8_t* bits[MPP_MAX_PLANES], int width, int height, mpp::Format format, int stride[MPP_MAX_PLANES], int sizeInBytes, uint64_t timestamp = 0, CleanupFunction cleanup = nullptr, void* opaque = nullptr);

    /** 引用外部图像虚拟内存 */
    explicit Image(uint8_t* bits[MPP_MAX_PLANES], int width, int height, mpp::Format format, int stride[MPP_MAX_PLANES], int sizeInBytes, uint64_t timestamp = 0, CleanupFunction cleanup = nullptr, void* opaque = nullptr);

    /** 内部分配图像内存 */
    explicit Image(int width, int height, mpp::Format format);
    ~Image();

public: 
    /** 图像尺寸 */
    int width() const;
    int height() const;

    /** 图像内存句柄(physics/dma) */
    int handle() const;

    /** 图像数据是否有效 */
    bool isValid() const;

    /** 图像平面数 */
    int planeCount() const;

    /** 图像时间戳 */
    uint64_t timestamp() const;

    /** 图像格式 */
    mpp::Format format() const;

    /** 图像总大小 */
    int sizeInBytes() const;

    /** 图像平面步长 */
    int stride(int plane = 0) const;

    /*图像平面数据*/
    uint8_t* bits(int plane = 0);
    const uint8_t* bits(int plane = 0) const;

private:
    /** 内部数据 */
    std::unique_ptr<ImagePrivate> d;
};
}