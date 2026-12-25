#include <stdio.h>

int setvbuf(FILE *restrict f, char *restrict buf, int mode, size_t sz)
{
    if (mode != _IONBF && mode != _IOLBF && mode != _IOFBF) return -1;
    FLOCK(f);
    f->buf_size = mode == _IONBF? 0 : BUFSIZ;
    f->lbf = mode == _IOLBF? '\n' : -1;
    FUNLOCK(f);
    return 0;
}
