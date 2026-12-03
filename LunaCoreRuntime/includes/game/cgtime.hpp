#pragma once

#include "./gtime.h"

namespace gstd {
    using time_t = gstd_time_t;
    using tm = gstd_tm;

    inline tm* gmtime(const time_t* timer) { return gstd_gmtime(timer); }
    inline tm* gmtime_r(const time_t* timer, tm* result) { return gstd_gmtime_r(timer, result); }
    inline char* asctime(const tm* timeptr) { return gstd_asctime(timeptr); }
    inline char* asctime_r(const tm* timeptr, char* buf) { return gstd_asctime_r(timeptr, buf); }
}
