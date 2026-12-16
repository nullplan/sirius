#include <string.h>
#include <stdint.h>

hidden size_t __stridx(const char *s, int c)
{
    size_t i = 0;
#ifdef __GNUC__
    size_t n = (-(uintptr_t)s) & (sizeof (size_t) - 1);
    for (; i < n; i++)
        if (!s[i] || s[i] == (char)c)
            return i;
    typedef size_t __attribute__((may_alias)) word_t;
    const word_t *ws = (const void *)(s + i);
    const size_t ones = -1ul / 255;
    const size_t highs = ones << 7;
    const size_t mask = (c & 0xff) * ones;
    for (;; ws++) {
        size_t w = *ws;
        if (~w & (w - ones) & highs) break;
        w ^= mask;
        if (~w & (w - ones) & highs) break;
    }
    i = (const char *)ws - s;
#endif
    for (; s[i] && s[i] != (char)c; i++);
    return i;
}
