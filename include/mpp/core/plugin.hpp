#pragma once
#include <mpp/core/export.hpp>

namespace mpp {

class MPP_API Plugin 
{
public:
    explicit Plugin() = default;
    virtual ~Plugin() = default;
};
}