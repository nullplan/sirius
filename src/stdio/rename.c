#include <stdio.h>
#include "syscall.h"

int rename(const char *old, const char *new)
{
#ifdef SYS_rename
    return syscall(SYS_rename, old, new);
#else
    return syscall(SYS_renameat2, -100, old, -100, new, 0);
#endif
}
