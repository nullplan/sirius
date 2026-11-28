#ifndef __SIRIUS_TYPES_STRUCT_TIMESPEC_H
#define __SIRIUS_TYPES_STRUCT_TIMESPEC_H

#include <sirius/types/time_t.h>
#include <bits/wordsize.h>
#include <bits/endian.h>

struct timespec {
    time_t tv_sec;
#if __WORDSIZE == 32 && __STDC_ENDIAN_NATIVE__ == 4321
    long __pad;
#endif
    long tv_nsec;
#if __WORDSIZE == 32 && __STDC_ENDIAN_NATIVE__ == 1234
    long __pad;
#endif
};
#endif
