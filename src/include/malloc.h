#ifndef MALLOC_H
#define MALLOC_H

#include <stdlib.h>
#include <features.h>

#define MALLOC_ALIGN (4 * sizeof (size_t))
hidden void *__libc_malloc(size_t);
hidden void __libc_free(void *);
hidden void *__libc_calloc(size_t, size_t);
hidden void *__libc_realloc(void *, size_t);

hidden void *__libc_malloc_impl(size_t);
hidden void *__libc_calloc_impl(size_t);

#endif
