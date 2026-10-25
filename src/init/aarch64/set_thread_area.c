#include "pthread.h"

hidden int __set_thread_area(uintptr_t x)
{
    __asm__("msr tpidr_el0, %0" :: "r"(x));
    return 0;
}
