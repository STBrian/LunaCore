#pragma once

#include "./types.h"
#include "./asserts.h"

// Note: The game's ARM RVCT libc uses 16-bit wchar_t (UTF-16), NOT devkitARM's 32-bit wchar_t.
typedef u16 gstd_wchar_t;
ASSERT_SIZE(gstd_wchar_t, 2);

// Verified THUMB wide-character string/memory functions from the game binary
#define _GameWcslenPTR  ((size_t(*)(const gstd_wchar_t*))(0x0010156e | 1))                           // THUMB
#define _GameWcsncpyPTR ((gstd_wchar_t*(*)(gstd_wchar_t*, const gstd_wchar_t*, size_t))(0x00103282 | 1)) // THUMB
#define _GameWcsncmpPTR ((int(*)(const gstd_wchar_t*, const gstd_wchar_t*, size_t))(0x001032a8 | 1)) // THUMB
#define _GameWmemcpyPTR ((gstd_wchar_t*(*)(gstd_wchar_t*, const gstd_wchar_t*, size_t))(0x0010329e | 1)) // THUMB
#define _GameWmemsetPTR ((gstd_wchar_t*(*)(gstd_wchar_t*, gstd_wchar_t, size_t))(0x001032d0 | 1))    // THUMB

#define gstd_wcslen(s)              _GameWcslenPTR(s)
#define gstd_wcsncpy(dst, src, n)   _GameWcsncpyPTR(dst, src, n)
#define gstd_wcsncmp(s1, s2, n)     _GameWcsncmpPTR(s1, s2, n)
#define gstd_wmemcpy(dst, src, n)   _GameWmemcpyPTR(dst, src, n)
#define gstd_wmemset(dst, wc, n)    _GameWmemsetPTR(dst, wc, n)

#ifdef __cplusplus
extern "C" {
#endif

#ifdef NOSTDLIB_BUILD
    size_t wcslen(const gstd_wchar_t* s);
    gstd_wchar_t* wcsncpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n);
    int wcsncmp(const gstd_wchar_t* s1, const gstd_wchar_t* s2, size_t n);
    gstd_wchar_t* wmemcpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n);
    gstd_wchar_t* wmemset(gstd_wchar_t* dst, gstd_wchar_t wc, size_t n);

    #ifdef GSTDLIB_MAIN
    size_t wcslen(const gstd_wchar_t* s) { return gstd_wcslen(s); }
    gstd_wchar_t* wcsncpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n) { return gstd_wcsncpy(dst, src, n); }
    int wcsncmp(const gstd_wchar_t* s1, const gstd_wchar_t* s2, size_t n) { return gstd_wcsncmp(s1, s2, n); }
    gstd_wchar_t* wmemcpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n) { return gstd_wmemcpy(dst, src, n); }
    gstd_wchar_t* wmemset(gstd_wchar_t* dst, gstd_wchar_t wc, size_t n) { return gstd_wmemset(dst, wc, n); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
