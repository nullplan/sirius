#ifndef __SIRIUS_TYPES_PTHREAD_BARRIER_T_H
#define __SIRIUS_TYPES_PTHREAD_BARRIER_T_H
typedef struct {
    int __cnt_in;
    int __cnt_out;
    int __cnt_full;
    int __flg;
} pthread_barrier_t;
#endif
