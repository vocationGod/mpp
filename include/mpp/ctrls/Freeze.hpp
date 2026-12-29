#pragma once
#include <mpp/Ctrl.hpp>

namespace mpp {
class Freeze : public Ctrl 
{
public:
    explicit Freeze() = default;
    ~Freeze() = default;

public:
    virtual bool isFrozen() const = 0;
    virtual bool setFrozen(bool frozen) = 0;    
};
}

#ifdef Freeze_iid
#undef Freeze_iid
#endif

#define Freeze_iid "mpp.capability.Freeze/1.0"
MPP_DECLARE_CTRL(mpp::Freeze, Freeze_iid)