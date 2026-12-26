#include <stdio.h>

hidden size_t __fwritex(FILE *f, const unsigned char *b, size_t len)
{
    size_t rv = 0;
    __towrite(f);
    for (; rv < len; rv++)
    {
        if (putc_unlocked(b[rv], f) == EOF)
            break;
    }
    return rv;
}
