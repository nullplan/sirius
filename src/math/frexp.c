#include "libm.h"

double frexp(double x, int *exp)
{
    uint64_t ix = __double_bits(x);
    int e = (ix >> 52) & 0x7ff;
    if (e == 0x7ff) {
        *exp = 0;
        return x;
    }
    if (e == 0) {
        if (!(ix << 1)) {
            *exp = 0;
            return x;
        }
        ix = __double_bits(x * 0x1p64);
        e = ((ix >> 52) & 0x7ff) - 64;
    }
    ix &= 0x800fffffffffffff;
    ix |= 0x3fe0000000000000;
    *exp = e - 0x3fe;
    return __double_from_bits(ix);
}
