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
    virtual bool start();
    /** need override */
    virtual bool stop();
    /** need override */
    virtual std::shared_ptr<In> in(int index = 0) = 0;
    /** need override */
    virtual std::shared_ptr<Out> out(int index = 0) = 0;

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