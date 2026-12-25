#include <stdio.h>

hidden int __overflow(FILE *f, int c)
{
    __towrite(f);
    if (f->pos != f->end && c != f->lbf) return (*f->pos++ = c);
    if (f->write(f, &(unsigned char){c}, 1) != 1) return EOF;
    return (unsigned char)c;
}
