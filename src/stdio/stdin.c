#include <stdio.h>

static unsigned char buffer[BUFSIZ + UNGET];
static struct __file f = {
    .fd = 0,
    .flags = F_NOWR | F_PERM,
    .buf = buffer + UNGET,
    .buf_size = BUFSIZ,
    .lbf = -1,
    .read = __stdio_read,
    .seek = __stdio_seek,
    .close = __stdio_close,
    .lock = -1,
};

FILE *const __stdin_used = &f;
weak_alias(stdin, __stdin_used);
