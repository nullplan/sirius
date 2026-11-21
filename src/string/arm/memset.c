#include <string.h>
#include <stdint.h>

void __aeabi_memset(void *, size_t, int);
void __aeabi_memset4(void *, size_t, int);
void *memset(void *dst, int c, size_t n)
{
    if (!((uintptr_t)dst & 3))
        __aeabi_memset4(dst, n, c);
    else
        __aeabi_memset(dst, n, c);
    return dst;
}
