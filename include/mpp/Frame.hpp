#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Format.hpp>
#include <functional>
#include <memory>
#include <string>

namespace mpp {

class MPP_API Frame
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
    /** 输入宽度 */
    int width() const;
    /** 输入高度 */
    int height() const;
    /** 图像句柄 */
    int handle() const;
    /** 图像判空 */
    bool empty() const;
    /** 图像格式 */
    Format format() const;
    /** 平面数量 */
    int planeCount() const;
    /** 图像大小 */
    int sizeInBytes() const;
    /** 水平步长 */
    int linesize(int plane = 0) const;
    /** 图像数据 */
    uint8_t* bits(int plane = 0);
    const uint8_t* bits(int plane = 0) const;
    /** 图像时间戳 */
    int64_t pts() const;
    void setPts(const int64_t& pts);
    /** 图像刷新 */
    bool fflush() const;
    /** 图像加载 */
    bool load(const std::string& path);
    /** 图像保存 */
    bool save(const std::string& path);

private:
    class Private;
    std::unique_ptr<Private> d;
};
}