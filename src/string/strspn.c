#include <string.h>

#define NBPW (8 * sizeof (size_t))
size_t strspn(const char *s, const char *accept)
{
    size_t bitset[32 / sizeof (size_t)] = {0};
    size_t i = 0;
    for (const unsigned char *ur = (const void *)accept; *ur; ur++)
        bitset[*ur / NBPW] |= 1ul << (*ur % NBPW);
    for (const unsigned char *us = (const void *)s; us[i]; i++)
        if (!(bitset[us[i] / NBPW] & (1ul << (us[i] % NBPW))))
            break;
    return i;
}
