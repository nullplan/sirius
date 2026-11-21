#include <string.h>
#include <stdint.h>

void __aeabi_memmove(void *, const void *, size_t);
void __aeabi_memmove4(void *, const void *, size_t);
void *memmove(void *dst, const void *src, size_t n)
{
    if (!(((uintptr_t)dst | (uintptr_t)src) & 3))
        __aeabi_memmove4(dst, src, n);
    else
        __aeabi_memmove(dst, src, n);
    return dst;
}
