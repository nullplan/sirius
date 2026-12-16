#include <string.h>
#include <stdint.h>

hidden size_t __strridx(const char *s, int c)
{
    size_t rv = -1ul;
    size_t i = 0;
#ifdef __GNUC__
    size_t n = (-(uintptr_t)s) & (sizeof (size_t) - 1);
    for (; i < n; i++) {
        if (s[i] == (char)c)
            rv = i;
        else if (s[i] == 0)
            goto end;
    }
    typedef size_t __attribute__((may_alias)) word_t;
    const word_t *ws = (const void *)(s + i);
    const size_t ones = -1ul / 255;
    const size_t highs = ones << 7;
    const size_t mask = (c & 0xff) * ones;
    for (;; ws++) {
        size_t w = *ws;
        if (~w & (w - ones) & highs) break;
        w ^= mask;
        if (~w & (w - ones) & highs) {
            i = (const char *)ws - s;
            for (size_t j = 0; j < sizeof (size_t); j++)
                if (s[i+j] == (char)c)
                    rv = i + j;
        }
    }
    i = (const char *)ws - s;
#endif
    for (; s[i]; i++)
        if (s[i] == (char)c)
            rv = i;
end:
    if (rv > i)
        rv = i;
    return rv;
}
