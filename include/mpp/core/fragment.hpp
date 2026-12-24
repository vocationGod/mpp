#pragma once
#include <mpp/core/export.hpp>
#include <mpp/core/media.hpp>
#include <functional>
#include <memory>
#include <string>

namespace mpp {

class MPP_API Fragment final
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
    mpp::Fragment::Type type() const;

    mpp::Media media() const;

    int sizeInBytes() const;

    bool isValid() const;

    uint8_t* bits();
    const uint8_t* bits() const;

    int64_t pts() const;
    void setPts(const int64_t& pts);

private:
    class Private;
    std::unique_ptr<Private> d;
};
}