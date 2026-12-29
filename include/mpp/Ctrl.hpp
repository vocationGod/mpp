#pragma once
#include <mpp/Compiler.hpp>

namespace mpp {
class Pin;
class MPP_API Ctrl
{
public:
    explicit Ctrl() = default;
    virtual ~Ctrl() = default;

    Ctrl(Ctrl&&) = delete;
    Ctrl(const Ctrl&) = delete;

    Ctrl& operator=(Ctrl&&) = delete;
    Ctrl& operator=(const Ctrl&) = delete;
};

template <typename T> inline const char* unique_iid() = delete;
}
#define MPP_DECLARE_CTRL(IFace, IID)    template<> inline const char* mpp::unique_iid<IFace>() { return IID; }