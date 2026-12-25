#pragma once
#include <mpp/core/export.hpp>
#include <type_traits>
#include <cstring>
#include <cstddef>

namespace mpp {

class MPP_API Plugin 
{
public:
    explicit Plugin() = default;
    virtual ~Plugin() = default;

    Plugin(Plugin&&) = delete;
    Plugin(const Plugin&) = delete;

    Plugin& operator=(Plugin&&) = delete;
    Plugin& operator=(const Plugin&) = delete;

    virtual void* metacast(const char*) { return nullptr; }

    template <typename T> T* query();
    template <typename T> const T* query() const;
};

template <typename T>
constexpr const char* MPPInterfaceIID() = delete;

template <typename T>
inline T* MPPIIDCast(Plugin* plugin, const char* iid = MPPInterfaceIID<typename std::remove_cv<T>::type*>())
{
    return reinterpret_cast<T*>(plugin ? plugin->metacast(iid) : nullptr);
}

template <typename T>
inline typename std::enable_if<std::is_const<T>::value, T*>::type MPPIIDCast(const Plugin* plugin)
{
    return MPPIIDCast<T>(const_cast<Plugin*>(plugin));
}

template <typename... Ts, typename T>
void* MPPMetacast(T* plugin, const char* iid)
{
    static_assert(sizeof...(Ts) > 0, "metacast error");
    const char* iids[] = { MPPInterfaceIID<Ts*>()... };
    void* const ptrs[] = { static_cast<void*>(static_cast<Ts*>(plugin))... };
    for (std::size_t i = 0; i < sizeof...(Ts); ++i) {
        if (iid && iids[i] && (iid == iids[i] || std::strcmp(iid, iids[i]) == 0)) {
            return ptrs[i];
        }
    }
    return nullptr;
}

template <typename T>
inline T* Plugin::query() { return MPPIIDCast<T>(this); }

template <typename T>
inline const T* Plugin::query() const { return MPPIIDCast<const T>(this); }
}

#define MPP_INTERFACES(...) void* metacast(const char* iid) override { return mpp::MPPMetacast<__VA_ARGS__>(this, iid); }
#define MPP_DECLARE_INTERFACE(IFace, IId) template <> inline constexpr const char* mpp::MPPInterfaceIID<IFace*>() { return IId; }

#define MPP_REGISTER_PLUGIN(Type, Mod) \
extern "C" MPP_PLUGIN_API mpp::Plugin* MPPTypeNew() { try { return new Type(); } catch(...) { return nullptr; } } \
extern "C" MPP_PLUGIN_API void MPPTypeDelete(mpp::Plugin* plugin) { delete plugin; } \
extern "C" MPP_PLUGIN_API const char* MPPTypeMod() { return Mod; }
