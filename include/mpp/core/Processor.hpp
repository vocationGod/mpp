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
    static std::shared_ptr<Processor> gen();
    virtual ~Processor();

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
    explicit Processor();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}