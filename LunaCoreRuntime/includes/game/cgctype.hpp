#pragma once

#include "./gctype.h"

namespace gstd {
    inline int isspace(int c)  { return gstd_isspace(c); }
    inline int ispunct(int c)  { return gstd_ispunct(c); }
    inline int islower(int c)  { return gstd_islower(c); }
    inline int isupper(int c)  { return gstd_isupper(c); }
    inline int isdigit(int c)  { return gstd_isdigit(c); }
    inline int iscntrl(int c)  { return gstd_iscntrl(c); }
    inline int isalpha(int c)  { return gstd_isalpha(c); }
    inline int isalnum(int c)  { return gstd_isalnum(c); }
    inline int isxdigit(int c) { return gstd_isxdigit(c); }
    inline int isgraph(int c)  { return gstd_isgraph(c); }
    inline int isprint(int c)  { return gstd_isprint(c); }
    inline int tolower(int c)  { return gstd_tolower(c); }
    inline int toupper(int c)  { return gstd_toupper(c); }
}
