#include "libm.h"

float frexpf(float x, int *exp)
{
    uint32_t ix = __float_bits(x);
    int e = (ix >> 23) & 0xff;
    if (e == 0xff) {
        *exp = 0;
        return x;
    }
    if (e == 0) {
        if (!(ix << 1)) {
            *exp = 0;
            return x;
        }
        ix = __float_bits(x * 0x1p32f);
        e = ((ix >> 23) & 0xff) - 32;
    }
    ix &= 0x807fffff;
    ix |= 0x3f000000;
    *exp = e - 0x7e;
    return __float_from_bits(ix);
}
