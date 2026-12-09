#ifndef __SIRIUS_TYPES_STRUCT_TIMEVAL_H
#define __SIRIUS_TYPES_STRUCT_TIMEVAL_H
#include <sirius/types/time_t.h>
#include <sirius/types/suseconds_t.h>
struct timeval {
    time_t tv_sec;
    suseconds_t tv_usec;
};
#endif
