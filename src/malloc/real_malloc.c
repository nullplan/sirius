#define _GNU_SOURCE
#include "malloc.h"
#include <sys/mman.h>
#include <stdint.h>
#include "libc.h"
#include <assert.h>
#include "cpu.h"
#include <errno.h>
#include "lock.h"
#include <string.h>

#define OVERHEAD    (2 * sizeof (size_t))
#define C_INUSE     1ul

struct chunk {
    size_t psize, csize;
    struct chunk *prev, *next;
};

static struct chunk *mem_to_chunk(void * x)
{
    return (struct chunk *)((char *)x - OVERHEAD);
}

static void *chunk_to_mem(struct chunk *c)
{
    return (char *)c + OVERHEAD;
}

static struct chunk *next_chunk(struct chunk *c)
{
    return (struct chunk *)((char *)c + (c->csize & ~C_INUSE));
}

static struct chunk *prev_chunk(struct chunk *c)
{
    return (struct chunk *)((char *)c - (c->psize & ~C_INUSE));
}

static struct chunk *bin[64];
static uint64_t binfilled;
static struct lock lock;
static char *end_of_heap;

#define LINE(x) (x), (x) * 5 / 4, (x) * 6 / 4, (x) * 7 / 4
static const size_t bin_low_limit[32] = {
    LINE(33), LINE(64), LINE(128), LINE(256),
    LINE(512), LINE(1024), LINE(2048), LINE(4096),
};

#define MMAP_THRESHOLD ((4096*7/4) * MALLOC_ALIGN)

/* given chunk size x, return appropriate index for the bin */
static size_t bin_idx(size_t x)
{
    x /= MALLOC_ALIGN;
    if (x <= 33) return x - 1;
    for (size_t i = 1; i < sizeof bin_low_limit / sizeof *bin_low_limit; i++)
        if (bin_low_limit[i] >= x)
            return i + 31;
    return 63;
}

/* given allocation size x below MMAP_THRESHOLD, return the smallest index that has all chunks at least at that size */
static size_t bin_idx_up(size_t x)
{
    x /= MALLOC_ALIGN;
    if (x <= 32) return x - 1;
    for (size_t i = 0; i < sizeof bin_low_limit / sizeof *bin_low_limit; i++)
        if (bin_low_limit[i] >= x)
            return i + 32;
    assert(0);
}

static void bin_chunk(struct chunk *c)
{
    assert(c->csize & C_INUSE);
    size_t idx = bin_idx(c->csize);
    struct chunk *n = next_chunk(c);
    c->next = bin[idx];
    c->prev = 0;
    if (c->next)
        c->next->prev = c;
    c->csize &= ~C_INUSE;
    n->psize = c->csize;
    binfilled |= 1ull << idx;
}

static void unbin_chunk(struct chunk *c)
{
    assert(!(c->csize & C_INUSE));
    struct chunk *n = next_chunk(c);
    if (c->next)
        c->next->prev = c->prev;
    if (c->prev)
        c->prev->next = c->next;
    else
    {
        size_t idx = bin_idx(c->csize);
        bin[idx] = c->next;
        if (!bin[idx])
            binfilled &= ~(1ull << idx);
    }

    c->csize |= C_INUSE;
    n->psize |= C_INUSE;
}

static struct chunk *expand_heap(size_t x)
{
    char *map = MAP_FAILED;
    size_t x_pa;
    if (end_of_heap)
    {
        x_pa = (x + PAGE_SIZE - 1) & -PAGE_SIZE;
        map = __mmap(end_of_heap, x_pa, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    }
    if (map == MAP_FAILED)
    {
        x_pa = (x + OVERHEAD + PAGE_SIZE - 1) & -PAGE_SIZE;
        map = __mmap(0, x_pa, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    }
    if (map == MAP_FAILED)
        return 0;
    struct chunk *c;
    if (map == end_of_heap)
    {
        c = mem_to_chunk(end_of_heap);
        while (!(c->psize & C_INUSE))
        {
            c = prev_chunk(c);
            unbin_chunk(c);
        }
    }
    else
    {
        c = (struct chunk *)(map + OVERHEAD);
        c->psize = C_INUSE;
    }
    end_of_heap = (char *)map + x_pa;
    struct chunk *e = mem_to_chunk(end_of_heap);
    e->csize = C_INUSE;
    e->psize = c->csize = ((uintptr_t)e - (uintptr_t)c) | C_INUSE;
    return c;
}

static struct chunk *split_chunk(struct chunk *c, size_t new)
{
    struct chunk *s = (struct chunk *)((char *)c + new);
    struct chunk *n = next_chunk(c);
    s->csize = n->psize = ((c->csize & ~C_INUSE) - new) | C_INUSE;
    c->csize = s->psize = new | C_INUSE;
    return s;
}

hidden void *__libc_malloc_impl(size_t sz)
{
    if (!sz) {
        errno = EINVAL;
        return 0;
    }
    sz = (sz + OVERHEAD + MALLOC_ALIGN - 1) & -MALLOC_ALIGN;
    if (sz >= MMAP_THRESHOLD)
    {
        size_t x_pa = (sz + OVERHEAD + PAGE_SIZE - 1) & -PAGE_SIZE;
        char *map = __mmap(0, x_pa, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
        if (map == MAP_FAILED)
            return 0;
        struct chunk *c = (struct chunk *)(map + OVERHEAD);
        c->psize = OVERHEAD;
        c->csize = x_pa - OVERHEAD;
        return chunk_to_mem(c);
    }
    size_t idx = bin_idx_up(sz);
    void *rv = 0;
    __lock(&lock);
    struct chunk *c = 0;
    uint64_t mask = binfilled & (-1ull << idx);
    if (mask)
    {
        size_t idx = a_ctz64(mask);
        c = bin[idx];
        unbin_chunk(c);
    }
    else
    {
        c = expand_heap(sz);
    }
    if (c && (c->csize & ~C_INUSE) > sz)
    {
        struct chunk *s = split_chunk(c, sz);
        bin_chunk(s);
    }
    __unlock(&lock);
    if (c)
        rv = chunk_to_mem(c);
    return rv;
}

hidden void *__libc_calloc_impl(size_t sz)
{
    void *p = __libc_malloc_impl(sz);
    if (!p) return p;
    struct chunk *c = mem_to_chunk(p);
    if (c->csize & C_INUSE)
        memset(p, 0, sz);
    return p;
}

static void sanity_check(void *p)
{
    struct chunk *c = mem_to_chunk(p);
    if (!(c->csize & C_INUSE))
    {
        if ((c->psize + c->csize) & (PAGE_SIZE - 1))
            a_crash();
    }
    else
    {
        struct chunk *n = next_chunk(c);
        if (c->csize != n->psize)
            a_crash();
    }
}

hidden void __libc_free(void *p)
{
    if (!p) return;
    sanity_check(p);
    struct chunk *c = mem_to_chunk(p);
    if (!(c->csize & C_INUSE))
    {
        __munmap((char *)c - c->psize, c->psize + c->csize);
        return;
    }
    struct chunk *n = next_chunk(c);
    __lock(&lock);
    while (!(c->psize & C_INUSE))
    {
        struct chunk *p = prev_chunk(c);
        unbin_chunk(p);
        p->csize += c->csize & ~C_INUSE;
        c = p;
    }
    while (!(n->csize & C_INUSE))
    {
        unbin_chunk(n);
        c->csize += n->csize & ~C_INUSE;
        n = next_chunk(n);
    }
    n->psize = c->csize;
    bin_chunk(c);
    __unlock(&lock);
}

hidden void *__libc_realloc(void *p, size_t n)
{
    if (!p) return __libc_malloc_impl(n);
    if (!n) {
        errno = EINVAL;
        return 0;
    }
    /* cases: p is mmapped and n >= MMAP_THRESHOLD: call mremap.
     * p is managed and n < MMAP_THRESHOLD: Try to allocate succeeding chunks to fulfill n, then split.
     * All others: malloc, memcpy, and free
     */
    sanity_check(p);
    struct chunk *c = mem_to_chunk(c);
    size_t n_adj = (n + OVERHEAD + MALLOC_ALIGN - 1) & -MALLOC_ALIGN;
    if (n_adj >= MMAP_THRESHOLD && !(c->csize & C_INUSE))
    {
        size_t n_pa = (n_adj + OVERHEAD + PAGE_SIZE - 1) & -PAGE_SIZE;
        if (n_pa == c->csize + c->psize) return p;
        char *new_map = __mremap((char *)c - c->psize, c->psize + c->csize, n_pa, MREMAP_MAYMOVE, 0);
        if (new_map == MAP_FAILED) return 0;
        c = (struct chunk *)(new_map + OVERHEAD);
        c->psize = OVERHEAD;
        c->csize = n_pa - OVERHEAD;
        return chunk_to_mem(c);
    }
    if ((c->csize & C_INUSE) && n_adj < MMAP_THRESHOLD)
    {
        struct chunk *n = next_chunk(c);
        __lock(&lock);
        while (c->csize < (n_adj | C_INUSE) && !(n->csize & C_INUSE))
        {
            unbin_chunk(n);
            c->csize += (n->csize & ~C_INUSE);
            n = next_chunk(n);
        }
        if (c->csize >= (n_adj | C_INUSE))
        {
            if (c->csize > (n_adj | C_INUSE))
                bin_chunk(split_chunk(c, n_adj));
            __unlock(&lock);
            return chunk_to_mem(c);
        }
        __unlock(&lock);
    }
    size_t old_size = c->csize - C_INUSE - OVERHEAD;
    void *new_p = __libc_malloc_impl(n);
    if (!new_p) return 0;
    memcpy(new_p, p, old_size < n? old_size : n);
    __libc_free(p);
    return new_p;
}
