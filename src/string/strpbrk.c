#include <string.h>

char *(strpbrk)(const char *s, const char *r)
{
    s += strcspn(s, r);
    if (!*s) return 0;
    return (void *)s;
}
