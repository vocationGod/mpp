#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Media.hpp>
#include <mpp/In.hpp>

namespace mpp {
class Fragment;
class MPP_API RTSPServer
{
public:
    using In = mpp::In<Fragment>;

public:
    static std::shared_ptr<RTSPServer> generate(int port, Media media);
    virtual ~RTSPServer();

public:
    /** need override */
    virtual bool start();
    /** need override */
    virtual bool stop();
    /** need override */
    virtual std::shared_ptr<In> in(const std::string& stream) = 0;

public:
    /** 运行状态 */
    bool isRunning() const;
    /** 编码类型 */
    Media media() const;
    /** 端口 */
    int port() const;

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