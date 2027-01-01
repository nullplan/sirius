#include <stdio.h>
#include <string.h>
#include "libc.h"

struct string {
    char *s;
    size_t n;
};

static void string_write_single(struct string *str, const char *s, size_t len)
{
    size_t xfer = MIN(str->n, len);
    memcpy(str->s, s, xfer);
    str->s += xfer;
    str->n -= xfer;
}

static size_t string_write(FILE *f, const void *b, size_t n)
{
    struct string *str = f->cookie;
    string_write_single(str, f->buf, f->pos - f->buf);
    string_write_single(str, b, n);
    *str->s = 0;
    f->pos = f->buf;
    return n;
}

int vsnprintf(char *restrict dst, size_t n, const char *restrict fmt, va_list ap)
{
    unsigned char buffer;
    char dummy;
    FILE f;
    struct string str;
    f.buf = &buffer;
    f.buf_size = 0;
    f.dir = 0;
    f.flags = 0;
    f.lock = -1;
    f.lbf = -1;
    if (!n) {
        str.s = &dummy;
        str.n = 0;
    } else {
        str.s = dst;
        str.n = n - 1;
    }
    f.cookie = &str;
    f.write = string_write;
    return vfprintf(&f, fmt, ap);

}
