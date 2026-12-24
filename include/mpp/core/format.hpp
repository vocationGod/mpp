#pragma once
#include <cstdint>

#ifdef MPP_FORMAT_TOKENS
#undef MPP_FORMAT_TOKENS
#endif

/** 图像帧格式元信息表
 *  F(Name, Value, Planes, Bits, Hs, Vs, Wa, Ha)
 *  
 *  Planes: 平面数 (1=Packed, 2=Semi-Planar, 3=Planar)
 *  Bits  : 存储单元位数 
 *          - Planar/Semi: 单分量位宽 (8/10/12/16)
 *          - Packed: 打包组/像素位宽 (YUYV=32, RGB888=24, RAW10=10)
 *  Hs/Vs : 色度水平/垂直降采样 log2 
 *          - Packed 格式表示打包组覆盖的像素跨度 (如 YUYV Hs=1 表示 2px 一组)
 *  Wa/Ha : 宽高粒度 (格式固有的最小对齐单位，如 420 必须偶数)
 */
#define MPP_FORMAT_TOKENS(F) \
    /* YYYY...                      (1 plane) */ \
    F(GREY,         0x0001,     1,      8,      0,      0,      1,      1)  \
    /* YYYY... UUUU... VVVV         (3 plane) */ \
    F(YUV420P,      0x0002,     3,      8,      1,      1,      2,      2)  \
    /* YYYY... UUUU... VVVV         (3 plane) */ \
    F(YUV422P,      0x0003,     3,      8,      1,      0,      2,      1)  \
    /* YYYY... UV...                (2 plane) */ \
    F(YUV420SP,     0x0004,     2,      8,      1,      1,      2,      2)  \
    /* YYYY... UVUV...              (2 plane) */ \
    F(YUV422SP,     0x0005,     2,      8,      1,      0,      2,      1)  \
    /* YUYVYUYV...                  (1 plane) */ \
    F(YUYV,         0x0006,     1,     32,      1,      0,      2,      1)  \
    /* UYVYUYVY...                  (1 plane) */ \
    F(UYVY,         0x0007,     1,     32,      1,      0,      2,      1)  \
    /* YVYUYVYU...                  (1 plane) */ \
    F(YVYU,         0x0008,     1,     32,      1,      0,      2,      1)  \
    /* VYUYVYUY...                  (1 plane) */ \
    F(VYUY,         0x0009,     1,     32,      1,      0,      2,      1)  \
    /* YYYY... VVVV... UUUU         (3 plane) */ \
    F(YVU420P,      0x000A,     3,      8,      1,      1,      2,      2)  \
    /* YYYY... VU...                (2 plane) */ \
    F(YVU420SP,     0x000B,     2,      8,      1,      1,      2,      2)  \
    /* YYYY... VUVU...              (2 plane) */ \
    F(YVU422SP,     0x000C,     2,      8,      1,      0,      2,      1)  \
    /* YYYY... UUUU... VVVV         (3 plane) */ \
    F(YUV444P,      0x000D,     3,      8,      0,      0,      1,      1)  \
    /* YYYY... UVUV...              (2 plane) */ \
    F(YUV444SP,     0x000E,     2,      8,      0,      0,      1,      1)  \
    /* YYYY... UVUV... 10bit        (2 plane) */ \
    F(YUV420SP10,   0x000F,     2,     10,      1,      1,      4,      2)  \
    /* 24-bit RGB */ \
    F(RGB888,       0x1001,     1,     24,      0,      0,      1,      1)  \
    /* 24-bit RGB */ \
    F(BGR888,       0x1002,     1,     24,      0,      0,      1,      1)  \
    /* 32-bit RGB */ \
    F(ARGB8888,     0x1003,     1,     32,      0,      0,      1,      1)  \
    /* 32-bit RGB */ \
    F(ABGR8888,     0x1004,     1,     32,      0,      0,      1,      1)  \
    /* 32-bit RGB */ \
    F(BGRA8888,     0x1005,     1,     32,      0,      0,      1,      1)  \
    /* 32-bit RGB */ \
    F(RGBA8888,     0x1006,     1,     32,      0,      0,      1,      1)  \
    /* 8-bit raw */ \
    F(SBGGR8,       0x2001,     1,      8,      0,      0,      2,      2)  \
    /* 8-bit raw */ \
    F(SGBRG8,       0x2002,     1,      8,      0,      0,      2,      2)  \
    /* 8-bit raw */ \
    F(SGRBG8,       0x2003,     1,      8,      0,      0,      2,      2)  \
    /* 8-bit raw */ \
    F(SRGGB8,       0x2004,     1,      8,      0,      0,      2,      2)  \
    /* 10-bit raw */ \
    F(SBGGR10,      0x2005,     1,     10,      0,      0,      4,      2)  \
    /* 10-bit raw */ \
    F(SGBRG10,      0x2006,     1,     10,      0,      0,      4,      2)  \
    /* 10-bit raw */ \
    F(SGRBG10,      0x2007,     1,     10,      0,      0,      4,      2)  \
    /* 10-bit raw */ \
    F(SRGGB10,      0x2008,     1,     10,      0,      0,      4,      2)  \
    /* 12-bit raw */ \
    F(SBGGR12,      0x2009,     1,     12,      0,      0,      2,      2)  \
    /* 12-bit raw */ \
    F(SGBRG12,      0x200A,     1,     12,      0,      0,      2,      2)  \
    /* 12-bit raw */ \
    F(SGRBG12,      0x200B,     1,     12,      0,      0,      2,      2)  \
    /* 12-bit raw */ \
    F(SRGGB12,      0x200C,     1,     12,      0,      0,      2,      2)  \
    /* 16-bit raw */ \
    F(SBGGR16,      0x200D,     1,     16,      0,      0,      2,      2)  \
    /* 16-bit raw */ \
    F(SGBRG16,      0x200E,     1,     16,      0,      0,      2,      2)  \
    /* 16-bit raw */ \
    F(SGRBG16,      0x200F,     1,     16,      0,      0,      2,      2)  \
    /* 16-bit raw */ \
    F(SRGGB16,      0x2010,     1,     16,      0,      0,      2,      2)
    
namespace mpp {

enum class Format : uint32_t
{
    NONE    = 0x0000,
#define CREATE_ENUM(enumerator, value, ...)    enumerator = value,
    MPP_FORMAT_TOKENS(CREATE_ENUM)
#undef  CREATE_ENUM 
};
}