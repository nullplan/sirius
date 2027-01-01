#include <stdio.h>
#include <sys/uio.h>
#include "syscall.h"

hidden size_t __stdio_write(FILE *f, const void *b, size_t len)
{
    struct iovec iov[2] = {
        {.iov_base = f->buf, .iov_len = f->pos - f->buf},
        {.iov_base = (void *)b, .iov_len = len},
    };
    f->pos = f->buf;
    f->end = f->buf + f->buf_size;

    struct iovec *pio = iov;
    int iovlen = 2;
    size_t rv = 0;
    if (!len) iovlen = 1;
    for (;;)
    {
        ssize_t wrlen;
        if (iovlen == 2)
            wrlen = syscall(SYS_writev, f->fd, pio, iovlen);
        else
            wrlen = syscall(SYS_write, f->fd, pio->iov_base, pio->iov_len);
        if (wrlen <= 0)
        {
            f->flags |= F_ERROR;
            return rv;
        }
        /* fast-track success */
        if ((iovlen == 1 && wrlen == pio->iov_len)
                || (iovlen == 2 && wrlen == iov[0].iov_len + iov[1].iov_len))
            return len;
        /* so, it's partial success, then */
        if (iovlen == 2 && wrlen >= iov[0].iov_len)
        {
            wrlen -= iov[0].iov_len;
            iovlen--;
            pio++;
        }
        if (pio == iov + 1) rv += wrlen;
        pio->iov_base = (char *)pio->iov_base + wrlen;
        pio->iov_len -= wrlen;
    }
}
