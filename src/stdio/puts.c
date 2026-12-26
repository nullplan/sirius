#include <stdio.h>

int puts(const char *s)
{
    int rv = 0;
    if (fputs(s, stdout) == EOF || putchar('\n') == EOF)
        rv = EOF;
    return rv;
}
