#pragma once
#include <mpp/core/plugin.hpp>
#include <mpp/core/format.hpp>
#include <mpp/core/media.hpp>
#include <memory>
#include <string>

namespace mpp {

class Frame;
class MPP_API Window : public Plugin
{
public:
    enum Connector
    {
        NONE    =   0,
        DP      =   1,    
        DP1     =   2,     
        EDP     =   3,
        VGA     =   4, 
        LCD     =   5,
        EDP1    =   6, 
        CVBS    =   7,
        LVDS    =   8,  
        MIPI    =   9, 
        HDMI    =   10, 
        MIPI1   =   11, 
        HDMI1   =   12,   
        YPBPR   =   13,     
        BT656   =   14,  
        BT1120  =   15,   
    };

public:
    static std::shared_ptr<mpp::Window> gen(Connector connector, int width, int height, Format format, int capacity = 5, const std::string& pluginDir = "./plugins");
    ~Window();

public:
    bool start();
    void stop();

    bool isRunning() const;

    int width() const;
    int height() const;
    int capacity() const;

    mpp::Format format() const;
    mpp::Window::Connector connector() const;

    bool submit(const std::shared_ptr<mpp::Frame>& frame, int timeout = 0);

protected:
    virtual bool resume() = 0;
    virtual void pause() = 0;

    virtual bool send(const std::shared_ptr<mpp::Frame>& fragment, int timeout) = 0;

protected:
    explicit Window();

private:
    class Private;
    std::unique_ptr<Private> d;
};
}

#ifdef MPP_WINDOW_MOD
#undef MPP_WINDOW_MOD
#endif
#define MPP_WINDOW_MOD "VO"

#ifdef MPP_WINDOW_IID
#undef MPP_WINDOW_IID
#endif
#define MPP_WINDOW_IID "mpp.plugins.window"
MPP_DECLARE_INTERFACE(mpp::Window, MPP_WINDOW_IID)