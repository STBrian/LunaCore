#pragma once

#include "./types.h"
#include "./asserts.h"

// Note: The game's ARM RVCT libc uses 32-bit time_t and a 44-byte struct tm
// (different from devkitARM newlib's 64-bit time_t and 36-byte struct tm).
typedef u32 gstd_time_t;
ASSERT_SIZE(gstd_time_t, 4);

typedef struct gstd_tm {
    int tm_sec;     // +0x00
    int tm_min;     // +0x04
    int tm_hour;    // +0x08
    int tm_mday;    // +0x0c
    int tm_mon;     // +0x10
    int tm_year;    // +0x14
    int tm_wday;    // +0x18
    int tm_yday;    // +0x1c
    int tm_isdst;   // +0x20
    int _reserved[2]; // +0x24..+0x2b (gmtime_r clears 44 bytes on error)
} gstd_tm;
ASSERT_SIZE(gstd_tm, 44);

// Verified THUMB time functions from the game binary
#define _GameGmtimePTR   ((gstd_tm*(*)(const gstd_time_t*))(0x001004cc | 1))              // THUMB
#define _GameGmtimeRPTR  ((gstd_tm*(*)(const gstd_time_t*, gstd_tm*))(0x00100fa8 | 1))    // THUMB
#define _GameAsctimePTR  ((char*(*)(const gstd_tm*))(0x00100528 | 1))                     // THUMB
#define _GameAsctimeRPTR ((char*(*)(const gstd_tm*, char*))(0x00101044 | 1))              // THUMB

#define gstd_gmtime(timer)              _GameGmtimePTR(timer)
#define gstd_gmtime_r(timer, result)    _GameGmtimeRPTR(timer, result)
#define gstd_asctime(timeptr)           _GameAsctimePTR(timeptr)
#define gstd_asctime_r(timeptr, buf)    _GameAsctimeRPTR(timeptr, buf)

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NOSTDLIB_BUILD
    gstd_tm* gmtime(const gstd_time_t* timer);
    gstd_tm* gmtime_r(const gstd_time_t* timer, gstd_tm* result);
    char* asctime(const gstd_tm* timeptr);
    char* asctime_r(const gstd_tm* timeptr, char* buf);

    #ifdef GSTDLIB_MAIN
    gstd_tm* gmtime(const gstd_time_t* timer) { return gstd_gmtime(timer); }
    gstd_tm* gmtime_r(const gstd_time_t* timer, gstd_tm* result) { return gstd_gmtime_r(timer, result); }
    char* asctime(const gstd_tm* timeptr) { return gstd_asctime(timeptr); }
    char* asctime_r(const gstd_tm* timeptr, char* buf) { return gstd_asctime_r(timeptr, buf); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
