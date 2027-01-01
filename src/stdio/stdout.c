#include <stdio.h>
#include "syscall.h"
#include <sys/ioctl.h>

static size_t stdout_write(FILE *f, const void *buf, size_t sz)
{
    struct winsize wsz;
    if (!(f->flags & F_SETBUF) && syscall(SYS_ioctl, f->fd, TIOCGWINSZ, &wsz) != 0)
        f->lbf = -1;
    f->write = __stdio_write;
    return __stdio_write(f, buf, sz);
}

static unsigned char buffer[BUFSIZ + UNGET];
static struct __file f = {
    .fd = 1,
    .flags = F_NORD | F_PERM,
    .buf = buffer + UNGET,
    .buf_size = BUFSIZ,
    .lbf = '\n',
    .write = stdout_write,
    .seek = __stdio_seek,
    .close = __stdio_close,
    .lock = -1,
};

FILE *const __stdout_used = &f;
weak_alias(stdout, __stdout_used);
