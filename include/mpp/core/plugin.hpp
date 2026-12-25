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

#define MPP_REGISTER_PLUGIN(Type, Mod) \
extern "C" MPP_PLUGIN_API mpp::Plugin* MPPTypeNew() { try { return new Type(); } catch(...) { return nullptr; } } \
extern "C" MPP_PLUGIN_API void MPPTypeDelete(mpp::Plugin* plugin) { delete plugin; } \
extern "C" MPP_PLUGIN_API const char* MPPTypeMod() { return Mod; }