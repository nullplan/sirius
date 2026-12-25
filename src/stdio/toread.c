#include <stdio.h>
#include "cpu.h"

hidden void __toread(FILE *f)
{
    if (IS_READ(f)) return;
    if (f->flags & F_NORD) a_crash();
    f->dir = 1;
    f->pos = f->end = f->buf;
}
hidden void (*const __toread_needs_stdio_exit)(void) = __stdio_exit_needed;
