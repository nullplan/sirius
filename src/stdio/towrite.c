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
hidden void (*const __towrite_needs_stdio_exit)(void) = __stdio_exit_needed;
