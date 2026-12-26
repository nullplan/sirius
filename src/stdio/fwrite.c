#include <stdio.h>

size_t fwrite(const void *restrict src, size_t sz, size_t n, FILE *restrict f)
{
    size_t rv;
    FLOCK(f);
    rv = __fwritex(f, src, sz * n);
    FUNLOCK(f);
    return sz? rv / sz : 0;
}
