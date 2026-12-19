#include <string.h>

char *strcpy(char *restrict dst, const char *restrict src)
{
    char *rv = dst;
    while ((*dst++ = *src++));
    return rv;
}
