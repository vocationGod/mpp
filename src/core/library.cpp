#include "library.hpp"
#include <cstdint>
#include <cstdio>
#ifdef MPP_WIN_OS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define MPPLibraryHandle   HMODULE
#else 
#include <dlfcn.h>
#define MPPLibraryHandle   void*
#endif

static MPPLibraryHandle MPPLoadLibrary(const char* path)
{
#ifdef MPP_WIN_OS
    ::SetLastError(0); 
    return ::LoadLibraryA(path);
#else
    ::dlerror();
    return ::dlopen(path, RTLD_NOW | RTLD_LOCAL);
#endif        
}

static bool MPPFreeLibrary(MPPLibraryHandle handle)
{
#ifdef MPP_WIN_OS
    ::SetLastError(0); 
    return ::FreeLibrary(handle) != FALSE;
#else
    ::dlerror();
    return ::dlclose(handle) == 0;
#endif    
}

static void* MPPGetProcAddress(MPPLibraryHandle handle, const char* symbol)
{
#ifdef MPP_WIN_OS
    ::SetLastError(0); 
    return reinterpret_cast<void*>(::GetProcAddress(handle, symbol));
#else
    ::dlerror();
    return ::dlsym(handle, symbol);
#endif      
}

static const char* MPPGetLastError()
{
    static thread_local char errstr[256] = {};
#ifdef MPP_WIN_OS
    auto err = ::GetLastError();
    if(!err) {
        return nullptr;
    }    

    auto size = ::FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, err, 0, errstr, sizeof(errstr), nullptr);
    if(!size) {
        snprintf(errstr, sizeof(errstr), "load library error : 0x%X", (uint32_t)err);
        return errstr;
    }

    while(size > 0 && (errstr[size - 1] == '\r' || errstr[size - 1] == '\n')) {
        errstr[--size] = '\0';
    }

    return errstr;
#else 
    auto err = ::dlerror();
    if(!err) {
        return nullptr;
    }

    snprintf(errstr, sizeof(errstr), "%s", err);
    return errstr;
#endif
}

class mpp::Library::Private
{
    friend class Library;
private:
    /** 库路径 */
    std::string path;

    /** 错误信息 */
    std::string errorString;

    /** 库句柄 */
    MPPLibraryHandle handle = nullptr;
};

mpp::Library::Library(const std::string &path)
    : d(std::unique_ptr<Private>(new Private()))
{
    setPath(path);
}

mpp::Library::~Library()
{
    unload();
}

bool mpp::Library::load()
{
    if(d->path.empty()) {
        d->errorString = "library name is empty";
        return false;
    }

    if(!unload()) {
        return false;
    }

    d->handle = MPPLoadLibrary(d->path.c_str());
    if(!d->handle) {
        auto err = MPPGetLastError();
        d->errorString = d->path + " " + (err ? err : "library open error");
        return false;
    }

    d->errorString = "";
    return true;
}

bool mpp::Library::unload()
{
    if(!isLoaded()) {
        return true;
    }

    if(!MPPFreeLibrary(d->handle)) {
        auto err = MPPGetLastError();
        d->errorString = d->path + " " + (err ? err : "library close error");
        return false;
    }

    d->handle      = nullptr;
    d->errorString = "";
    return true;
}

bool mpp::Library::isLoaded() const
{
    return !!(d->handle);
}

std::string mpp::Library::path() const
{
    return d->path;
}

void mpp::Library::setPath(const std::string &path)
{
    if(d->path != path && isLoaded()) {
        unload();
    }

    d->path = path;
}

std::string mpp::Library::errorString() const
{
    return d->errorString;
}

void *mpp::Library::resolve(const char *symbol)
{
    if(!symbol) {
        d->errorString = d->path + " " + "symbol is nullptr";
        return nullptr;
    }

    if(!isLoaded()) {
        d->errorString = d->path + " " + "library not loaded";
        return nullptr;
    }

    auto sym = MPPGetProcAddress(d->handle, symbol);
    auto err = MPPGetLastError();
    if(err) {
        d->errorString = d->path + " " + err;
        return nullptr;
    }

    d->errorString = "";
    return sym;
}
