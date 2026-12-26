#include <stdio.h>
#include <string.h>

#define MIN(a, b) ((a) < (b)? (a) : (b))

size_t fread(void *restrict vb, size_t sz, size_t n, FILE *restrict f)
{
    size_t rv = 0;
    size_t full = sz * n;
    char *dst = vb;
    FLOCK(f);
    __toread(f);
    int oldstat = f->flags & (F_ERROR | F_EOF);
    f->flags &= ~(F_ERROR | F_EOF);
    while (full && !(f->flags & (F_ERROR | F_EOF)))
    {
        size_t nbuf = f->end - f->pos;
        if (nbuf)
        {
            size_t xfer = MIN(nbuf, full);
            memcpy(dst, f->pos, xfer);
            dst += xfer;
            rv += xfer;
            f->pos += xfer;
            full -= xfer;
        }
        if (full)
        {
            size_t xfer = f->read(f, dst, full);
            dst += xfer;
            rv += xfer;
            full -= xfer;
        }
    }
    f->flags |= oldstat;
    FUNLOCK(f);
    return sz? rv / sz : 0;
}
