#include <string.h>

char *strrchr(const char *s, int c)
{
    s += __strridx(s, c);
    if (!*s) return 0;
    return (char *)s;
}
