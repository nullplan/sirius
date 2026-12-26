#include <stdio.h>

int fputc(int c, FILE *f)
{
    int rv;
    FLOCK(f);
    rv = putc_unlocked(c, f);
    FUNLOCK(f);
    return rv;
}
weak_alias(putc, fputc);
