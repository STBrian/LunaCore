#pragma once

#include "./gwchar.h"

namespace gstd {
    using wchar_t16 = gstd_wchar_t;

    inline size_t wcslen(const gstd_wchar_t* s) { return gstd_wcslen(s); }
    inline gstd_wchar_t* wcsncpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n) { return gstd_wcsncpy(dst, src, n); }
    inline int wcsncmp(const gstd_wchar_t* s1, const gstd_wchar_t* s2, size_t n) { return gstd_wcsncmp(s1, s2, n); }
    inline gstd_wchar_t* wmemcpy(gstd_wchar_t* dst, const gstd_wchar_t* src, size_t n) { return gstd_wmemcpy(dst, src, n); }
    inline gstd_wchar_t* wmemset(gstd_wchar_t* dst, gstd_wchar_t wc, size_t n) { return gstd_wmemset(dst, wc, n); }
}
