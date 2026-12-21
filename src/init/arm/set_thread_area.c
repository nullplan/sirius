#include "pthread.h"
#include "syscall.h"
#include "cpu.h"
#include <sys/auxv.h>

extern hidden size_t __a_gettp_ptr, __a_barrier_ptr, __a_cas_ptr;
extern hidden const char __a_gettp_v6[], __a_barrier_old[], __a_barrier_v6[], __a_barrier_v7[], __a_cas_v6[], __a_cas_v7[];

hidden unsigned long __getauxval(unsigned long);
hidden int __set_thread_area(uintptr_t x)
{
#if __ARM_ARCH < 6
    if (!(__getauxval(AT_HWCAP) & 0x8000))
    {
        int ver = *(const int *)0xffff0ffc;
        if (ver < 2) a_crash();
        if (ver < 3) __a_barrier_ptr = (size_t)__a_barrier_old;
        else __a_barrier_ptr = 0xffff0fa0;
        __a_gettp_ptr = 0xffff0fe0;
        __a_cas_ptr = 0xffff0fc0;
    }
    else
#endif
#if __ARM_ARCH < 7
    {
        __a_gettp_ptr = (size_t)__a_gettp_v6;
        const char *p = (const char *)__getauxval(AT_PLATFORM);
        if (p && p[0] == 'v' && p[1] >= '7')
        {
            __a_barrier_ptr = (size_t)__a_barrier_v7;
            __a_cas_ptr = (size_t)__a_cas_v7;
        } else {
            __a_barrier_ptr = (size_t)__a_barrier_v6;
            __a_cas_ptr = (size_t)__a_cas_v6;
        }
    }
#endif
    return early_syscall(0xf0005, x);
}
