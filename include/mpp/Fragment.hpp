#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Media.hpp>
#include <functional>
#include <memory>

namespace mpp {

class MPP_API Fragment
{
public:
    enum Type
    {
        NONE        =   0,
        VPS         =   1,
        SEI         =   2,
        SPS         =   3,
        PPS         =   4,
        BSLICE      =   5,
        PSLICE      =   6,
        ISLICE      =   7,
        IDRSLICE    =   8,
    };

public:
    using CleanupFunction = std::function<void()>;

public:
    explicit Fragment(uint8_t* bits, int sizeInBytes, Media media = Media::NONE, Type type = Fragment::NONE, CleanupFunction cleanup = nullptr);
    explicit Fragment(int sizeInBytes, Media media = Media::NONE, Type type = Fragment::NONE, CleanupFunction cleanup = nullptr);
    ~Fragment();

    Fragment(Fragment&&) = delete;
    Fragment(const Fragment&) = delete;

    Fragment& operator=(Fragment&&) = delete;
    Fragment& operator=(const Fragment&) = delete;

public:
    /** 码流类型 */
    Fragment::Type type() const;
    /** 图像大小 */
    int sizeInBytes() const;
    /** 编码类型 */
    Media media() const;
    /** 图像判空 */
    bool empty() const;
    /** 图像数据 */
    uint8_t* bits();
    const uint8_t* bits() const;
    /** 图像时间戳 */
    int64_t pts() const;
    void setPts(const int64_t& pts);

private:
    class Private;
    std::unique_ptr<Private> d;
};
}