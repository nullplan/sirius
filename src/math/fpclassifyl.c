#include "libm.h"

int __fpclassifyl(long double x)
{
#if LDBL_MANT_DIG == 53
    return __fpclassifyd(__double_bits(x) << 1 >> 1);
#else
    union ldshape ldx = {x};
    ldx.i.se &= 0x7fff;
    if (ldx.i.se == 0)
    {
        if (mantzero(ldx)) return FP_ZERO;
        return FP_SUBNORMAL;
    }
    if (ldx.i.se == 0x7fff)
    {
        if (mantzero(ldx)) return FP_INFINITE;
        return FP_NAN;
    }
    return FP_NORMAL;
#endif
}
