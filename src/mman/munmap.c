#include <sys/mman.h>
#include "syscall.h"

int    __munmap(void *base, size_t len)
{
    return syscall(SYS_munmap, base, len);
}
weak_alias(munmap, __munmap);
