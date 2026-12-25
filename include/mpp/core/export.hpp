#pragma once

#ifdef MPP_API
#undef MPP_API
#endif

#ifdef MPP_PLUGIN_API
#undef MPP_PLUGIN_API
#endif

#define MPP_API
#define MPP_PLUGIN_API
// #define MPP_WIN_OS