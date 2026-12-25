#include <stdio.h>

hidden int __underflow(FILE *f)
{
    __toread(f);
    if (f->pos != f->end) return *f->pos++;
    unsigned char b;
    if (f->read(f, &b, 1) != 1) return EOF;
    return b;
}
