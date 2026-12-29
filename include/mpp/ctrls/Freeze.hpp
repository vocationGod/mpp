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