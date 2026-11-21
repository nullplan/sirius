#include <string.h>
#include <stdint.h>

void __aeabi_memcpy(void *, const void *, size_t);
void __aeabi_memcpy4(void *, const void *, size_t);
void *memcpy(void *restrict dst, const void *restrict src, size_t n)
{
    if (!(((uintptr_t)dst | (uintptr_t)src) & 3))
        __aeabi_memcpy4(dst, src, n);
    else
        __aeabi_memcpy(dst, src, n);
    return dst;
}
