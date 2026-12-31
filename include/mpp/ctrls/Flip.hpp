#pragma once
#include <mpp/Flags.hpp>
#include <mpp/Ctrl.hpp>

namespace mpp {
class Flip : public Ctrl 
{
public:
    enum Orientation
    {
        Horizontal  =   0x01,
        Vertial     =   0x02,
    };
    using Orientations = Flags<Orientation>;

public:
    virtual Orientations flip() const = 0;
    virtual bool setFlip(Orientations orientations) = 0;    
};
}
MPP_FLAGS_ENABLE_OPERATORS(mpp::Flip::Orientation)

#ifdef Flip_iid
#undef Flip_iid
#endif

#define Flip_iid "mpp.capability.Flip/1.0"
MPP_DECLARE_CTRL(mpp::Flip, Flip_iid)