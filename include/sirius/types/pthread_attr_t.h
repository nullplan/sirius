#ifndef __SIRIUS_TYPES_PTHREAD_ATTR_T_H
#define __SIRIUS_TYPES_PTHREAD_ATTR_T_H
#include <sirius/types/size_t.h>
typedef struct {
    unsigned __flg;
    size_t __gs;
    size_t __ss;
    void *__sp;
    int __pol;
    int __prio;
} pthread_attr_t;
#endif
