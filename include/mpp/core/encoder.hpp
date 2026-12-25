#pragma once
#include <mpp/core/plugin.hpp>
#include <mpp/core/format.hpp>
#include <mpp/core/media.hpp>
#include <memory>
#include <string>

namespace mpp {

class Frame;
class Fragment;
class MPP_API Encoder : public Plugin
{
public:
    static std::shared_ptr<mpp::Encoder> gen(int width, int height, Media media, Format format, int capacity = 60, const std::string& pluginDir = "./plugins");
    ~Encoder();

public:
    bool start();
    void stop();

    int descriptor() const;
    bool isRunning() const;

    int width() const;
    int height() const;
    int capacity() const;

    mpp::Media media() const;
    mpp::Format format() const;

    std::shared_ptr<mpp::Fragment> acquire(int timeout = -1);
    bool submit(const std::shared_ptr<mpp::Frame>& frame, int timeout = 0);

protected:
    virtual bool resume() = 0;
    virtual void pause() = 0;

    virtual int notifier() const;
    virtual std::shared_ptr<mpp::Fragment> recv(int timeout) = 0;
    virtual bool send(const std::shared_ptr<mpp::Frame>& frame, int timeout) = 0;

protected:
    explicit Encoder();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}

#ifdef MPP_ENCODER_MOD
#undef MPP_ENCODER_MOD
#endif
#define MPP_ENCODER_MOD "ENC"

#ifdef MPP_ENCODER_IID
#undef MPP_ENCODER_IID
#endif
#define MPP_ENCODER_IID "mpp.plugins.encoder"
MPP_DECLARE_INTERFACE(mpp::Encoder, MPP_ENCODER_IID)