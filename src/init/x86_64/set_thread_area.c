#include "pthread.h"
#include "syscall.h"

hidden int __set_thread_area(uintptr_t x)
{
    return early_syscall(SYS_arch_prctl, 0x1002, x);
}
