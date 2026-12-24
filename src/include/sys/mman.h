#ifndef SYS_MMAN_H
#define SYS_MMAN_H

#include "../../../include/sys/mman.h"
#include <features.h>

hidden void  *__mmap(void *, size_t, int, int, int, off_t);
hidden int    __munmap(void *, size_t);
hidden void  *__mremap(void *, size_t, size_t, int, void *);

#endif
