#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Format.hpp>
#include <mpp/Media.hpp>
#include <mpp/Out.hpp>
#include <mpp/In.hpp>

namespace mpp {
class Frame;
class Fragment;
class MPP_API Encoder
{
public:
    using Out = mpp::Out<Fragment>;
    using In  = mpp::In<Frame>;

public:
    static std::shared_ptr<Encoder> generate(int width, int height, Format format, Media media, int capacity = 60);
    virtual ~Encoder();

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
    /** 输入格式 */
    Format format() const;
    /** 运行状态 */
    bool isRunning() const;

protected:
    /** internal */
    void setRunning(bool isRunning);

protected:
    explicit Encoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}