#include <stdlib.h>
#include <sys/mman.h>
#include "syscall.h"
#include <errno.h>
#include <stdint.h>
#include "malloc.h"
#include "lock.h"
#include "libc.h"
#include <limits.h>

static struct lock lock;
static char *hwm;
static char *end;
static void *bump_malloc(size_t x)
{
    x = (x + MALLOC_ALIGN - 1) & -MALLOC_ALIGN;
    if (!x) {
        errno = EINVAL;
        return 0;
    }
    __lock(&lock);
    if ((uintptr_t)end - (uintptr_t)hwm < x)
    {
        size_t x_pa = (x + PAGE_SIZE - 1) & -PAGE_SIZE;
        char *p = __mmap(end, x_pa, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED && end)
            p = __mmap(0, x_pa, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED) {
            __unlock(&lock);
            return 0;
        }
        if (p != end)
            hwm = p;
        end = p + x_pa;
    }
    void *p = hwm;
    hwm += x;
    __unlock(&lock);
    return p;
}
weak_alias(__libc_malloc_impl, bump_malloc);

static void *bump_calloc(size_t x)
{
    return bump_malloc(x);
}
weak_alias(__libc_calloc_impl, bump_calloc);

void *__libc_malloc(size_t x)
{
    return __libc_malloc_impl(x);
}
weak_alias(malloc, __libc_malloc);

void *__libc_calloc(size_t a, size_t b)
{
    if (!a || !b)
    {
        errno = EINVAL;
        return 0;
    }
    if (a > SIZE_MAX / b)
    {
        errno = ENOMEM;
        return 0;
    }
    return __libc_calloc_impl(a * b);
}
weak_alias(calloc, __libc_calloc);
