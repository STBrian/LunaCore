#pragma once

#include "./types.h"

// Verified ARM / THUMB ctype functions from the game binary (ARM RVCT ctype table)
#define _GameCtypeTablePTR ((const unsigned char**(*)(void))(0x002fe5e0)) // ARM (__rt_ctype_table)
#define _GameTolowerPTR    ((int(*)(int))(0x002ffd90 | 1))                // THUMB

#define _GSTD_CTYPE_S 0x01 // whitespace
#define _GSTD_CTYPE_P 0x02 // punctuation
#define _GSTD_CTYPE_B 0x04 // blank (' ')
#define _GSTD_CTYPE_L 0x08 // lowercase
#define _GSTD_CTYPE_U 0x10 // uppercase
#define _GSTD_CTYPE_N 0x20 // decimal digit
#define _GSTD_CTYPE_C 0x40 // control
#define _GSTD_CTYPE_X 0x80 // hex letter (a-f, A-F)

#define gstd_tolower(c) _GameTolowerPTR(c)

#ifdef __cplusplus
extern "C" {
#endif

static inline unsigned char _gstd_ctype_lookup(int c) {
    if (c < -1 || c > 255) return 0;
    return (*_GameCtypeTablePTR())[c];
}

static inline int gstd_isspace(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_S) != 0; }
static inline int gstd_ispunct(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_P) != 0; }
static inline int gstd_islower(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_L) != 0; }
static inline int gstd_isupper(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_U) != 0; }
static inline int gstd_isdigit(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_N) != 0; }
static inline int gstd_iscntrl(int c)  { return (_gstd_ctype_lookup(c) & _GSTD_CTYPE_C) != 0; }
static inline int gstd_isalpha(int c)  { return (_gstd_ctype_lookup(c) & (_GSTD_CTYPE_L | _GSTD_CTYPE_U | _GSTD_CTYPE_X)) != 0; }
static inline int gstd_isalnum(int c)  { return (_gstd_ctype_lookup(c) & (_GSTD_CTYPE_L | _GSTD_CTYPE_U | _GSTD_CTYPE_N | _GSTD_CTYPE_X)) != 0; }
static inline int gstd_isxdigit(int c) { return (_gstd_ctype_lookup(c) & (_GSTD_CTYPE_N | _GSTD_CTYPE_X)) != 0; }
static inline int gstd_isgraph(int c)  { return (_gstd_ctype_lookup(c) & (_GSTD_CTYPE_P | _GSTD_CTYPE_L | _GSTD_CTYPE_U | _GSTD_CTYPE_N | _GSTD_CTYPE_X)) != 0; }
static inline int gstd_isprint(int c)  { return (_gstd_ctype_lookup(c) & (_GSTD_CTYPE_P | _GSTD_CTYPE_B | _GSTD_CTYPE_L | _GSTD_CTYPE_U | _GSTD_CTYPE_N | _GSTD_CTYPE_X)) != 0; }

static inline int gstd_toupper(int c) {
    return gstd_islower(c) ? (c - 32) : c;
}

#ifdef NOSTDLIB_BUILD
    int isspace(int c);
    int ispunct(int c);
    int islower(int c);
    int isupper(int c);
    int isdigit(int c);
    int iscntrl(int c);
    int isalpha(int c);
    int isalnum(int c);
    int isxdigit(int c);
    int isgraph(int c);
    int isprint(int c);
    int tolower(int c);
    int toupper(int c);

    #ifdef GSTDLIB_MAIN
    int isspace(int c)  { return gstd_isspace(c); }
    int ispunct(int c)  { return gstd_ispunct(c); }
    int islower(int c)  { return gstd_islower(c); }
    int isupper(int c)  { return gstd_isupper(c); }
    int isdigit(int c)  { return gstd_isdigit(c); }
    int iscntrl(int c)  { return gstd_iscntrl(c); }
    int isalpha(int c)  { return gstd_isalpha(c); }
    int isalnum(int c)  { return gstd_isalnum(c); }
    int isxdigit(int c) { return gstd_isxdigit(c); }
    int isgraph(int c)  { return gstd_isgraph(c); }
    int isprint(int c)  { return gstd_isprint(c); }
    int tolower(int c)  { return gstd_tolower(c); }
    int toupper(int c)  { return gstd_toupper(c); }
    #endif
#endif

#ifdef __cplusplus
}
#endif
