#ifndef __SYS_MMAN_H
#define __SYS_MMAN_H

#include <sirius/types/mode_t.h>
#include <sirius/types/off_t.h>
#include <sirius/types/size_t.h>
#include <fcntl.h>

#define MAP_FAILED ((void *)-1)

#define PROT_READ       0x1
#define PROT_WRITE      0x2
#define PROT_EXEC       0x4
#define PROT_SEM        0x8
#define PROT_NONE       0x0
#define PROT_GROWSDOWN  0x01000000
#define PROT_GROWSUP    0x02000000

#define MAP_TYPE        0x0f
#define MAP_SHARED      1
#define MAP_PRIVATE     2
#define MAP_SHARED_VALIDATE 3
#define MAP_DROPABLE    8
#define MAP_FIXED       0x10
#define MAP_ANONYMOUS   0x20
#define MAP_ANON MAP_ANONYMOUS

#define MAP_POPULATE            0x008000
#define MAP_NONBLOCK            0x010000
#define MAP_STACK               0x020000
#define MAP_HUGETLB             0x040000
#define MAP_SYNC                0x080000
#define MAP_FIXED_NOREPLACE     0x100000
#define MAP_UNINITIALIZED 0x4000000

#define MLOCK_ONFAULT   0x01

#define MS_ASYNC        1
#define MS_INVALIDATE   2
#define MS_SYNC         4

#define POSIX_MADV_NORMAL     0
#define POSIX_MADV_RANDOM     1
#define POSIX_MADV_SEQUENTIAL 2
#define POSIX_MADV_WILLNEED   3
#define POSIX_MADV_DONTNEED   4
#define MADV_FREE       8
#define MADV_REMOVE     9
#define MADV_DONTFORK   10
#define MADV_DOFORK     11
#define MADV_HWPOISON   100
#define MADV_SOFT_OFFLINE 101
#define MADV_MERGEABLE   12
#define MADV_UNMERGEABLE 13
#define MADV_HUGEPAGE   14
#define MADV_NOHUGEPAGE 15
#define MADV_DONTDUMP   16
#define MADV_DODUMP     17
#define MADV_WIPEONFORK 18
#define MADV_KEEPONFORK 19
#define MADV_COLD       20
#define MADV_PAGEOUT    21
#define MADV_POPULATE_READ      22
#define MADV_POPULATE_WRITE     23
#define MADV_DONTNEED_LOCKED    24
#define MADV_COLLAPSE   25
#define MADV_GUARD_INSTALL 102
#define MADV_GUARD_REMOVE 103

#ifdef _GNU_SOURCE
#define MREMAP_MAYMOVE		1
#define MREMAP_FIXED		2
#define MREMAP_DONTUNMAP	4
#endif

#ifdef __cplusplus
extern "C" {
#endif

int    mlock(const void *, size_t);
int    mlockall(int);
void  *mmap(void *, size_t, int, int, int, off_t);
int    mprotect(void *, size_t, int);
int    msync(void *, size_t, int);
int    munlock(const void *, size_t);
int    munlockall(void);
int    munmap(void *, size_t);
int    posix_madvise(void *, size_t, int);
int    shm_open(const char *, int, mode_t);
int    shm_unlink(const char *);

#ifdef _GNU_SOURCE
void *mremap(void *, size_t, size_t, int, ...);
#endif

#ifdef __cplusplus
}
#endif
#endif
