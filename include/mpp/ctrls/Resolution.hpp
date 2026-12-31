#pragma once
#include <mpp/Format.hpp>
#include <mpp/Ctrl.hpp>

namespace mpp {
class Resolution : public Ctrl 
{
public:
    virtual int width() const = 0;
    virtual int height() const = 0;
    virtual mpp::Format format() const = 0;
    virtual bool setResolution(int width, int height, Format format) = 0;    
};
}

#ifdef Resolution_iid
#undef Resolution_iid
#endif

#define Resolution_iid "mpp.capability.Resolution/1.0"
MPP_DECLARE_CTRL(mpp::Resolution, Resolution_iid)