#ifndef __SIRIUS_TYPES_PTHREAD_RWLOCK_T_H
#define __SIRIUS_TYPES_PTHREAD_RWLOCK_T_H
typedef struct {
    int __cnt;
    int __flg;
} pthread_rwlock_t;
#endif
