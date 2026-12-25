#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include "libc.h"
#include "syscall.h"

hidden FILE *__fdopen(int fd, int m)
{
    FILE *rv = malloc(sizeof (FILE) + BUFSIZ + UNGET);
    if (!rv) return 0;
    memset(rv, 0, sizeof (FILE));
    rv->fd = fd;
    if ((m & O_ACCMODE) == O_RDONLY) rv->flags = F_NOWR;
    if ((m & O_ACCMODE) == O_WRONLY) rv->flags = F_NORD;
    rv->buf = (unsigned char *)rv + sizeof (FILE) + UNGET;
    rv->buf_size = BUFSIZ;
    struct winsize wsz;
    rv->lbf = syscall(SYS_ioctl, fd, TIOCGWINSZ, &wsz) == 0? '\n' : -1;
    rv->read = __stdio_read;
    rv->write = __stdio_write;
    rv->seek = __stdio_seek;
    rv->close = __stdio_close;
    rv->lock = __threaded - 1;
    FILE *head = __ofl_lock();
    rv->next = head;
    if (head) head->prev = rv;
    __ofl_unlock(rv);
    return rv;
}
