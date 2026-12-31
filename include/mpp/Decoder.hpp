#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Media.hpp>
#include <mpp/Out.hpp>
#include <mpp/In.hpp>

namespace mpp {
class Frame;
class Fragment;
class MPP_API Decoder
{
public:
    using Out = mpp::Out<Frame>;
    using In  = mpp::In<Fragment>;

public:
    static std::shared_ptr<Decoder> generate(int width, int height, Media media, int capacity = 10);
    virtual ~Decoder();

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
    /** 输入宽度 */
    int width() const;
    /** 输入高度 */
    int height() const;
    /** 队列容量 */
    int capacity() const;
    /** 编码格式 */
    Media media() const;
    /** 运行状态 */
    bool isRunning() const;

protected:
    /** internal */
    void setRunning(bool isRunning);

protected:
    explicit Decoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}