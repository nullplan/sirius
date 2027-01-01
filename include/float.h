#ifndef __STDC_VERSION_FLOAT_H__
#define __STDC_VERSION_FLOAT_H__ 202311L

#ifdef __cplusplus
extern "C"
#endif
int __flt_rounds(void);

#define FLT_ROUNDS (__flt_rounds())
#define FLT_RADIX 2

#define FLT_IS_IEC_60559 1
#define DBL_IS_IEC_60559 1
#define LDBL_IS_IEC_60559 1

#include <bits/eval_method.h>
#define FLT_EVAL_METHOD __FLT_EVAL_METHOD

#define FLT_HAS_SUBNORM 1
#define DBL_HAS_SUBNORM 1
#define LDBL_HAS_SUBNORM 1

#define FLT_SNAN __builtin_nansf("")
#define DBL_SNAN __builtin_nans("")
#define LDBL_SNAN __builtin_nansl("")
#define INFINITY __builtin_inff()
#define NAN __builtin_nanf("")

#define FLT_MANT_DIG    24
#define FLT_DECIMAL_DIG 9
#define FLT_DIG         6
#define FLT_MIN_EXP     (-125)
#define FLT_MIN_10_EXP  (-37)
#define FLT_MAX_EXP     128
#define FLT_MAX_10_EXP  38
#define FLT_MAX         0x1.fffffep127f
#define FLT_NORM_MAX    FLT_MAX
#define FLT_EPSILON     0x1p-23f
#define FLT_MIN         0x1p-126f
#define FLT_TRUE_MIN    0x1p-149f

#define DBL_MANT_DIG    53
#define DBL_DECIMAL_DIG 17
#define DBL_DIG         15
#define DBL_MIN_EXP     (-1021)
#define DBL_MIN_10_EXP  (-307)
#define DBL_MAX_EXP     1024
#define DBL_MAX_10_EXP  308
#define DBL_MAX         0x1.fffffffffffffp1023
#define DBL_NORM_MAX    DBL_MAX
#define DBL_EPSILON     0x1p-52
#define DBL_MIN         0x1p-1022
#define DBL_TRUE_MIN    0x1p-1074

#include <bits/float.h>
#endif
