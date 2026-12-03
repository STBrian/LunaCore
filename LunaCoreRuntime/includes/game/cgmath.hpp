#pragma once

#include "./gmath.h"

namespace gstd {
    inline float sinf(float x) { return gstd_sinf(x); }
    inline float cosf(float x) { return gstd_cosf(x); }
    inline float tanf(float x) { return gstd_tanf(x); }
    inline float acosf(float x) { return gstd_acosf(x); }
    inline float atanf(float x) { return gstd_atanf(x); }
    inline float atan2f(float y, float x) { return gstd_atan2f(y, x); }
    inline float ceilf(float x) { return gstd_ceilf(x); }
    inline float floorf(float x) { return gstd_floorf(x); }
    inline float truncf(float x) { return gstd_truncf(x); }
    inline float roundf(float x) { return gstd_roundf(x); }
    inline float rintf(float x) { return gstd_rintf(x); }
    inline float fmodf(float x, float y) { return gstd_fmodf(x, y); }
    inline float logf(float x) { return gstd_logf(x); }
    inline float powf(float x, float y) { return gstd_powf(x, y); }
    inline double sin(double x) { return gstd_sin(x); }
}
