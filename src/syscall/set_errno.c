#include "syscall.h"
#include "pthread.h"

hidden long __set_errno(long val)
{
    __pthread_self()->errno_val = val;
    return -1;
}
