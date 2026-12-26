#include <stdio.h>

int fgetc(FILE *f)
{
    int rv;
    FLOCK(f);
    rv = getc_unlocked(f);
    FUNLOCK(f);
    return rv;
}
weak_alias(getc, fgetc);
