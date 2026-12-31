#pragma once
#include <mpp/Ctrl.hpp>

namespace mpp {
class Framerate : public Ctrl 
{
public:
    virtual int srcFramerate() const = 0;
    virtual int dstFramerate() const = 0;
    virtual bool setFramerate(int src, int dst) = 0;    
};
}

#ifdef Framerate_iid
#undef Framerate_iid
#endif

#define Framerate_iid "mpp.capability.Framerate/1.0"
MPP_DECLARE_CTRL(mpp::Framerate, Framerate_iid)