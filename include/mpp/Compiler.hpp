#pragma once

#ifdef MPP_STR
#undef MPP_STR
#endif

#ifdef MPP_API
#undef MPP_API
#endif

#ifdef MPP_WIN_OS
#undef MPP_WIN_OS
#endif

#ifdef MPP_LINUX_OS
#undef MPP_LINUX_OS
#endif

#ifdef MPP_REGISTER
#undef MPP_REGISTER
#endif

#ifdef MPP_REGISTER_API
#undef MPP_REGISTER_API
#endif

#ifdef MPP_REGISTER_TYPEINFO
#undef MPP_REGISTER_TYPEINFO
#endif

#ifdef MPP_REGISTER_DESTRUCTOR
#undef MPP_REGISTER_DESTRUCTOR
#endif

#ifdef MPP_REGISTER_CONSTRUCTOR
#undef MPP_REGISTER_CONSTRUCTOR
#endif

#define MPP_STR_IMPL(x)     #x
#define MPP_STR(x)          MPP_STR_IMPL(x)

#if defined(_WIN32) || defined(__CYGWIN__)
    #define MPP_WIN_OS
#elif defined(__linux__)
    #define MPP_LINUX_OS
#else
    #error "Unsupported platform"
#endif

#if defined(MPP_WIN_OS)
    #ifdef MPP_BUILD
        #define MPP_API         __declspec(dllexport)
    #else
        #define MPP_API         __declspec(dllimport)
    #endif  
#elif defined(MPP_LINUX_OS)
    #define MPP_API             __attribute__((visibility("default")))
#else
    #define MPP_API
#endif

#if defined(MPP_WIN_OS)  
    #define MPP_REGISTER_API    __declspec(dllexport)
#elif defined(MPP_LINUX_OS)
    #define MPP_REGISTER_API    __attribute__((visibility("default")))
#else
    #define MPP_REGISTER_API
#endif

#define MPP_REGISTER_CONSTRUCTOR        ____constructor____
#define MPP_REGISTER_DESTRUCTOR         ____destructor____
#define MPP_REGISTER_TYPEINFO           ____typeinfo____

#define MPP_REGISTER_CAMERA_MOD         mpp.typeinfo.vi
#define MPP_REGISTER_SCREEN_MOD         mpp.typeinfo.vo
#define MPP_REGISTER_ENCODER_MOD        mpp.typeinfo.venc
#define MPP_REGISTER_DECODER_MOD        mpp.typeinfo.vdec
#define MPP_REGISTER_PROCESSOR_MOD      mpp.typeinfo.vpss
#define MPP_REGISTER_RTSPSERVER_MOD     mpp.typeinfo.rtsp

#define MPP_REGISTER(T, IFace, Mod) \
    extern "C" MPP_REGISTER_API IFace*      MPP_REGISTER_CONSTRUCTOR() { try { return new T(); } catch(...) { return nullptr; } } \
    extern "C" MPP_REGISTER_API void        MPP_REGISTER_DESTRUCTOR(IFace* plugin) { delete plugin; } \
    extern "C" MPP_REGISTER_API const char* MPP_REGISTER_TYPEINFO() { return Mod; }

#define MPP_REGISTER_CAMERA(T)              MPP_REGISTER(T, mpp::Camera, MPP_STR(MPP_REGISTER_CAMERA_MOD))
#define MPP_REGISTER_SCREEN(T)              MPP_REGISTER(T, mpp::Screen, MPP_STR(MPP_REGISTER_SCREEN_MOD))
#define MPP_REGISTER_ENCODER(T)             MPP_REGISTER(T, mpp::Encoder, MPP_STR(MPP_REGISTER_ENCODER_MOD))
#define MPP_REGISTER_DECODER(T)             MPP_REGISTER(T, mpp::Decoder, MPP_STR(MPP_REGISTER_DECODER_MOD))
#define MPP_REGISTER_PROCESSOR(T)           MPP_REGISTER(T, mpp::Processor, MPP_STR(MPP_REGISTER_PROCESSOR_MOD))
#define MPP_REGISTER_RTSPSERVER(T)          MPP_REGISTER(T, mpp::RTSPServer, MPP_STR(MPP_REGISTER_RTSPSERVER_MOD))
