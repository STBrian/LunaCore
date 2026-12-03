#pragma once

#include "./types.h"
#include "./asserts.h"

#if defined(__has_include)
    #if __has_include(<stdlib.h>)
        #include <stdlib.h>
    #endif
#elif defined(__STDC_HOSTED__) && __STDC_HOSTED__
    #include <stdlib.h>
#endif

#if !defined(_STDLIB_H_) && !defined(_STDLIB_H) && !defined(__div_t_defined)
typedef struct {
    int quot;
    int rem;
} div_t;
#define __div_t_defined 1
#endif

#include "./gmalloc.h"
#include "./gstring.h"
#include "./gstdio.h"

// Verified ARM / THUMB stdlib functions from the game binary
#define _GameAtoiPTR      ((int(*)(const char*))(0x00102da0 | 1))                           // THUMB
#define _GameAtofPTR      ((double(*)(const char*))(0x0074f168))                            // ARM (hardfp d0)
#define _GameStrtolPTR    ((long(*)(const char*, char**, int))(0x00100048 | 1))             // THUMB
#define _GameStrtoulPTR   ((unsigned long(*)(const char*, char**, int))(0x00102dba | 1))    // THUMB
#define _GameStrtoullPTR  ((unsigned long long(*)(const char*, char**, int))(0x00103374 | 1)) // THUMB
#define _GameStrtofPTR    ((float(*)(const char*, char**))(0x0074ff20))                     // ARM (hardfp s0)
#define _GameStrtodIntPTR ((int(*)(double*, const char*, char**))(0x00303c54 | 1))          // THUMB
#define _GameQsortPTR     ((void(*)(void*, size_t, size_t, int(*)(const void*, const void*)))(0x0010318e | 1)) // THUMB
#define _GameLlabsPTR     ((long long(*)(long long))(0x00102f2a | 1))                       // THUMB

typedef div_t gstd_div_t;
ASSERT_SIZE(div_t, 8);

#define _GameDivPTR       ((void(*)(div_t*, int, int))(0x00102f18 | 1))                     // THUMB

#define gstd_atoi(s)                         _GameAtoiPTR(s)
#define gstd_atof(s)                         _GameAtofPTR(s)
#define gstd_strtol(s, endptr, base)         _GameStrtolPTR(s, endptr, base)
#define gstd_strtoul(s, endptr, base)        _GameStrtoulPTR(s, endptr, base)
#define gstd_strtoull(s, endptr, base)       _GameStrtoullPTR(s, endptr, base)
#define gstd_strtof(s, endptr)               _GameStrtofPTR(s, endptr)
#define gstd_qsort(base, nmemb, size, cmp)   _GameQsortPTR(base, nmemb, size, cmp)
#define gstd_llabs(j)                        _GameLlabsPTR(j)

#ifdef __cplusplus
extern "C" {
#endif

static inline long gstd_atol(const char* s) {
    return gstd_strtol(s, NULL, 10);
}

static inline double gstd_strtod(const char* s, char** endptr) {
    double result = 0.0;
    _GameStrtodIntPTR(&result, s, endptr);
    return result;
}

static inline div_t gstd_div(int numer, int denom) {
    div_t res;
    _GameDivPTR(&res, numer, denom);
    return res;
}

#ifdef NOSTDLIB_BUILD
    struct _reent;

    int atoi(const char* s);
    long atol(const char* s);
    double atof(const char* s);
    long strtol(const char* s, char** endptr, int base);
    long _strtol_r(struct _reent* reent, const char* s, char** endptr, int base);
    unsigned long strtoul(const char* s, char** endptr, int base);
    unsigned long _strtoul_r(struct _reent* reent, const char* s, char** endptr, int base);
    unsigned long long strtoull(const char* s, char** endptr, int base);
    unsigned long long _strtoull_r(struct _reent* reent, const char* s, char** endptr, int base);
    float strtof(const char* s, char** endptr);
    double strtod(const char* s, char** endptr);
    double _strtod_r(struct _reent* reent, const char* s, char** endptr);
    void qsort(void* base, size_t nmemb, size_t size, int (*compar)(const void*, const void*));
    long long llabs(long long j);
    div_t div(int numer, int denom);

    #ifdef GSTDLIB_MAIN
    int atoi(const char* s) { return gstd_atoi(s); }
    long atol(const char* s) { return gstd_atol(s); }
    double atof(const char* s) { return gstd_atof(s); }
    long strtol(const char* s, char** endptr, int base) { return gstd_strtol(s, endptr, base); }
    long _strtol_r(struct _reent* reent, const char* s, char** endptr, int base) {
        (void)reent;
        return gstd_strtol(s, endptr, base);
    }
    unsigned long strtoul(const char* s, char** endptr, int base) { return gstd_strtoul(s, endptr, base); }
    unsigned long _strtoul_r(struct _reent* reent, const char* s, char** endptr, int base) {
        (void)reent;
        return gstd_strtoul(s, endptr, base);
    }
    unsigned long long strtoull(const char* s, char** endptr, int base) { return gstd_strtoull(s, endptr, base); }
    unsigned long long _strtoull_r(struct _reent* reent, const char* s, char** endptr, int base) {
        (void)reent;
        return gstd_strtoull(s, endptr, base);
    }
    float strtof(const char* s, char** endptr) { return gstd_strtof(s, endptr); }
    double strtod(const char* s, char** endptr) { return gstd_strtod(s, endptr); }
    double _strtod_r(struct _reent* reent, const char* s, char** endptr) {
        (void)reent;
        return gstd_strtod(s, endptr);
    }
    void qsort(void* base, size_t nmemb, size_t size, int (*compar)(const void*, const void*)) {
        gstd_qsort(base, nmemb, size, compar);
    }
    long long llabs(long long j) { return gstd_llabs(j); }
    div_t div(int numer, int denom) { return gstd_div(numer, denom); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
