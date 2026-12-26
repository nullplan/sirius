#include <stdio.h>
#include <string.h>

int fputs(const char *restrict s, FILE *restrict f)
{
    size_t len = strlen(s);
    int rv = 0;
    FLOCK(f);
    if (__fwritex(f, (const void *)s, len) != len)
        rv = EOF;
    FUNLOCK(f);
    return rv;
}
