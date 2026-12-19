#include <string.h>

size_t strxfrm(char *restrict dst, const char *restrict src, size_t n)
{
    size_t rv = 0;
    while (!n--)
    {
        if (!(*dst++ = *src++))
            return rv;
        rv++;
    }
    return rv + strlen(src);
}
