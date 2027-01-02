#include <stdlib.h>
#include <wchar.h>
#include <errno.h>

int wctomb(char *s, wchar_t wc)
{
    if (!s) return 0;
    unsigned uc = wc;
    if (uc < 0x80 || (MB_CUR_MAX == 1 && IS_CODEUNIT(uc)))
    {
        *s = uc;
        return 1;
    }

    if (MB_CUR_MAX == 4) {
        unsigned char *us = (void *)s;
        if (uc < 0x800) {
            s[0] = 0xC0 | (uc >> 6);
            s[1] = 0x80 | (uc & 0x3f);
            return 2;
        }
        if (uc < 0x10000) {
            s[0] = 0xE0 | (uc >> 12);
            s[1] = 0x80 | ((uc >> 6) & 0x3f);
            s[2] = 0x80 | (uc & 0x3f);
            return 3;
        }
        if (uc < 0x110000) {
            s[0] = 0xF0 | (uc >> 18);
            s[1] = 0x80 | ((uc >> 12) & 0x3f);
            s[2] = 0x80 | ((uc >> 6) & 0x3f);
            s[3] = 0x80 | (uc & 0x3f);
            return 4;
        }
    }
    errno = EILSEQ;
    return -1;
}
