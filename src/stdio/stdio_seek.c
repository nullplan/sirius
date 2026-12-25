#include <stdio.h>
#include <unistd.h>

hidden off_t __stdio_seek(FILE *f, off_t off, int w)
{
    return __lseek(f->fd, off, w);
}
