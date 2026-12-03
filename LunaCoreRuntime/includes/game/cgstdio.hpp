#pragma once

#include "./gstdio.h"

namespace gstd {
    inline int snprintf(char* str, size_t size, const char* fmt, ...) {
        va_list ap;
        va_start(ap, fmt);
        int ret = gstd_vsnprintf(str, size, fmt, ap);
        va_end(ap);
        return ret;
    }

    inline int vsnprintf(char* buffer, size_t size, const char* fmt, va_list vals) {
        return gstd_vsnprintf(buffer, size, fmt, vals);
    }

    inline int sprintf(char* str, const char* fmt, ...) {
        va_list ap;
        va_start(ap, fmt);
        int ret = gstd_vsprintf(str, fmt, ap);
        va_end(ap);
        return ret;
    }

    inline int vsprintf(char* str, const char* fmt, va_list vals) {
        return gstd_vsprintf(str, fmt, vals);
    }

    template <typename... Args>
    inline int sscanf(const char* str, const char* fmt, Args... args) {
        return gstd_sscanf(str, fmt, args...);
    }
}
