#include <string.h>

char *strncpy(char *restrict dst, const char *restrict src, size_t n)
{
    char *rv = dst;
    for (;;)
    {
        if (!n) break;
        n--;
        if (!(*dst++ = *src++))
            break;
    }
    memset(dst, 0, n);
    return rv;
}
