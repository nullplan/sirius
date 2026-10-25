#ifndef PTHREAD_H
#define PTHREAD_H

#include "features.h"
#include <stdint.h>
#include "arch_pthread.h"

struct __pthread
{
    struct __pthread *self;
    int errno_val;
};

hidden int __set_thread_area(uintptr_t);
static inline struct __pthread *__pthread_self(void) {
    return (void *)__get_tp();
}

#endif
