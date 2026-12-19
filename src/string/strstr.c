#include <string.h>
#include <stdint.h>

static char *twobyte_strstr(const unsigned char *hs, const unsigned char *ns)
{
    uint16_t n = ns[0] << 8 | ns[1];
    uint16_t h = *hs++;
    while (*hs) {
        h = (h << 8) | *hs++;
        if (h == n)
            return (char *)(hs - 2);
    }
    return 0;
}

static char *threebyte_strstr(const unsigned char *hs, const unsigned char *ns)
{
    uint32_t n = (ns[0] + 0ul) << 24 | ns[1] << 16 | ns[2] << 8;
    uint32_t h = hs[0] << 16 | hs[1] << 8;
    hs += 2;
    while (*hs) {
        h = (h | *hs++) << 8;
        if (h == n)
            return (char *)(hs - 3);
    }
    return 0;
}

static char *fourbyte_strstr(const unsigned char *hs, const unsigned char *ns)
{
    uint32_t n = (ns[0] + 0ul) << 24 | ns[1] << 16 | ns[2] << 8 | ns[3];
    uint32_t h = hs[0] << 16 | hs[1] << 8 | hs[2];
    hs += 3;
    while (*hs) {
        h = (h << 8) | *hs++;
        if (h == n)
            return (char *)(hs - 4);
    }
    return 0;
}

struct factorization {
    size_t off;
    size_t p;
};

static struct factorization maximum_suffix(const unsigned char *n, size_t nl, int rev)
{
    size_t ip = 0;
    size_t jp = 1;
    size_t k = 0;
    size_t p = 1;
    while (jp + k < nl) {
        if (n[ip + k] == n[jp + k]) {
            k++;
            if (k == p) {
                jp += p;
                k = 0;
            }
        } else if ((n[ip + k] < n[jp + k]) ^ rev) {
            ip = jp++;
            k = 0;
            p = 1;
        } else {
            jp += k + 1;
            k = 0;
            p = jp - ip;
        }
    }
    return (struct factorization){ip, p};
}

#define NBPW (8 * sizeof (size_t))
#define MIN(a, b) ((a) < (b)? (a) : (b))
#define MAX(a, b) ((a) > (b)? (a) : (b))

static char *twoway_strstr(const unsigned char *h, const unsigned char *n)
{
    size_t nl;
    size_t bitset[256 / NBPW] = {0};
    size_t shifttab[256];
    for (nl = 0; h[nl] && n[nl]; nl++)
    {
        bitset[n[nl] / NBPW] |= 1ul << (n[nl] % NBPW);
        shifttab[n[nl]] = nl + 1;
    }
    if (n[nl]) return 0;
    struct factorization crit = maximum_suffix(n, nl, 0);
    struct factorization rev = maximum_suffix(n, nl, 1);
    if (rev.off > crit.off)
        crit = rev;
    size_t mem0;
    if (!memcmp(n, n + crit.p, crit.off)) {
        mem0 = nl - crit.p;
    } else {
        crit.p = MAX(crit.off + 1, nl - crit.off);
        mem0 = 0;
    }

    size_t mem = 0;
    const unsigned char *z = h + nl;
    for (;;)
    {
        if (z - h < nl) {
            size_t grow = nl | 63;
            const unsigned char *z2 = memchr(z, 0, grow);
            if (!z2) z += grow;
            else if (z2 - h < nl) return 0;
            else z = z2;
        }
        size_t k = nl;
        if (bitset[h[nl-1] / NBPW] & (1ul << (h[nl-1] % NBPW)))
            k -= shifttab[h[nl-1]];
        if (k) {
            h += k;
            mem = 0;
            continue;
        }
        for (k = MAX(crit.off, mem); k < nl && h[k] == n[k]; k++);
        if (k < nl) {
            mem = 0;
            h += k - crit.off + 1;
            continue;
        }
        for (k = crit.off; k > mem && h[k-1] == n[k-1]; k--);
        if (k <= mem) return (void *)h;
        mem = mem0;
        h += crit.p;
    }
}

char *strstr(const char *h, const char *n)
{
    if (!*n) return (void *)h;
    h += __stridx(h, *n);
    if (!*h) return 0;
    if (!n[1]) return (void *)h;
    if (!h[1]) return 0;
    if (!n[2]) return twobyte_strstr((const void *)h, (const void *)n);
    if (!h[2]) return 0;
    if (!n[3]) return threebyte_strstr((const void *)h, (const void *)n);
    if (!h[3]) return 0;
    if (!n[4]) return fourbyte_strstr((const void *)h, (const void *)n);
    if (!h[4]) return 0;
    return twoway_strstr((const void *)h, (const void *)n);
}
