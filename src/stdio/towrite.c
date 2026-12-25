#include <stdio.h>
#include "cpu.h"

hidden void __towrite(FILE *f)
{
    if (IS_WRITE(f)) return;
    if (f->flags & F_NOWR) a_crash();
    f->dir = -1;
    f->pos = f->buf;
    f->end = f->buf + f->buf_size;
}
