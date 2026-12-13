#include <string.h>

void *memset_explicit(void *dst, int c, size_t n)
{
    memset(dst, c, n);
#ifdef __GNUC__
    __asm__("" :: "m"(((char *)dst)[0]));
#endif
    return dst;
}
