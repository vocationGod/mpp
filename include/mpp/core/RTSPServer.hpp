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
    virtual bool resume();
    /** need override */
    virtual bool pause();
    /** need override */
    virtual std::shared_ptr<In> in(const std::string& stream) = 0;

protected:
    explicit RTSPServer();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}