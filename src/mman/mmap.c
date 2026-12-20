#include <sys/mman.h>
#include "syscall.h"
#include <errno.h>

hidden void  *__mmap(void *base, size_t sz, int prot, int flags, int fd, off_t off)
{
    if (!sz)
        return (void *)__set_errno(EINVAL);
#ifdef SYS_mmap2
#ifndef MMAP2_UNIT
#define MMAP2_UNIT 4096
#endif
    if ((off_t)(long)(off / MMAP2_UNIT) * MMAP2_UNIT != off)
        return (void *)__set_errno(EINVAL);
    return (void *)syscall(SYS_mmap2, base, sz, prot, flags, fd, off / MMAP2_UNIT);
#else
    return (void *)syscall(SYS_mmap, base, sz, prot, flags, fd, off);
#endif
}
weak_alias(mmap, __mmap);
