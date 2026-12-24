#pragma once
#include <mpp/core/export.hpp>
#include <mpp/core/format.hpp>
#include <functional>
#include <memory>
#include <string>

namespace mpp {

class MPP_API Frame final
{
public:
    using CleanupFunction = std::function<void()>;

public:
    explicit Frame(int handle, uint8_t* bits[3], int width, int height, Format format, int sizeInBytes, int linesize[3], CleanupFunction cleanup = nullptr);
    explicit Frame(uint8_t* bits[3], int width, int height, Format format, int sizeInBytes, int linesize[3], CleanupFunction cleanup = nullptr);
    explicit Frame(int width, int height, Format format);
    ~Frame();

    Frame(Frame&&) = delete;
    Frame(const Frame&) = delete;

    Frame& operator=(Frame&&) = delete;
    Frame& operator=(const Frame&) = delete;

public:
    int width() const;
    int height() const;

    int handle() const;

    bool isValid() const;

    int planeCount() const;

    int sizeInBytes() const;

    mpp::Format format() const;

    int linesize(int plane = 0) const;

    uint8_t* bits(int plane = 0);
    const uint8_t* bits(int plane = 0) const;

    int64_t pts() const;
    void setPts(const int64_t& pts);

public:
    bool fflush() const;

public:
    bool load(const std::string& path);
    bool save(const std::string& path);

private:
    class Private;
    std::unique_ptr<Private> d;
};
}