#include <string.h>

char *strncat(char *restrict rv, const char *restrict src, size_t n)
{
    char *dst = rv + strlen(rv);
    while (n-- && *src)
        *dst++ = *src++;
    *dst = 0;
    return rv;
}
