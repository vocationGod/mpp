#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Out.hpp>
#include <mpp/In.hpp>

namespace mpp {
class Frame;
class MPP_API Processor
{
public:
    using Out = mpp::Out<Frame>;
    using In  = mpp::In<Frame>;

public:
    static std::shared_ptr<Processor> generate(int srcFramerate = -1, int dstFramerate = -1, int capacity = 10);
    virtual ~Processor();

public:
    /** need override */
    virtual bool start();
    /** need override */
    virtual bool stop();
    /** need override */
    virtual std::shared_ptr<In> in(int index = 0) = 0;
    /** need override */
    virtual std::shared_ptr<Out> out(int index = 0) = 0;

public:
    /** 队列容量 */
    int capacity() const;
    /** 运行状态 */
    bool isRunning() const;
    /** 输入帧率 */
    int srcFramerate() const;
    /** 输出帧率 */
    int dstFramerate() const;

protected:
    /** internal */
    void setRunning(bool isRunning);

protected:
    explicit Processor();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}