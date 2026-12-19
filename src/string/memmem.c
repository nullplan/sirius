#include <string.h>
#include <stdint.h>

static void *twobyte_memmem(const unsigned char *hs, size_t hl, const unsigned char *ns)
{
    uint16_t n = ns[0] << 8 | ns[1];
    uint16_t h = *hs++;
    hl--;
    while (hl--)
    {
        h = (h << 8) | *hs++;
        if (n == h) return (void *)(hs - 2);
    }
    return 0;
}

static void *threebyte_memmem(const unsigned char *hs, size_t hl, const unsigned char *ns)
{
    uint32_t n = (ns[0] + 0ul) << 24 | ns[1] << 16 | ns[2] << 8;
    uint32_t h = hs[0] << 16 | hs[1] << 8;
    hs += 2;
    hl -= 2;
    while (hl--)
    {
        h = (h | *hs++) << 8;
        if (h == n) return (void *)(hs - 3);
    }
    return 0;
}

static void *fourbyte_memmem(const unsigned char *hs, size_t hl, const unsigned char *ns)
{
    uint32_t n = (ns[0] + 0ul) << 24 | ns[1] << 16 | ns[2] << 8 | ns[3];
    uint32_t h = hs[0] << 16 | hs[1] << 8 | hs[2];
    hs += 3;
    hl -= 3;
    while (hl--)
    {
        h = (h << 8) | *hs++;
        if (h == n) return (void *)(hs - 4);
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

static char *twoway_memmem(const unsigned char *h, size_t hl, const unsigned char *n, size_t nl)
{
    size_t bitset[256 / NBPW] = {0};
    size_t shifttab[256];
    for (size_t i = 0; i < nl; i++)
    {
        bitset[n[i] / NBPW] |= 1ul << (n[i] % NBPW);
        shifttab[n[i]] = i + 1;
    }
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
    while (hl >= nl)
    {
        size_t k = nl;
        if (bitset[h[nl-1] / NBPW] & (1ul << (h[nl-1] % NBPW)))
            k -= shifttab[h[nl-1]];
        if (k) {
            h += k;
            hl -= k;
            mem = 0;
            continue;
        }
        for (k = MAX(crit.off, mem); k < nl && h[k] == n[k]; k++);
        if (k < nl) {
            mem = 0;
            h += k - crit.off + 1;
            hl -= k - crit.off + 1;
            continue;
        }
        for (k = crit.off; k > mem && h[k-1] == n[k-1]; k--);
        if (k <= mem) return (void *)h;
        mem = mem0;
        h += crit.p;
        hl -= crit.p;
    }
    return 0;
}

void *(memmem)(const void *h, size_t hl, const void *n, size_t nl)
{
    if (!nl) return (void *)h;
    const void *p = memchr(h, *(const unsigned char *)n, hl);
    if (!p) return 0;
    hl -= (const char *)p - (const char *)h;
    h = p;
    if (hl < nl) return 0;
    if (nl == 1) return (void *)h;
    if (nl == 2) return twobyte_memmem(h, hl, n);
    if (nl == 3) return threebyte_memmem(h, hl, n);
    if (nl == 4) return fourbyte_memmem(h, hl, n);
    return twoway_memmem(h, hl, n, nl);
}
