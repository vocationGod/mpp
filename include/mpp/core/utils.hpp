#pragma once
#include <mpp/format>
#include <mpp/media>
#include <string>

namespace mpp {

/** 对齐 */
constexpr int align(int v, int a)
{
    return a ? (v + a - 1) / a * a : v; 
}

/** 像素格式名称 */
inline std::string toString(mpp::Format format)
{
    switch(format) {
#define CREATE_CASE(enumerator, ...)  case mpp::Format::enumerator : return #enumerator;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return "NONE";
}

/** 音/视频编解码类型名称 */
inline std::string toString(mpp::Media media)
{
    switch(media) {
#define CREATE_CASE(enumerator, ...)  case mpp::Media::enumerator : return #enumerator;
        MPP_MEDIA_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return "NONE";
}

/** 像素格式枚举值 */
constexpr uint32_t toUInt(mpp::Format format)
{
    switch(format) {
#define CREATE_CASE(enumerator, value, ...)  case mpp::Format::enumerator : return value;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return 0;    
}

/** 音/视频编解码类型枚举值 */
constexpr uint32_t toUInt(mpp::Media media)
{
    switch(media) {
#define CREATE_CASE(enumerator, value, ...)  case mpp::Media::enumerator : return value;
        MPP_MEDIA_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return 0;    
}

/** 值转像素格式枚举 */
constexpr mpp::Format toFormat(uint32_t format)
{
    switch(format) {
#define CREATE_CASE(enumerator, value, ...)  case value : return mpp::Format::enumerator;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return mpp::Format::NONE; 
}

/** 值转像素格式枚举 */
constexpr mpp::Media toMedia(uint32_t media)
{
    switch(media) {
#define CREATE_CASE(enumerator, value, ...)  case value : return mpp::Media::enumerator;
        MPP_MEDIA_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return mpp::Media::NONE;    
}

/** 图像类型平面数量 */
constexpr int planeCount(mpp::Format format)
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, ...)  case mpp::Format::enumerator : return planes;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return 0;
}

/** 存储单元位数 */
constexpr int unitBits(mpp::Format format)
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, bits, ...)  case mpp::Format::enumerator : return bits;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef  CREATE_CASE
    }

    return 0;
}

/** 色度水平降采样 log2 */
constexpr int hs(Format format) 
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, bits, h, ...) case Format::enumerator: return h;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef CREATE_CASE
    }
    return 0;
}

/** 色度垂直降采样 log2 */
constexpr int vs(Format format) 
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, bits, h, s, ...) case Format::enumerator: return s;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef CREATE_CASE
    }
    return 0;
}

/** 宽度粒度 */
constexpr int wa(Format format) 
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, bits, h, s, wa, ...) case Format::enumerator: return wa;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef CREATE_CASE
    }
    return 1;
}

/** 高度粒度 */
constexpr int ha(Format format) 
{
    switch(format) {
#define CREATE_CASE(enumerator, value, planes, bits, h, s, wa, ha) case Format::enumerator: return ha;
        MPP_FORMAT_TOKENS(CREATE_CASE)
#undef CREATE_CASE
    }
    return 1;
}
}