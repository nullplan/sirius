#include "pthread.h"
#include "syscall.h"

hidden int __set_thread_area(uintptr_t x)
{
    return early_syscall(0xf0005, x);
}
