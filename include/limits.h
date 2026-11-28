#ifndef __STDC_VERSIONS_LIMITS_H__
#define __STDC_VERSIONS_LIMITS_H__ 202311L

#include <bits/wordsize.h>

#define BOOL_WIDTH      1
#define CHAR_BIT        8
#define USHRT_WIDTH     16
#define UINT_WIDTH      32
#define ULONG_WIDTH     __WORDSIZE
#define ULLONG_WIDTH    64

#define CHAR_WIDTH      CHAR_BIT
#define SCHAR_WIDTH     CHAR_BIT
#define UCHAR_WIDTH     CHAR_BIT
#define SHRT_WIDTH      USHRT_WIDTH
#define INT_WIDTH       UINT_WIDTH
#define LONG_WIDTH      ULONG_WIDTH
#define LLONG_WIDTH     ULLONG_WIDTH

#define SCHAR_MAX   0x7f
#define SHRT_MAX    0x7fff
#define INT_MAX     0x7fffffff
#define LONG_MAX    ((1UL << (LONG_WIDTH - 1)) - 1)
#define LLONG_MAX   0x7fffffffffffffffLL

#define SCHAR_MIN   (-SCHAR_MAX-1)
#define SHRT_MIN    (-SHRT_MAX-1)
#define INT_MIN     (-INT_MAX-1)
#define LONG_MIN    (-LONG_MAX-1)
#define LLONG_MIN   (-LLONG_MAX-1)

#define UCHAR_MAX   (2*SCHAR_MAX+1)
#define USHRT_MAX   (2*SHRT_MAX+1)
#define UINT_MAX    (2U*INT_MAX+1)
#define ULONG_MAX   (2UL*LONG_MAX+1)
#define ULLONG_MAX  (2ULL*LLONG_MAX+1)

#define MB_LEN_MAX  4
#define BITINT_MAXWIDTH 64

#endif
