#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/In.hpp>

namespace mpp {
class Fragment;
class MPP_API RTSPServer
{
public:
    using In = mpp::In<Fragment>;

public:
    static std::shared_ptr<RTSPServer> gen();
    virtual ~RTSPServer();

public:
    /** need override */
    virtual bool start();
    /** need override */
    virtual bool stop();
    /** need override */
    virtual std::shared_ptr<In> in(const std::string& stream) = 0;

protected:
    /** internal */
    void setRunning(bool isRunning);

protected:
    explicit RTSPServer();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}