#ifndef __STDC_VERSION_STDINT_H__
#define __STDC_VERSION_STDINT_H__ 202311L

#include <bits/wordsize.h>
#include <sirius/wchar_limits.h>

/* SysV type system */
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long intptr_t;
typedef long long int64_t;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uintptr_t;
typedef unsigned long long uint64_t;

typedef int8_t int_least8_t;
typedef int16_t int_least16_t;
typedef int32_t int_least32_t;
typedef int64_t int_least64_t;

typedef uint8_t uint_least8_t;
typedef uint16_t uint_least16_t;
typedef uint32_t uint_least32_t;
typedef uint64_t uint_least64_t;

typedef int8_t int_fast8_t;
typedef int16_t int_fast16_t;
typedef int32_t int_fast32_t;
typedef int64_t int_fast64_t;

typedef uint8_t uint_fast8_t;
typedef uint16_t uint_fast16_t;
typedef uint32_t uint_fast32_t;
typedef uint64_t uint_fast64_t;

typedef int64_t intmax_t;
typedef uint64_t uintmax_t;

#define INT8_WIDTH      8
#define INT16_WIDTH     16
#define INT32_WIDTH     32
#define INT64_WIDTH     64
#define UINT8_WIDTH     8
#define UINT16_WIDTH    16
#define UINT32_WIDTH    32
#define UINT64_WIDTH    64
#define INT8_LEAST_WIDTH    8
#define INT16_LEAST_WIDTH   16
#define INT32_LEAST_WIDTH   32
#define INT64_LEAST_WIDTH   64
#define UINT8_LEAST_WIDTH   8
#define UINT16_LEAST_WIDTH  16
#define UINT32_LEAST_WIDTH  32
#define UINT64_LEAST_WIDTH  64
#define INT8_FAST_WIDTH    8
#define INT16_FAST_WIDTH   16
#define INT32_FAST_WIDTH   32
#define INT64_FAST_WIDTH   64
#define UINT8_FAST_WIDTH   8
#define UINT16_FAST_WIDTH  16
#define UINT32_FAST_WIDTH  32
#define UINT64_FAST_WIDTH  64
#define INTPTR_WIDTH __WORDSIZE
#define UINTPTR_WIDTH __WORDSIZE
#define INTMAX_WIDTH 64
#define UINTMAX_WIDTH 64
#define PTRDIFF_WIDTH   __WORDSIZE
#define SIG_ATOMIC_WIDTH    32
#define SIZE_WIDTH __WORDSIZE
#define WINT_WIDTH  32

#define INT8_C(v) v
#define INT16_C(v) v
#define INT32_C(v) v
#define INT64_C(v) v##LL
#define UINT8_C(v) v
#define UINT16_C(v) v
#define UINT32_C(v) v##U
#define UINT64_C(v) v##ULL
#define INTMAX_C(v) v##LL
#define UINTMAX_C(v) v##ULL

#define INT8_MAX    0x7f
#define INT16_MAX   0x7fff
#define INT32_MAX   0x7fffffff
#define INT64_MAX   0x7fffffffffffffffLL
#define INT8_MIN    (-INT8_MAX-1)
#define INT16_MIN   (-INT16_MAX-1)
#define INT32_MIN   (-INT32_MAX-1)
#define INT64_MIN   (-INT64_MAX-1)
#define UINT8_MAX   (2*INT8_MAX+1)
#define UINT16_MAX  (2*INT16_MAX+1)
#define UINT32_MAX  (2U*INT32_MAX+1)
#define UINT64_MAX  (2ULL*INT64_MAX+1)

#define INT_LEAST8_MAX  INT8_MAX
#define INT_LEAST16_MAX  INT16_MAX
#define INT_LEAST32_MAX  INT32_MAX
#define INT_LEAST64_MAX  INT64_MAX
#define INT_LEAST8_MIN  INT8_MIN
#define INT_LEAST16_MIN  INT16_MIN
#define INT_LEAST32_MIN  INT32_MIN
#define INT_LEAST64_MIN  INT64_MIN
#define UINT_LEAST8_MAX  UINT8_MAX
#define UINT_LEAST16_MAX UINT16_MAX
#define UINT_LEAST32_MAX UINT32_MAX
#define UINT_LEAST64_MAX UINT64_MAX

#define INT_FAST8_MAX  INT8_MAX
#define INT_FAST16_MAX  INT16_MAX
#define INT_FAST32_MAX  INT32_MAX
#define INT_FAST64_MAX  INT64_MAX
#define INT_FAST8_MIN  INT8_MIN
#define INT_FAST16_MIN  INT16_MIN
#define INT_FAST32_MIN  INT32_MIN
#define INT_FAST64_MIN  INT64_MIN
#define UINT_FAST8_MAX  UINT8_MAX
#define UINT_FAST16_MAX UINT16_MAX
#define UINT_FAST32_MAX UINT32_MAX
#define UINT_FAST64_MAX UINT64_MAX

#define INTPTR_MAX  (2 * ((1L << (__WORDSIZE - 2)) - 1) + 1)
#define INTPTR_MIN (-INTPTR_MAX-1)
#define UINTPTR_MAX (2UL * INTPTR_MAX + 1)
#define INTMAX_MAX INT64_MAX
#define INTMAX_MIN INT64_MIN
#define UINTMAX_MAX UINT64_MAX
#define PTRDIFF_MAX INTPTR_MAX
#define PTRDIFF_MIN INTPTR_MIN
#define SIZE_MAX UINTPTR_MAX
#define SIG_ATOMIC_MAX INT32_MAX
#define SIG_ATOMIC_MIN INT32_MIN

#define WINT_MIN INT32_MIN
#define WINT_MAX INT32_MAX

#endif
