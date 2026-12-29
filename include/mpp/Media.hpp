#pragma once
#include <cstdint>

#ifdef MPP_MEDIA_TOKENS
#undef MPP_MEDIA_TOKENS
#endif

/** 音/视频编解码类型 */
#define MPP_MEDIA_TOKENS(F) \
    /** H.264/AVC: Most widely deployed video codec; best compatibility for streaming and recording. */ \
    F(H264,      0x0001) \
    /** H.265/HEVC: Higher compression efficiency than H.264; common for 4K and high-quality streaming. */ \
    F(H265,      0x0002) \
    /** Motion JPEG: Intraframe-only compression; low latency and simple, common in cameras and capture devices. */ \
    F(MJPEG,     0x0003) \
    /** VP8: Royalty-free codec; early WebRTC default, still used for legacy real-time links. */ \
    F(VP8,       0x0004) \
    /** VP9: Royalty-free codec with better compression than VP8; widely used in web video. */ \
    F(VP9,       0x0005) \
    /** AV1: Royalty-free codec with high compression efficiency; encoding cost is high but hardware support is growing. */ \
    F(AV1,       0x0006) \
    /** MPEG-2: Legacy broadcast and DVD standard; still used in digital TV and MPEG-TS streams. */ \
    F(MPEG2,     0x0007) \
    /** MPEG-1: Very old standard from the VCD era; only relevant for legacy content. */ \
    F(MPEG1,     0x0008) \
    /** MPEG-4 Part 2: Early network video format (DivX/Xvid lineage); largely superseded by H.264. */ \
    F(MPEG4,     0x0009) \
    /** H.261: First ITU-T video coding standard; designed for ISDN-era video conferencing. */ \
    F(H261,      0x000A) \
    /** H.263: Legacy low-bitrate standard; used in 3G video calls and early mobile video. */ \
    F(H263,      0x000B) \
    /** Windows Media Video: Microsoft's codec family; common in PC-era streaming and legacy files. */ \
    F(WMV,       0x000C) \
    /** VC-1: Standardized from WMV9; used in HD DVD and Blu-ray disc content. */ \
    F(VC1,       0x000D) \
    /** DV: Digital Video format used by early camcorders; fixed high bitrate, intraframe. */ \
    F(DV,        0x000E) \
    /** AVS: Chinese national video coding standard; used in domestic broadcast and surveillance. */ \
    F(AVS,       0x000F) \
    /** AAC: Advanced Audio Coding; default audio format for streaming, mobile and Apple ecosystems. */ \
    F(AAC,       0x1001) \
    /** MP3: MPEG-1 Audio Layer III; widest legacy compatibility, but less efficient than AAC. */ \
    F(MP3,       0x1002) \
    /** Opus: IETF royalty-free codec; low latency and high quality, preferred for WebRTC and real-time voice. */ \
    F(Opus,      0x1003) \
    /** Vorbis: Xiph.Org royalty-free lossy codec; common in Ogg/WebM containers. */ \
    F(Vorbis,    0x1004) \
    /** FLAC: Free Lossless Audio Codec; mainstream lossless format for music archiving and high-quality audio. */ \
    F(FLAC,      0x1005) \
    /** PCM: Uncompressed raw audio; lowest latency, used in WAV, capture and editing pipelines. */ \
    F(PCM,       0x1006) \
    /** AC3: Dolby Digital; multichannel surround audio standard for film and broadcast content. */ \
    F(AC3,       0x1007) \
    /** AMR: Adaptive Multi-Rate; narrowband/wideband speech codec used in 3G voice calls. */ \
    F(AMR,       0x1008)

namespace mpp {
    
enum class Media : uint32_t
{
    NONE    = 0x0000,
#define CREATE_ENUM(enumerator, value, ...)    enumerator = value,
    MPP_MEDIA_TOKENS(CREATE_ENUM)
#undef  CREATE_ENUM   
};

inline const char* toString(Media media)
{
    switch(media) {
#define CREATE_CASE(enumerator, ...)    case mpp::Media::enumerator: return #enumerator;
        MPP_MEDIA_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }
    return "NONE";
}
}