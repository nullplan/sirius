#include <string.h>
#include <stdint.h>

void *(memchr)(const void *vp, int c, size_t n)
{
    const unsigned char *p = vp;
#ifdef __GNUC__
    if (n >= 2 * sizeof (size_t)) {
        size_t align = (-(uintptr_t)p) & (sizeof (size_t) - 1);
        n -= align;
        for (size_t i = 0; i < align; i++)
            if (p[i] == (unsigned char)c)
                return (void *)(p + i);
        typedef size_t __attribute__((may_alias)) word_t;
        const word_t *wp = (const void *)(p + align);
        const size_t ones = -1ul/255;
        const size_t highs = ones << 7;
        const size_t mask = (c & 0xff) * ones;
        while (n >= sizeof (size_t)) {
            size_t w = *wp ^ mask;
            if (~w & (w - ones) & highs) break;
            n -= sizeof (size_t);
            wp++;
        }
        p = (const void *)wp;
    }
#endif
    while (n--)
        if (*p++ == (unsigned char)c)
            return (void *)(p - 1);
    return 0;
}
