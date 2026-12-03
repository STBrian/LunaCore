#pragma once

#include "./gstring.h"

namespace gstd {
    inline size_t strlen(const char* s) { return gstd_strlen(s); }
    inline char* strcpy(char* dst, const char* src) { return gstd_strcpy(dst, src); }
    inline char* strncpy(char* dst, const char* src, size_t n) { return gstd_strncpy(dst, src, n); }
    inline size_t strlcpy(char* dst, const char* src, size_t n) { return gstd_strlcpy(dst, src, n); }
    inline char* strcat(char* dst, const char* src) { return gstd_strcat(dst, src); }
    inline int strcmp(const char* s1, const char* s2) { return gstd_strcmp(s1, s2); }
    inline int strncasecmp(const char* s1, const char* s2, size_t n) { return gstd_strncasecmp(s1, s2, n); }
    inline char* strchr(const char* s, int c) { return gstd_strchr(s, c); }
    inline char* strrchr(const char* s, int c) { return gstd_strrchr(s, c); }
    inline char* strstr(const char* haystack, const char* needle) { return gstd_strstr(haystack, needle); }
    inline size_t strcspn(const char* s, const char* reject) { return gstd_strcspn(s, reject); }
    inline size_t strspn(const char* s, const char* accept) { return gstd_strspn(s, accept); }
    inline char* strpbrk(const char* s, const char* accept) { return gstd_strpbrk(s, accept); }
    inline char* strtok_r(char* s, const char* delim, char** saveptr) { return gstd_strtok_r(s, delim, saveptr); }
    inline char* strdup(const char* s) { return gstd_strdup(s); }

    inline void* memcpy(void* dst, const void* src, size_t n) { return gstd_memcpy(dst, src, n); }
    inline void* memmove(void* dst, const void* src, size_t n) { return gstd_memmove(dst, src, n); }
    inline void* memset(void* dst, int c, size_t n) { return gstd_memset(dst, c, n); }
    inline void memclr(void* dst, size_t n) { gstd_memclr(dst, n); }
    inline int memcmp(const void* s1, const void* s2, size_t n) { return gstd_memcmp(s1, s2, n); }
    inline void* memchr(const void* s, int c, size_t n) { return gstd_memchr(s, c, n); }
}
