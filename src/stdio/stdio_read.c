#include <stdio.h>
#include <sys/uio.h>
#include "syscall.h"

hidden size_t __stdio_read(FILE *f, void *b, size_t len)
{
    struct iovec iov[2] = {
        {.iov_base = b, .iov_len = len},
        {.iov_base = f->buf, .iov_len = f->buf_size},
    };
    f->pos = f->end = f->buf;
    ssize_t rdlen = syscall(SYS_readv, f->fd, iov, 2);
    if (rdlen < 0) {
        f->flags |= F_ERROR;
        return 0;
    }
    if (rdlen == 0) {
        f->flags |= F_EOF;
        return 0;
    }
    if (rdlen <= len)
        return rdlen;

    f->end += rdlen - len;
    return len;
}
