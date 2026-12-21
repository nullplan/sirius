#include "futex.h"
#include "syscall.h"
#include "errno.h"

hidden int __futex_wait(volatile int *p, int v, int priv)
{
    int op = FUTEX_WAIT;
    if (priv) op |= FUTEX_PRIVATE_FLAG;
    int rv = syscall(SYS_futex, p, op, v);
    if (priv && rv == -1 && errno == ENOSYS)
        rv = syscall(SYS_futex, p, FUTEX_WAIT, v, 0);
    return rv;
}

hidden int __futex_wake(volatile int *p, int v, int priv)
{
    int op = FUTEX_WAKE;
    if (priv) op |= FUTEX_PRIVATE_FLAG;
    int rv = syscall(SYS_futex, p, op, v);
    if (priv && rv == -1 && errno == ENOSYS)
        rv = syscall(SYS_futex, p, FUTEX_WAKE, v, 0);
    return rv;
}
