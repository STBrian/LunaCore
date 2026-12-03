#pragma once

#include "./types.h"

// Verified ARM / THUMB string & memory functions from the game binary
#define _GameStrlenPTR      ((size_t(*)(const char*))(0x002fe990))              // ARM
#define _GameStrcpyPTR      ((char*(*)(char*, const char*))(0x002fe9f8))        // ARM
#define _GameStrncpyPTR     ((char*(*)(char*, const char*, size_t))(0x001216b8))// ARM
#define _GameStrlcpyPTR     ((size_t(*)(char*, const char*, size_t))(0x001383f4))// ARM
#define _GameStrcatPTR      ((char*(*)(char*, const char*))(0x00100174 | 1))    // THUMB
#define _GameStrcmpPTR      ((int(*)(const char*, const char*))(0x002ff2f8))    // ARM
#define _GameStrncasecmpPTR ((int(*)(const char*, const char*, size_t))(0x00100eea | 1)) // THUMB
#define _GameStrchrPTR      ((char*(*)(const char*, int))(0x00101530 | 1))      // THUMB
#define _GameStrrchrPTR     ((char*(*)(const char*, int))(0x00100f18 | 1))      // THUMB
#define _GameStrstrPTR      ((char*(*)(const char*, const char*))(0x00101546 | 1)) // THUMB
#define _GameStrcspnPTR     ((size_t(*)(const char*, const char*))(0x00103220 | 1)) // THUMB
#define _GameStrspnPTR      ((size_t(*)(const char*, const char*))(0x00103262 | 1)) // THUMB
#define _GameStrpbrkPTR     ((char*(*)(const char*, const char*))(0x00103242 | 1))  // THUMB
#define _GameStrtokRPTR     ((char*(*)(char*, const char*, char**))(0x00103548 | 1)) // THUMB
#define _GameStrdupPTR      ((char*(*)(const char*))(0x0010f494))               // ARM

#define _GameMemcpyPTR      ((void*(*)(void*, const void*, size_t))(0x002feba8 | 1)) // THUMB (saves r0, calls __aeabi_memcpy)
#define _GameAeabiMemcpyPTR ((void(*)(void*, const void*, size_t))(0x003001d0))      // ARM (__aeabi_memcpy, clobbers r0)
#define _GameMemmovePTR     ((void*(*)(void*, const void*, size_t))(0x001384bc))     // ARM (saves r0, calls __aeabi_memmove)
#define _GameAeabiMemmovePTR ((void(*)(void*, const void*, size_t))(0x003006b0))     // ARM (__aeabi_memmove, clobbers r0)
#define _GameAeabiMemsetPTR ((void(*)(void*, size_t, int))(0x00125f14))              // ARM (__aeabi_memset: dst, n, c)
#define _GameAeabiMemclrPTR ((void(*)(void*, size_t))(0x00121678))                   // ARM (__aeabi_memclr: dst, n)
#define _GameMemcmpPTR      ((int(*)(const void*, const void*, size_t))(0x00101b44 | 1)) // THUMB
#define _GameMemchrPTR      ((void*(*)(const void*, int, size_t))(0x00101580 | 1))   // THUMB

#define gstd_strlen(s)                  _GameStrlenPTR(s)
#define gstd_strcpy(dst, src)           _GameStrcpyPTR(dst, src)
#define gstd_strncpy(dst, src, n)       _GameStrncpyPTR(dst, src, n)
#define gstd_strlcpy(dst, src, n)       _GameStrlcpyPTR(dst, src, n)
#define gstd_strcat(dst, src)           _GameStrcatPTR(dst, src)
#define gstd_strcmp(s1, s2)             _GameStrcmpPTR(s1, s2)
#define gstd_strncasecmp(s1, s2, n)     _GameStrncasecmpPTR(s1, s2, n)
#define gstd_strchr(s, c)               _GameStrchrPTR(s, c)
#define gstd_strrchr(s, c)              _GameStrrchrPTR(s, c)
#define gstd_strstr(haystack, needle)   _GameStrstrPTR(haystack, needle)
#define gstd_strcspn(s, reject)         _GameStrcspnPTR(s, reject)
#define gstd_strspn(s, accept)          _GameStrspnPTR(s, accept)
#define gstd_strpbrk(s, accept)         _GameStrpbrkPTR(s, accept)
#define gstd_strtok_r(s, delim, save)   _GameStrtokRPTR(s, delim, save)
#define gstd_strdup(s)                  _GameStrdupPTR(s)

#define gstd_memcpy(dst, src, n)        _GameMemcpyPTR(dst, src, n)
#define gstd_memmove(dst, src, n)       _GameMemmovePTR(dst, src, n)
#define gstd_memclr(dst, n)             _GameAeabiMemclrPTR(dst, n)
#define gstd_memcmp(s1, s2, n)          _GameMemcmpPTR(s1, s2, n)
#define gstd_memchr(s, c, n)            _GameMemchrPTR(s, c, n)

// Legacy convenience alias
#define GameStrlen(s)                   gstd_strlen(s)

#ifdef __cplusplus
extern "C" {
#endif

static inline void* gstd_memset(void* dst, int c, size_t n) {
    _GameAeabiMemsetPTR(dst, n, c);
    return dst;
}

#ifdef NOSTDLIB_BUILD
    size_t strlen(const char* s);
    char* strcpy(char* dst, const char* src);
    char* strncpy(char* dst, const char* src, size_t n);
    size_t strlcpy(char* dst, const char* src, size_t n);
    char* strcat(char* dst, const char* src);
    int strcmp(const char* s1, const char* s2);
    int strncasecmp(const char* s1, const char* s2, size_t n);
    char* strchr(const char* s, int c);
    char* strrchr(const char* s, int c);
    char* strstr(const char* haystack, const char* needle);
    size_t strcspn(const char* s, const char* reject);
    size_t strspn(const char* s, const char* accept);
    char* strpbrk(const char* s, const char* accept);
    char* strtok_r(char* s, const char* delim, char** saveptr);
    char* strdup(const char* s);

    void* memcpy(void* dst, const void* src, size_t n);
    void* memmove(void* dst, const void* src, size_t n);
    void* memset(void* dst, int c, size_t n);
    int memcmp(const void* s1, const void* s2, size_t n);
    void* memchr(const void* s, int c, size_t n);

    #ifdef GSTDLIB_MAIN
    size_t strlen(const char* s) { return gstd_strlen(s); }
    char* strcpy(char* dst, const char* src) { return gstd_strcpy(dst, src); }
    char* strncpy(char* dst, const char* src, size_t n) { return gstd_strncpy(dst, src, n); }
    size_t strlcpy(char* dst, const char* src, size_t n) { return gstd_strlcpy(dst, src, n); }
    char* strcat(char* dst, const char* src) { return gstd_strcat(dst, src); }
    int strcmp(const char* s1, const char* s2) { return gstd_strcmp(s1, s2); }
    int strncasecmp(const char* s1, const char* s2, size_t n) { return gstd_strncasecmp(s1, s2, n); }
    char* strchr(const char* s, int c) { return gstd_strchr(s, c); }
    char* strrchr(const char* s, int c) { return gstd_strrchr(s, c); }
    char* strstr(const char* haystack, const char* needle) { return gstd_strstr(haystack, needle); }
    size_t strcspn(const char* s, const char* reject) { return gstd_strcspn(s, reject); }
    size_t strspn(const char* s, const char* accept) { return gstd_strspn(s, accept); }
    char* strpbrk(const char* s, const char* accept) { return gstd_strpbrk(s, accept); }
    char* strtok_r(char* s, const char* delim, char** saveptr) { return gstd_strtok_r(s, delim, saveptr); }
    char* strdup(const char* s) { return gstd_strdup(s); }

    void* memcpy(void* dst, const void* src, size_t n) { return gstd_memcpy(dst, src, n); }
    void* memmove(void* dst, const void* src, size_t n) { return gstd_memmove(dst, src, n); }
    void* memset(void* dst, int c, size_t n) { return gstd_memset(dst, c, n); }
    int memcmp(const void* s1, const void* s2, size_t n) { return gstd_memcmp(s1, s2, n); }
    void* memchr(const void* s, int c, size_t n) { return gstd_memchr(s, c, n); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
