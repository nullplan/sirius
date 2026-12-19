#include <string.h>

void *memccpy(void *restrict dst, const void *restrict src, int c, size_t n)
{
    char *cd = dst;
    const char *cs = src;
    for (;;)
    {
        if (!n--)
            return 0;
        if ((*cd++ = *cs++) == (char)c)
            return cd;
    }
}
