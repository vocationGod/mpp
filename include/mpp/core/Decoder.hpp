#pragma once
#include <mpp/Compiler.hpp>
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
    static std::shared_ptr<Decoder> gen();
    virtual ~Decoder();

public:
    /** need override */
    virtual bool resume();
    /** need override */
    virtual bool pause();
    /** need override */
    virtual std::shared_ptr<In> in(int index = 0) = 0;
    /** need override */
    virtual std::shared_ptr<Out> out(int index = 0) = 0;

protected:
    explicit Decoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}