#pragma once
#include <mpp/core/plugin.hpp>
#include <mpp/core/media.hpp>
#include <memory>
#include <string>

namespace mpp {

class Frame;
class Fragment;
class MPP_API Decoder : public Plugin
{
public:
    static std::shared_ptr<mpp::Decoder> gen(int width, int height, Media media, int capacity = 10, const std::string& pluginDir = "./plugins");
    ~Decoder();

public:
    bool start();
    void stop();

    int descriptor() const;
    bool isRunning() const;

    int width() const;
    int height() const;
    int capacity() const;
    mpp::Media media() const;

    std::shared_ptr<mpp::Frame> acquire(int timeout = -1);
    bool submit(const std::shared_ptr<mpp::Fragment>& fragment, int timeout = 0);

protected:
    virtual bool resume() = 0;
    virtual void pause() = 0;

    virtual int notifier() const;
    virtual std::shared_ptr<mpp::Frame> recv(int timeout) = 0;
    virtual bool send(const std::shared_ptr<mpp::Fragment>& fragment, int timeout) = 0;

protected:
    explicit Decoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}

#ifdef MPP_DECODER_MOD
#undef MPP_DECODER_MOD
#endif
#define MPP_DECODER_MOD "DEC"

#ifdef MPP_DECODER_IID
#undef MPP_DECODER_IID
#endif
#define MPP_DECODER_IID "mpp.plugins.decoder"
MPP_DECLARE_INTERFACE(mpp::Decoder, MPP_DECODER_IID)