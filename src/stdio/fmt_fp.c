#include <stdio.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include "libc.h"

static int addo(int *x, size_t a)
{
    if (a > INT_MAX - *x) return 1;
    *x += a;
    return 0;
}

static void pad(FILE *f, int c, int width, int len, int flags)
{
    if (len >= width || (flags & (FLG_ZERO | FLG_LEFT))) return;
    len = width - len;
    while (len--)
        putc_unlocked(c, f);
}

static char *fmt_x(char *z, uint32_t x, int lcase, int mindig)
{
    char *a = z;
    const char *alpha = lcase? "0123456789abcdef" : "0123456789ABCDEF";
    for (; x; x >>= 4) *--a = alpha[x & 0xf];
    while (z - a < mindig) *--a = '0';
    return a;
}

static char *fmt_d(char *z, uint32_t x, int mindig)
{
    char *a = z;
    for (; x; x /= 10) *--a = '0' + x % 10;
    while (z - a < mindig) *--a = '0';
    return a;
}

static size_t hexfloat(FILE *f, long double x, int width, int prec, int flags, int c, const char *prefix, int preflen)
{
    uint32_t digs[(LDBL_MANT_DIG + 31) / 32 + 1];
    uint32_t *a, *z;
    int e2;
    x = frexpl(x, &e2);
    if (x) {
        x *= 2;
        e2--;
    }
    a = z = digs;
    do {
        *z = x;
        x = (x - *z++) * 0x1p32;
    } while (x);

    if (prec < 0) prec = (LDBL_MANT_DIG + 3) / 4;
    if (prec < 8 * (z - a - 1)) {
        uint32_t *r = a + 1 + prec / 8;
        uint32_t mask = (1ul << (31 - 4 * (prec % 8)) << 1) - 1;
        uint32_t away = *r & mask;
        *r -= away;
        long double large = 1/LDBL_EPSILON;
        if ((*r & (mask << 1)) || (!(mask + 1) && (r[-1] & 1)))
            large += 1;
        long double small;
        if (away == 0 && r == z - 1)
            small = 0;
        else if (away <= mask / 2)
            small = 0.25;
        else if (away == (mask / 2) + 1 && r == z - 1)
            small = 0.5;
        else
            small = 0.75;
        if (*prefix == '-')
            large = -large, small = -small;
        if (large + small != large)
        {
            *r += mask + 1;
            while (!*r) {
                --r;
                ++*r;
            }
            if (r == a) {
                *a = 1;
                e2++;
            }
        }
        z = r + !!*r;
    }
    char ebuf[8];
    char *ez, *ea;

    ez = ebuf + sizeof ebuf;
    ea = fmt_d(ez, abs(e2), 1);
    if (e2 < 0) *--ea = '-';
    else *--ea = '+';
    *--ea = 'P' | (c & 32);
    /* unpadded output length is now:
     * preflen      for the prefix
     * + 1          for the pre-radix digit
     * + 1          for the radix if it is printed
     * + prec       for the post-radix digits
     * + (ez - ea)  for the exponent
     *
     * Of these, prec is the only one that could be huge, all the others are nominal.
     */
    int olen = preflen + 1 + (prec > 0 || (flags & FLG_ALTF)) + (ez - ea);
    if (addo(&olen, prec))
        return INT_MAX + 1u;
    pad(f, ' ', width, olen, flags);
    __fwritex(f, prefix, preflen);
    pad(f, '0', width, olen, flags ^ FLG_ZERO);

    char digbuf[8];
    char *da, *dz;
    dz = digbuf + sizeof digbuf;
    da = fmt_x(dz, *a, c & 32, 1);
    __fwritex(f, da, 1);
    if (prec > 0 || (flags & FLG_ALTF))
        __fwritex(f, ".", 1);
    for (const uint32_t *i = a + 1; prec > 0 && i < z; prec -= 8, i++)
    {
        da = fmt_x(dz, *i, c & 32, 8);
        __fwritex(f, da, MIN(8, prec));
    }
    pad(f, '0', prec, 0, 0);
    __fwritex(f, ea, ez - ea);
    pad(f, ' ', width, olen, flags ^ FLG_LEFT);
    return MAX(olen, width);
}

/* one of the largest possible outputs is LDBL_TRUE_MIN == 2^(LDBL_MIN_EXP - LDBL_MANT_DIG)
 * which has LDBL_MANT_DIG - LDBL_MIN_EXP digits.
 * As intermediate form, I choose the base-1-billion form, in which the number is
 * specified as list of 32-bit numbers, where each represents 9 decimal digits of the result.
 * Therefore the size of the intermediate array I need is the above number,
 * divided by 9 rounding up. For convenience I add 1 for the unconditional pre-radix block.
 * Note that this comes out at ca. 8kB for ld80 and ld128 archs. */
#define BILLION 1000000000
static size_t decfloat(FILE *f, long double x, int width, int prec, int flags, int c, enum fmt fmt, const char *prefix, int preflen)
{
    static const unsigned char mant_dig_per_type[] = { FLT_MANT_DIG, DBL_MANT_DIG, LDBL_MANT_DIG };
    static const unsigned short arrsz_per_type[] = { (FLT_MANT_DIG - FLT_MIN_EXP + 8) / 9 + 1, (DBL_MANT_DIG - DBL_MIN_EXP + 8) / 9 + 1, (LDBL_MANT_DIG - LDBL_MIN_EXP + 8) / 9 + 1 };
    int arrsz = arrsz_per_type[fmt];
    uint32_t digits[arrsz];
    uint32_t *a, *z, *rp;
    int e2;
    x = frexpl(x, &e2);
    if (x) {
        x *= 0x1p29;
        e2 -= 29;
    }
    if (e2 < 0) a = digits;
    else a = digits + arrsz - mant_dig_per_type[fmt];
    z = a;
    rp = a + 1;
    do {
        *z = x;
        x = (x - *z++) * BILLION;
    } while (x);

    while (e2 > 0) {
        int sh = MIN(29, e2);
        e2 -= sh;
        uint64_t carry = 0;
        for (uint32_t *i = z; i-- > a;)
        {
            carry |= (uint64_t)*i << sh;
            *i = carry % BILLION;
            carry /= BILLION;
        }
        if (carry)
            *--a = carry;
        while (z > a + 1 && !z[-1])
            z--;
    }
    while (e2 < 0) {
        int sh = MIN(9, -e2);
        e2 += sh;
        uint32_t carry = 0;
        uint32_t mask = (1ul << sh) - 1;
        for (uint32_t *i = a; i < z; i++)
        {
            uint32_t carry_out = *i & mask;
            *i = (*i >> sh) + (BILLION >> sh) * carry;
            carry = carry_out;
        }
        if (carry)
            *z++ = (BILLION >> sh) * carry;
        while (a < z - 1 && !*a) a++;
    }
    int do_round = 0;
    uint32_t *r;
    uint32_t mod;
    static const uint32_t p10[] = {
        1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000
    };
    if (prec < 0) prec = 6;
    if ((c|32) == 'f') {
        if (a >= rp) a = rp - 1;
        if (z < rp) z = rp;
        do_round = prec < 9 * (z - rp);
        if (do_round) {
            r = rp + (prec / 9);
            mod = p10[9 - (prec % 9)];
        }
    } else {
        int num_dig_in_lead = 1;
        for (uint32_t test = 10; test < *a; test *= 10) num_dig_in_lead++;
        int num_dig = num_dig_in_lead + 9 * (z - a - 1);
        do_round = num_dig - ((c|32) == 'e') > prec;
        if (do_round) {
            int rounddig = prec - num_dig_in_lead + ((c|32) == 'e');
            r = a + (rounddig + 9) / 9;
            mod = p10[9 - (rounddig + 9) % 9];
        }
    }
    if (do_round) {
        uint32_t away = *r % mod;
        *r -= away;
        long double large = 1/LDBL_EPSILON;
        if (((*r / mod) & 1) || (mod == BILLION && r > a && (r[-1] & 1)))
            large += 1;
        long double small;
        if (away == 0 && r == z - 1)
            small = 0;
        else if (away < mod / 2)
            small = 0.25;
        else if (away == mod / 2 && r == z - 1)
            small = 0.5;
        else
            small = 0.75;

        if (preflen && *prefix == '-')
            large = -large, small = -small;
        if (large + small != large) {
            *r += mod;
            while (r > a && *r == BILLION) {
                *r = 0;
                --r;
                ++*r;
            }
            if (r == a && *r == BILLION) {
                *r = 0;
                --r;
                a = r;
                *r = 1;
            }
        }
        z = r + !!*r;
    }

    int trim_zeros = 0;
    int e10;
    if ((c|32) != 'f') {
        /* have to recalc from above because rounding might have changed things */
        int num_dig_in_lead = 1;
        for (uint32_t test = 10; test < *a; test *= 10) num_dig_in_lead++;
        e10 = 9 * (rp - a - 1) + num_dig_in_lead - 1;
    }
    /* now we can resolve %g */
    if ((c|32) == 'g') {
        int p = prec;
        if (p == 0) p = 1;
        if (p > e10 && e10 >= -4) {
            prec = p - e10 - 1;
            c--;
        } else {
            prec = p - 1;
            c -= 2;
        }
    }

    if ((c|32) == 'f') {
        /* have to reconfig since rounding might have moved these again */
        if (a >= rp) a = rp - 1;
        if (z < rp) z = rp;
        char digbuf[9];
        char *da, *dz;
        dz = digbuf + sizeof digbuf;
        da = fmt_d(dz, *a, 1);
        /* unpadded output length will now be:
         * preflen          for the prefix
         * + (dz - da)      for the first B1B digit
         * + 9 * (rp - a - 1) for the remaining pre-radix B1B digits
         * + 1              for the radix point if it is printed
         * + prec           for the post-radix digits.
         */
        int olen = (dz - da) + 9 * (rp - a - 1) + ((flags & FLG_ALTF) || (prec > 0)) + preflen;
        if (addo(&olen, prec)) return INT_MAX + 1u;
        pad(f, ' ', width, olen, flags);
        __fwritex(f, prefix, preflen);
        pad(f, '0', width, olen, flags ^ FLG_ZERO);
        __fwritex(f, da, dz - da);
        for (const uint32_t *i = a + 1; i < rp; i++) {
            da = fmt_d(dz, *i, 9);
            __fwritex(f, da, 9);
        }
        if (prec > 0 || (flags & FLG_ALTF))
            __fwritex(f, ".", 1);
        for (const uint32_t *i = rp; i < z && prec > 0; i++, prec -= 9)
        {
            da = fmt_d(dz, *i, 9);
            __fwritex(f, da, MIN(prec, 9));
        }
        pad(f, '0', prec, 0, 0);
        pad(f, ' ', width, olen, flags ^ FLG_LEFT);
        return MAX(width, olen);
    } else {
        /* exponential output */
        char digbuf[9];
        char *da, *dz;
        dz = digbuf + sizeof digbuf;
        da = fmt_d(dz, *a, 1);
        char ebuf[7];
        char *ez = ebuf + sizeof ebuf;
        char *ea = fmt_d(ez, abs(e10), 2);
        *--ea = e10 < 0? '-' : '+';
        *--ea = c;

        /* unpadded output length will now be:
         * preflen              for the prefix
         * + 1                  for the pre-radix digit
         * + 1                  for the radix point if it is printed
         * + prec               for the post-radix digits
         * + (ez - ea)          for the exponent
         */
        int olen = preflen + 1 + (prec > 0 || (flags & (FLG_ALTF))) + (ez - ea);
        if (addo(&olen, prec)) return INT_MAX + 1u;
        pad(f, ' ', width, olen, flags);
        __fwritex(f, prefix, preflen);
        pad(f, '0', width, olen, flags ^ FLG_ZERO);
        if (prec > 0 || (flags & FLG_ALTF))
            __fwritex(f, ".", 1);
        __fwritex(f, da + 1, MIN(prec, dz - da - 1));
        prec -= dz - da - 1;
        for (const uint32_t *i = a + 1; i < z && prec > 0; i++, prec -= 9)
        {
            da = fmt_d(dz, *i, 9);
            __fwritex(f, da, MIN(prec, 9));
        }
        pad(f, '0', prec, 0, flags);
        __fwritex(f, ea, ez - ea);
        pad(f, ' ', width, olen, flags ^ FLG_LEFT);
        return MAX(width, olen);
    }
}

hidden size_t __fmt_fp(FILE *f, long double x, int width, int prec, int flags, int c, enum fmt fmt)
{
    const char *prefix = "-0X+0X 0X-0x+0x 0x";
    int preflen = 1;
    if (signbit(x))
        x = -x;
    else if (flags & FLG_SIGN)
        prefix += 3;
    else if (flags & FLG_MARK)
        prefix += 6;
    else
        prefix++, preflen = 0;

    if (c & 32) prefix += 9;

    if (!isfinite(x)) {
        const char *s = "NANnanINFinf";
        if (isinf(x)) s += 6;
        if (c & 32) s += 3;
        pad(f, ' ', width, preflen + 3, flags & ~FLG_ZERO);
        __fwritex(f, prefix, preflen);
        __fwritex(f, s, 3);
        pad(f, ' ', width, preflen + 3, flags ^ FLG_LEFT);
        return MAX(width, preflen + 3);
    }

    if ((c|32) == 'a') return hexfloat(f, x, width, prec, flags, c, prefix, preflen + 2);
    return decfloat(f, x, width, prec, flags, c, fmt, prefix, preflen);
}
