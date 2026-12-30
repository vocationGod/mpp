#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Format.hpp>
#include <mpp/Out.hpp>

namespace mpp {
class Frame;
class MPP_API Camera
{
public:
    using Out = mpp::Out<Frame>;

public:
    static std::shared_ptr<Camera> generate(const std::string& device, int width, int height, Format format, int capacity = 5);
    virtual ~Camera();

public:
    /** need override */
    virtual bool start();
    /** need override */
    virtual bool stop();
    /** need override */
    virtual std::shared_ptr<Out> out(int index = 0) = 0;

public:
    /** 输入宽度 */
    int width() const;
    /** 输入高度 */
    int height() const;
    /** 队列容量 */
    int capacity() const;
    /** 输入格式 */
    Format format() const;
    /** 运行状态 */
    bool isRunning() const;
    /** 设备节点 */
    std::string device() const;

protected:
    /** internal */
    void setRunning(bool isRunning);

protected:
    explicit Camera();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}