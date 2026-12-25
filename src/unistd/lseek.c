#include <unistd.h>
#include "syscall.h"

hidden off_t __lseek(int fd, off_t off, int whence)
{
#ifdef SYS__llseek
    off_t rv;
    if (syscall(SYS__llseek, fd, off >> 32, off, &rv, whence) < 0)
        rv = -1;
    return rv;
#else
    return syscall(SYS_lseek, fd, off, whence);
#endif
}
weak_alias(lseek, __lseek);
