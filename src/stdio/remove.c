#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include "syscall.h"

int remove(const char *fn)
{
#ifdef SYS_unlink
    int rv = syscall(SYS_unlink, fn);
    if (rv == -1 && errno == EISDIR)
        rv = syscall(SYS_rmdir, fn);
#else
    int rv = syscall(SYS_unlinkat, AT_FDCWD, fn, 0);
    if (rv == -1 && errno == EISDIR)
        rv = syscall(SYS_unlinkat, AT_FDCWD, fn, AT_REMOVEDIR);
#endif
    return rv;
}
