#pragma once

#include "./gstdlib.h"
#include "./cgmalloc.hpp"
#include "./cgstring.hpp"
#include "./cgstdio.hpp"

namespace gstd {
    using div_t = gstd_div_t;

    inline int atoi(const char* s) { return gstd_atoi(s); }
    inline long atol(const char* s) { return gstd_atol(s); }
    inline double atof(const char* s) { return gstd_atof(s); }
    inline long strtol(const char* s, char** endptr, int base) { return gstd_strtol(s, endptr, base); }
    inline unsigned long strtoul(const char* s, char** endptr, int base) { return gstd_strtoul(s, endptr, base); }
    inline unsigned long long strtoull(const char* s, char** endptr, int base) { return gstd_strtoull(s, endptr, base); }
    inline float strtof(const char* s, char** endptr) { return gstd_strtof(s, endptr); }
    inline double strtod(const char* s, char** endptr) { return gstd_strtod(s, endptr); }
    inline void qsort(void* base, size_t nmemb, size_t size, int (*compar)(const void*, const void*)) {
        gstd_qsort(base, nmemb, size, compar);
    }
    inline long long llabs(long long j) { return gstd_llabs(j); }
    inline div_t div(int numer, int denom) { return gstd_div(numer, denom); }
}
