#include "pthread.h"
#include "syscall.h"

hidden int __set_thread_area(uintptr_t x)
{
    unsigned long desc[4];
    desc[0] = -1ul;
    desc[1] = x;
    desc[2] = 0xfffff;
    desc[3] = 0x51;
    int rv = early_syscall(SYS_set_thread_area, desc);
    if (!rv)
        __asm__("movl %0, %%gs" :: "r"(8 * desc[0] + 3));
    return rv;
}
