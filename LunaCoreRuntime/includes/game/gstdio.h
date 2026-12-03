#pragma once

#include <stdarg.h>
#include "./types.h"

// Verified THUMB stdio formatting / scanning functions from the game binary
#define _GameSnprintfPTR  ((int(*)(char*, size_t, const char*, ...))(0x001000c0 | 1))     // THUMB
#define _GameVsnprintfPTR ((int(*)(char*, size_t, const char*, va_list))(0x00100120 | 1)) // THUMB
#define _GameSprintfPTR   ((int(*)(char*, const char*, ...))(0x00303ffc | 1))             // THUMB
#define _GameVsprintfPTR  ((int(*)(char*, const char*, va_list))(0x001000fc | 1))         // THUMB
#define _GameSscanfPTR    ((int(*)(const char*, const char*, ...))(0x00102d58 | 1))       // THUMB

#define gstd_snprintf(buffer, size, fmt, ...)   _GameSnprintfPTR(buffer, size, fmt, ##__VA_ARGS__)
#define gstd_vsnprintf(buffer, size, fmt, vals) _GameVsnprintfPTR(buffer, size, fmt, vals)
#define gstd_sprintf(buffer, fmt, ...)          _GameSprintfPTR(buffer, fmt, ##__VA_ARGS__)
#define gstd_vsprintf(buffer, fmt, vals)        _GameVsprintfPTR(buffer, fmt, vals)
#define gstd_sscanf(str, fmt, ...)              _GameSscanfPTR(str, fmt, ##__VA_ARGS__)

// Legacy convenience aliases
#define GameSnprintf(buffer, size, fmt, ...)    gstd_snprintf(buffer, size, fmt, ##__VA_ARGS__)
#define GameVsnprintf(buffer, size, fmt, vals)  gstd_vsnprintf(buffer, size, fmt, vals)

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NOSTDLIB_BUILD
    struct _reent;

    int snprintf(char* str, size_t size, const char* fmt, ...);
    int vsnprintf(char* buffer, size_t size, const char* fmt, va_list vals);
    int sprintf(char* str, const char* format, ...);
    int _sprintf_r(struct _reent* reent, char* str, const char* format, ...);
    int vsprintf(char* str, const char* format, va_list vals);
    int sscanf(const char* str, const char* format, ...);

    #ifdef GSTDLIB_MAIN
    int snprintf(char* str, size_t size, const char* fmt, ...) {
        va_list ap;
        va_start(ap, fmt);
        int ret = gstd_vsnprintf(str, size, fmt, ap);
        va_end(ap);
        return ret;
    }

    int vsnprintf(char* buffer, size_t size, const char* fmt, va_list vals) {
        return gstd_vsnprintf(buffer, size, fmt, vals);
    }

    int sprintf(char* str, const char* format, ...) {
        va_list ap;
        va_start(ap, format);
        int ret = gstd_vsprintf(str, format, ap);
        va_end(ap);
        return ret;
    }

    int _sprintf_r(struct _reent* reent, char* str, const char* format, ...) {
        (void)reent;
        va_list ap;
        va_start(ap, format);
        int ret = gstd_vsprintf(str, format, ap);
        va_end(ap);
        return ret;
    }

    int vsprintf(char* str, const char* format, va_list vals) {
        return gstd_vsprintf(str, format, vals);
    }

    NAKED int sscanf(const char* str UNUSED, const char* format UNUSED, ...) {
        __asm__ __volatile__ (
            "ldr r12, =%0\n"
            "bx r12\n"
            : : "i"(0x00102d58 | 1)
        );
    }
    #endif
#endif

#ifdef __cplusplus
}
#endif
