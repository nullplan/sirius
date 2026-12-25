#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include "syscall.h"

FILE *fopen(const char *restrict fn, const char *restrict mode)
{
    int m = __open_mode(mode);
    if (m == -1) return 0;
    int fd = __openat(AT_FDCWD, fn, m, 0666);
    if (fd == -1) return 0;
    FILE *rv = __fdopen(fd, m);
    if (!rv) {
        int n = errno;
        syscall(SYS_close, fd);
        errno = n;
    }
    return rv;
}
