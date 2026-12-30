#pragma once
#include <mpp/Compiler.hpp>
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
    static std::shared_ptr<Encoder> generate();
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

protected:
    explicit Encoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}