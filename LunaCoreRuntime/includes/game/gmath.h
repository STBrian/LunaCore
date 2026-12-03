#pragma once

#include "./types.h"

// Verified ARM hardfp (VFP) math functions from the game binary
#define _GameSinfPTR    ((float(*)(float))(0x00124e1c))          // ARM (hardfp s0 -> s0)
#define _GameCosfPTR    ((float(*)(float))(0x00124f94))          // ARM (hardfp s0 -> s0)
#define _GameTanfPTR    ((float(*)(float))(0x0074ff58))          // ARM (hardfp s0 -> s0)
#define _GameAcosfPTR   ((float(*)(float))(0x0074ec58))          // ARM (hardfp s0 -> s0)
#define _GameAtanfPTR   ((float(*)(float))(0x0074eff8))          // ARM (hardfp s0 -> s0)
#define _GameAtan2fPTR  ((float(*)(float, float))(0x0074ed84))   // ARM (hardfp s0, s1 -> s0)
#define _GameCeilfPTR   ((float(*)(float))(0x0074f1b0))          // ARM (hardfp s0 -> s0)
#define _GameFloorfPTR  ((float(*)(float))(0x0074f240))          // ARM (hardfp s0 -> s0)
#define _GameTruncfPTR  ((float(*)(float))(0x00750108))          // ARM (hardfp s0 -> s0)
#define _GameRoundfPTR  ((float(*)(float))(0x0074fd78))          // ARM (hardfp s0 -> s0)
#define _GameRintfPTR   ((float(*)(float))(0x0074f5d0))          // ARM (hardfp s0 -> s0)
#define _GameFmodfPTR   ((float(*)(float, float))(0x0074f334))   // ARM (hardfp s0, s1 -> s0)
#define _GameLogfPTR    ((float(*)(float))(0x0074f40c))          // ARM (hardfp s0 -> s0)
#define _GamePowfPTR    ((float(*)(float, float))(0x0074f618))   // ARM (hardfp s0, s1 -> s0)
#define _GameSinPTR     ((double(*)(double))(0x0074fe38))        // ARM (hardfp d0 -> d0)

#define gstd_sinf(x)        _GameSinfPTR(x)
#define gstd_cosf(x)        _GameCosfPTR(x)
#define gstd_tanf(x)        _GameTanfPTR(x)
#define gstd_acosf(x)       _GameAcosfPTR(x)
#define gstd_atanf(x)       _GameAtanfPTR(x)
#define gstd_atan2f(y, x)   _GameAtan2fPTR(y, x)
#define gstd_ceilf(x)       _GameCeilfPTR(x)
#define gstd_floorf(x)      _GameFloorfPTR(x)
#define gstd_truncf(x)      _GameTruncfPTR(x)
#define gstd_roundf(x)      _GameRoundfPTR(x)
#define gstd_rintf(x)       _GameRintfPTR(x)
#define gstd_fmodf(x, y)    _GameFmodfPTR(x, y)
#define gstd_logf(x)        _GameLogfPTR(x)
#define gstd_powf(x, y)     _GamePowfPTR(x, y)
#define gstd_sin(x)         _GameSinPTR(x)

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NOSTDLIB_BUILD
    float sinf(float x);
    float cosf(float x);
    float tanf(float x);
    float acosf(float x);
    float atanf(float x);
    float atan2f(float y, float x);
    float ceilf(float x);
    float floorf(float x);
    float truncf(float x);
    float roundf(float x);
    float rintf(float x);
    float fmodf(float x, float y);
    float logf(float x);
    float powf(float x, float y);
    double sin(double x);

    #ifdef GSTDLIB_MAIN
    float sinf(float x) { return gstd_sinf(x); }
    float cosf(float x) { return gstd_cosf(x); }
    float tanf(float x) { return gstd_tanf(x); }
    float acosf(float x) { return gstd_acosf(x); }
    float atanf(float x) { return gstd_atanf(x); }
    float atan2f(float y, float x) { return gstd_atan2f(y, x); }
    float ceilf(float x) { return gstd_ceilf(x); }
    float floorf(float x) { return gstd_floorf(x); }
    float truncf(float x) { return gstd_truncf(x); }
    float roundf(float x) { return gstd_roundf(x); }
    float rintf(float x) { return gstd_rintf(x); }
    float fmodf(float x, float y) { return gstd_fmodf(x, y); }
    float logf(float x) { return gstd_logf(x); }
    float powf(float x, float y) { return gstd_powf(x, y); }
    double sin(double x) { return gstd_sin(x); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
