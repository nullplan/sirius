#ifndef PTHREAD_H
#define PTHREAD_H

#include "features.h"
#include <stddef.h>
#include <stdint.h>
#include "arch_pthread.h"
#include <locale.h>

struct __pthread
{
    struct __pthread *self; /* x86 ABI: first element is pointer to self */
#ifdef TLS_VARIANT_2
    size_t sysinfo;         /* internal x86 ABI: second element is sysinfo pointer */
    size_t __pad[3];
    size_t canary;          /* x86 ABI: sixth element is the stack canary */
#endif
    int errno_val;
    int tid;
    locale_t loc;

#ifndef TLS_VARIANT_2
    size_t canary;          /* PowerPC ABI: penultimate element is the stack canary */
    size_t sysinfo;         /* internal PowerPC ABI: last element is sysinfo pointer */
#endif
};

hidden int __set_thread_area(uintptr_t);
#ifndef TLS_VARIANT_2
#ifndef TP_OFFSET
#define TP_OFFSET 0
#endif
static inline uintptr_t __adjust_thread_ptr(struct __pthread *p)
{
    return (uintptr_t)p + sizeof (struct __pthread) + TP_OFFSET;
}
static inline struct __pthread *__pthread_self(void)
{
    return (void *)(__get_tp() - TP_OFFSET - sizeof (struct __pthread));
}
#else
static inline uintptr_t __adjust_thread_ptr(struct __pthread *p)
{
    return (uintptr_t)p;
}
static inline struct __pthread *__pthread_self(void) {
    return (void *)__get_tp();
}
#endif

#define CURRENT_UTF8 __pthread_self()->loc->is_utf8
#endif
