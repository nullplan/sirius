#include <unistd.h>
#include <fcntl.h>
#include "syscall.h"

hidden int __openat(int dfd, const char *name, int flg, int mode)
{
    flg |= O_LARGEFILE;
    int rv;
#ifdef SYS_open
    if (dfd == -100 || *name == '/')
        rv = syscall(SYS_open, name, flg, mode);
    else
#endif
        rv = syscall(SYS_openat, dfd, name, flg, mode);
    if (rv >= 0 && (flg & O_CLOEXEC))
        syscall(SYS_fcntl, rv, F_SETFD, FD_CLOEXEC);
    return rv;
}
