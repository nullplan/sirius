#define _GNU_SOURCE
#include <sys/mman.h>
#include "syscall.h"

hidden void *__mremap(void *oldaddr, size_t oldlen, size_t newlen, int flags, void *newaddr)
{
    return (void *)syscall(SYS_mremap, oldaddr, oldlen, newlen, flags + 0u, newaddr);
}
