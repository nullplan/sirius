#include "libm.h"

long double frexpl(long double x, int *exp)
{
#if LDBL_MANT_DIG == 53
    return frexp(x, exp);
#else
    union ldshape ldx = {x};
    int e = ldx.i.se & 0x7fff;
    if (e == 0x7fff) {
        *exp = 0;
        return x;
    }
    if (e == 0) {
        if (mantzero(ldx)) {
            *exp = 0;
            return x;
        }
        ldx.f = x * 0x1p128;
        e = (ldx.i.se & 0x7fff) - 128;
    }
    *exp = e - 0x3ffe;
    ldx.i.se &= 0x8000;
    ldx.i.se |= 0x3ffe;
    return ldx.f;
#endif
}
