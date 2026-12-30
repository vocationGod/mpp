#include "RTSPServer.hpp"
#include "Factory.hpp"

class mpp::RTSPServer::Private
{
    friend class RTSPServer;
private:
    /** 运行状态 */
    bool isRunning = false;
    /** 编码类型 */
    Media media = Media::NONE;
    /** 端口 */
    int port = -1;
};

std::shared_ptr<mpp::RTSPServer> mpp::RTSPServer::generate(int port, Media media)
{
    if(port <= 0 || port >= 65535 || media == Media::NONE) {
        return nullptr;
    }

    return Factory::generate<RTSPServer>("MPP_RTSPSERVER_DIR", MPP_STR(MPP_REGISTER_RTSPSERVER_MOD), [&](RTSPServer* server){
        server->d->port    = port;
        server->d->media   = media;
    });
}

mpp::RTSPServer::~RTSPServer()
{
    /** 在派生类中调用stop() */
}

bool mpp::RTSPServer::start()
{
    return (d->isRunning = true);
}

bool mpp::RTSPServer::stop()
{
    return !(d->isRunning = false);
}

bool mpp::RTSPServer::isRunning() const
{
    return d->isRunning;
}

mpp::Media mpp::RTSPServer::media() const
{
    return d->media;
}

int mpp::RTSPServer::port() const
{
    return d->port;
}

void mpp::RTSPServer::setRunning(bool isRunning)
{
    d->isRunning = isRunning;
}

mpp::RTSPServer::RTSPServer()
    : d(std::unique_ptr<Private>(new Private()))
{
}
