#ifndef LIBM_H
#define LIBM_H

#pragma STDC FENV_ACCESS on

#include <math.h>
#include <float.h>
#include <stdbool.h>
#include <stdbit.h>
#include <stdint.h>

#if LDBL_MANT_DIG == 53
#elif LDBL_MANT_DIG == 64
union ldshape {
    long double f;
    struct {
#if __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__
        uint16_t se;
        uint16_t manthi;
        uint32_t mantlo;
#else
        uint32_t mantlo;
        uint16_t manthi;
        uint16_t se;
#endif
    } i;
};
#define mantzero(x) ((((x).i.manthi & 0x7fff) | (x).i.mantlo) == 0)
#elif LDBL_MANT_DIG == 113
union ldshape {
    long double f;
    struct {
#if __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__
        uint16_t se;
        uint16_t manthi;
        uint32_t mantmid;
        uint64_t mantlo;
#else
        uint64_t mantlo;
        uint32_t mantmid;
        uint16_t manthi;
        uint16_t se;
#endif
    } i;
};
#define mantzero(x) (((x).i.manthi | (x).i.mantmid | (x).i.mantlo) == 0)
#else
#error "Unknown long double representation."
#endif

#define __double_from_bits(x) ((union { uint64_t __i; double __f; }){x}.__f)
#define __float_from_bits(x) ((union { uint32_t __i; float __f; }){x}.__f)

#endif
