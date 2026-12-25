#include <stdio.h>
#include "syscall.h"

hidden int __stdio_close(FILE *f)
{
    int rv = syscall(SYS_close, f->fd);
    f->fd = -1;
    return rv;
}
