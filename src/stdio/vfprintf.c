#define _XOPEN_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <stdarg.h>
#include <stddef.h>
#include <wchar.h>
#include "libc.h"
#include "syscall.h"

#define ALL_FLAGS (FLG_MARK | FLG_LEFT | FLG_SIGN | FLG_ZERO | FLG_THOU | FLG_ALTF)

enum {
    BARE, LPRE, LLPRE, CLPRE, HPRE, HHPRE, ZTPRE, JPRE,
    WPRE, W8PRE, W1PRE, W3PRE, W6PRE, W16PRE, W32PRE, W64PRE,
    WFPRE, WF8PRE, WF1PRE, WF3PRE, WF6PRE, WF16PRE, WF32PRE, WF64PRE,
    END,
    NOTHING,
    SCHAR, SHORT, INT, LONG, LLONG, INTMAX, PTRDIFF, WINT, INT8, INT16, INT32, INT64,
    INT_FAST8, INT_FAST16, INT_FAST32, INT_FAST64,
    UCHAR, USHORT, UINT, ULONG, ULLONG, UINTMAX, SIZE, UINT8, UINT16, UINT32, UINT64,
    UINT_FAST8, UINT_FAST16, UINT_FAST32, UINT_FAST64,
    PSCHAR, PSHORT, PINT, PLONG, PLLONG, PINTMAX, PPTRDIFF, PINT8, PINT16, PINT32, PINT64,
    PINT_FAST8, PINT_FAST16, PINT_FAST32, PINT_FAST64, PCHAR, PWCHAR, PVOID,
    DBL, LDBL,
};

union arg {
    intmax_t i;
    uintmax_t u;
    long double f;
    void *p;
};

static union arg pop_arg(int type, va_list *pap)
{
    union arg a;
    switch (type)
    {
        case SCHAR:         a.i = (signed char)va_arg(*pap, int); break;
        case SHORT:         a.i = (short)va_arg(*pap, int); break;
        case INT:           a.i = va_arg(*pap, int); break;
        case LONG:          a.i = va_arg(*pap, long); break;
        case LLONG:         a.i = va_arg(*pap, long long); break;
        case INTMAX:        a.i = va_arg(*pap, intmax_t); break;
        case PTRDIFF:       a.i = va_arg(*pap, ptrdiff_t); break;
        case WINT:          a.i = va_arg(*pap, wint_t); break;
        case INT8:          a.i = (int8_t)va_arg(*pap, int); break;
        case INT16:         a.i = (int16_t)va_arg(*pap, int); break;
        case INT32:         a.i = va_arg(*pap, int32_t); break;
        case INT64:         a.i = va_arg(*pap, int64_t); break;
        case INT_FAST8:     a.i = (int_fast8_t)va_arg(*pap, int); break;
        case INT_FAST32:    a.i = va_arg(*pap, int_fast32_t); break;
        case INT_FAST64:    a.i = va_arg(*pap, int_fast64_t); break;
        case INT_FAST16:
            if (sizeof (int_fast16_t) < sizeof (int))
                a.i = (int_fast16_t)va_arg(*pap, int);
            else
                a.i = va_arg(*pap, int_fast16_t);
            break;

        case UCHAR:         a.u = (unsigned char)va_arg(*pap, int); break;
        case USHORT:        a.u = (unsigned short)va_arg(*pap, int); break;
        case UINT:          a.u = va_arg(*pap, unsigned int); break;
        case ULONG:         a.u = va_arg(*pap, unsigned long); break;
        case ULLONG:        a.u = va_arg(*pap, unsigned long long); break;
        case UINTMAX:       a.u = va_arg(*pap, uintmax_t); break;
        case SIZE:          a.u = va_arg(*pap, size_t); break;
        case UINT8:         a.u = (uint8_t)va_arg(*pap, int); break;
        case UINT16:        a.u = (uint16_t)va_arg(*pap, int); break;
        case UINT32:        a.u = va_arg(*pap, uint32_t); break;
        case UINT64:        a.u = va_arg(*pap, uint64_t); break;
        case UINT_FAST8:    a.u = (uint_fast8_t)va_arg(*pap, int); break;
        case UINT_FAST32:   a.u = va_arg(*pap, uint_fast32_t); break;
        case UINT_FAST64:   a.u = va_arg(*pap, uint_fast64_t); break;
        case UINT_FAST16:
            if (sizeof (uint_fast16_t) < sizeof (int))
                a.i = (uint_fast16_t)va_arg(*pap, int);
            else
                a.i = va_arg(*pap, uint_fast16_t);
            break;

        case DBL:   a.f = va_arg(*pap, double); break;
        case LDBL:  a.f = va_arg(*pap, long double); break;

        case PSCHAR: case PSHORT: case PINT: case PLONG: case PLLONG: case PINTMAX:
        case PPTRDIFF: case PINT8: case PINT16: case PINT32: case PINT64:
        case PINT_FAST8: case PINT_FAST16: case PINT_FAST32: case PINT_FAST64: case PCHAR:
        case PWCHAR: case PVOID:
            a.p = va_arg(*pap, void *);

        default: assert(0);
    }
    return a;
}
static int addo(int *x, size_t a)
{
    if (a > INT_MAX - *x)
        return 1;
    *x += a;
    return 0;
}

static char *fmt_b(char *z, uintmax_t x)
{
    for (       ; x > ULONG_MAX; x >>= 1) *--z = '0' | (x & 1);
    for (unsigned long y = x; y; y >>= 1) *--z = '0' | (y & 1);
    return z;
}

static char *fmt_o(char *z, uintmax_t x)
{
    for (       ; x > ULONG_MAX; x >>= 3) *--z = '0' | (x & 7);
    for (unsigned long y = x; y; y >>= 3) *--z = '0' | (y & 7);
    return z;
}

static char *fmt_d(char *z, uintmax_t x)
{
    for (       ; x > ULONG_MAX; x /= 10) *--z = '0' + (x % 10);
    for (unsigned long y = x; y; y /= 10) *--z = '0' + (y % 10);
    return z;
}

static char *fmt_x(char *z, uintmax_t x, int lcase)
{
    const char *alpha = lcase ? "0123456789abcdef" : "0123456789ABCDEF";
    for (       ; x > ULONG_MAX; x >>= 4) *--z = alpha[x & 15];
    for (unsigned long y = x; y; y >>= 4) *--z = alpha[y & 15];
    return z;

}

static int parse_argpos(const char **pf)
{
    int rv = -1;
    const char *fmt = *pf;
    if (fmt[0] - '1' < 9u && fmt[1] == '$') {
        rv = fmt[0] - '1';
        *pf = fmt + 2;
    }
    return rv;
}

static int parse_flags(const char **pf)
{
    int rv = 0;
    const char *fmt = *pf;
    while (*fmt - ' ' < 32u && FLG(*fmt) & ALL_FLAGS)
        rv |= FLG(*fmt++);
    *pf = fmt;
    if ((rv & FLG_ZERO) && (rv & FLG_LEFT))
        rv -= FLG_ZERO;
    return rv;
}

static int parse_width(const char **pf, int *ppositional, int *width, va_list *pap, int *nl_type, const union arg *nl_arg)
{
    const char *fmt = *pf;
    if (*fmt - '0' < 10u) {
        *width = strtol(fmt, (char **)pf, 10);
        return 0;
    } else if (*fmt == '*') {
        if (fmt[1] - '1' < 9u && fmt[2] == '$') {
            if (*ppositional < 0) return __set_errno(EINVAL);
            *ppositional = 1;
            int t = fmt[1] - '1';
            if (!pap) nl_type[t] = INT;
            else *width = nl_arg[t].i;
            *pf = fmt + 3;
        } else {
            if (*ppositional > 0) return __set_errno(EINVAL);
            *ppositional = -1;
            if (pap) *width = va_arg(*pap, int);
            *pf = fmt + 1;
        }
    }
    return 0;
}

static int parse_prec(const char **pf, int *ppositional, int *prec, va_list *pap, int *nl_type, const union arg *nl_arg)
{
    const char *fmt = *pf;
    if (*fmt == '.') {
        if (fmt[1] == '*') {
            if (fmt[2] - '1' < 9u && fmt[3] == '$') {
                if (*ppositional < 0) return __set_errno(EINVAL);
                *ppositional = 1;
                int t = fmt[2] - '1';
                if (!pap) nl_type[t] = INT;
                else *prec = nl_arg[t].i;
                *pf = fmt + 4;
            } else {
                if (*ppositional > 0) return __set_errno(EINVAL);
                *ppositional = -1;
                if (pap) *prec = va_arg(*pap, int);
                *pf = fmt + 2;
            }
        } else {
            *prec = strtol(fmt + 1, (char **)pf, 10);
        }
    }
    return 0;
}

static int parse_conv(const char **pf)
{
#define S(x) [(x) - '0']
    static const unsigned char state_machine[END]['z' - '0' + 1] = {
        [BARE] = {
            S('l') = LPRE, S('L') = CLPRE, S('h') = HPRE, S('z') = ZTPRE,
            S('t') = ZTPRE, S('j') = JPRE, S('w') = WPRE,
            S('d') = INT, S('i') = INT, S('b') = UINT, S('B') = UINT, S('o') = UINT,
            S('u') = UINT, S('x') = UINT, S('X') = UINT, S('n') = PINT,
            S('a') = DBL, S('e') = DBL, S('f') = DBL, S('g') = DBL,
            S('A') = DBL, S('E') = DBL, S('F') = DBL, S('G') = DBL,
            S('c') = INT, S('s') = INT, S('p') = PVOID, S('C') = WINT,
            S('S') = PWCHAR, S('m') = NOTHING
        },
        [LPRE] = {
            S('l') = LLPRE,
            S('d') = LONG, S('i') = LONG, S('b') = ULONG, S('B') = ULONG, S('o') = ULONG,
            S('u') = ULONG, S('x') = ULONG, S('X') = ULONG, S('n') = PLONG,

            S('a') = DBL, S('e') = DBL, S('f') = DBL, S('g') = DBL,
            S('A') = DBL, S('E') = DBL, S('F') = DBL, S('G') = DBL,
        },
        [LLPRE] = {
            S('d') = LLONG, S('i') = LLONG, S('b') = ULLONG, S('B') = ULLONG,
            S('o') = ULLONG, S('u') = ULLONG, S('x') = ULLONG, S('X') = ULLONG, S('n') = PLLONG,
        },
        [CLPRE] = {
            S('a') = LDBL, S('e') = LDBL, S('f') = LDBL, S('g') = LDBL,
            S('A') = LDBL, S('E') = LDBL, S('F') = LDBL, S('G') = LDBL,
        },
        [HPRE] = {
            S('h') = HPRE,
            S('d') = SHORT, S('i') = SHORT, S('b') = USHORT, S('B') = USHORT, S('o') = USHORT,
            S('u') = USHORT, S('x') = USHORT, S('X') = USHORT, S('n') = PSHORT,
        },
        [HHPRE] = {
            S('d') = SCHAR, S('i') = SCHAR, S('b') = UCHAR, S('B') = UCHAR, S('o') = UCHAR,
            S('u') = UCHAR, S('x') = UCHAR, S('X') = UCHAR, S('n') = PSCHAR,
        },
        [ZTPRE] = {
            S('d') = PTRDIFF, S('i') = PTRDIFF, S('b') = SIZE, S('B') = SIZE, S('o') = SIZE,
            S('u') = SIZE, S('x') = SIZE, S('X') = SIZE, S('n') = PPTRDIFF,
        },
        [JPRE] = {
            S('d') = INTMAX, S('i') = INTMAX, S('b') = UINTMAX, S('B') = UINTMAX, S('o') = UINTMAX,
            S('u') = UINTMAX, S('x') = UINTMAX, S('X') = UINTMAX, S('n') = PINTMAX,
        },
        [WPRE] = { S('8') = W8PRE, S('1') = W1PRE, S('3') = W3PRE, S('6') = W6PRE, S('f') = WFPRE, },
        [W8PRE] = {
            S('d') = INT8, S('i') = INT8, S('b') = UINT8, S('B') = UINT8, S('o') = UINT8,
            S('u') = UINT8, S('x') = UINT8, S('X') = UINT8, S('n') = PINT8,
        }, 
        [W1PRE] = { S('6') = W16PRE, }, 
        [W3PRE] = { S('2') = W32PRE, }, 
        [W6PRE] = { S('4') = W64PRE, }, 
        [W16PRE] = {
            S('d') = INT16, S('i') = INT16, S('b') = UINT16, S('B') = UINT16, S('o') = UINT16,
            S('u') = UINT16, S('x') = UINT16, S('X') = UINT16, S('n') = PINT16,
        }, 
        [W32PRE] = {
            S('d') = INT32, S('i') = INT32, S('b') = UINT32, S('B') = UINT32, S('o') = UINT32,
            S('u') = UINT32, S('x') = UINT32, S('X') = UINT32, S('n') = PINT32,
        }, 
        [W64PRE] = {
            S('d') = INT64, S('i') = INT64, S('b') = UINT64, S('B') = UINT64, S('o') = UINT64,
            S('u') = UINT64, S('x') = UINT64, S('X') = UINT64, S('n') = PINT64,
        },
        [WFPRE] = { S('8') = WF8PRE, S('1') = WF1PRE, S('3') = WF3PRE, S('6') = WF6PRE, }, 
        [WF8PRE] = {
            S('d') = INT_FAST8, S('i') = INT_FAST8, S('b') = UINT_FAST8, S('B') = UINT_FAST8, S('o') = UINT_FAST8,
            S('u') = UINT_FAST8, S('x') = UINT_FAST8, S('X') = UINT_FAST8, S('n') = PINT_FAST8,
        }, 
        [WF1PRE] = { S('6') = WF16PRE, }, 
        [WF3PRE] = { S('2') = WF32PRE, }, 
        [WF6PRE] = { S('4') = WF64PRE, }, 
        [WF16PRE] = {
            S('d') = INT_FAST16, S('i') = INT_FAST16, S('b') = UINT_FAST16, S('B') = UINT_FAST16, S('o') = UINT_FAST16,
            S('u') = UINT_FAST16, S('x') = UINT_FAST16, S('X') = UINT_FAST16, S('n') = PINT_FAST16,
        }, 
        [WF32PRE] = {
            S('d') = INT_FAST32, S('i') = INT_FAST32, S('b') = UINT_FAST32, S('B') = UINT_FAST32, S('o') = UINT_FAST32,
            S('u') = UINT_FAST32, S('x') = UINT_FAST32, S('X') = UINT_FAST32, S('n') = PINT_FAST32,
        }, 
        [WF64PRE] = {
            S('d') = INT_FAST64, S('i') = INT_FAST64, S('b') = UINT_FAST64, S('B') = UINT_FAST64, S('o') = UINT_FAST64,
            S('u') = UINT_FAST64, S('x') = UINT_FAST64, S('X') = UINT_FAST64, S('n') = PINT_FAST64,
        },
    };
    int st = 0;
    const char *fmt = *pf;
    int c = *fmt++;
    while (c - '0' <= (unsigned)('z' - '0')) {
        st = state_machine[st]S(c);
        if (!st || st > END) break;
        c = *fmt++;
    }
    if (st < END) return __set_errno(EINVAL);
    *pf = fmt;
    return st;
}

static void pad(FILE *f, int c, int width, int len, int flags)
{
    if (width <= len || (flags & (FLG_LEFT | FLG_ZERO))) return;
    char buffer[256];
    len = width - len;
    memset(buffer, c, MIN(sizeof buffer, len));
    while (len >= sizeof buffer)
        __fwritex(f, buffer, sizeof buffer), len -= sizeof buffer;
    __fwritex(f, buffer, len);
}

static int do_literals(FILE *f, const char **pf)
{
    const char *fmt = *pf;
    const char *a = fmt + __stridx(fmt, '%');
    const char *z;
    for (z = a; z[0] == '%' && z[1] == '%'; a++, z += 2);
    if (f) __fwritex(f, fmt, a - fmt);
    *pf = z;
    return a - fmt;
}

static int printf_core(FILE *f, const char *fmt, va_list *pap, int *nl_type, union arg *nl_arg)
{
    int positional = 0;
    int rv = 0;
    while (*fmt)
    {
        if (addo(&rv, do_literals(f, &fmt))) return __set_errno(EOVERFLOW);
        if (*fmt != '%') continue;
        fmt++;
        int argpos = parse_argpos(&fmt);
        int flags = parse_flags(&fmt);
        int width = 0;
        if (parse_width(&fmt, &positional, &width, f? pap : 0, nl_type, nl_arg)) return -1;
        int prec = -1;
        if (parse_prec(&fmt, &positional, &prec, f? pap : 0, nl_type, nl_arg)) return -1;
        int type = parse_conv(&fmt);
        if (type < 0) return -1;
        if (type != NOTHING)
        {
            if (argpos < 0 && positional > 0) return __set_errno(EINVAL);
            if (argpos >= 0 && positional < 0) return __set_errno(EINVAL);
            if (!f && argpos >= 0) nl_type[argpos] = type;
        }
        if (!f) continue;

        union arg arg;
        if (type != NOTHING) {
            if (positional > 0)
                arg = nl_arg[argpos];
            else
                arg = pop_arg(type, pap);
        }
        const char *prefix = "-+ ";
        int preflen = 0;
        int c = fmt[-1];
        char *a, *z;
        char buf[MAX(MB_LEN_MAX, 8 * sizeof (intmax_t))];
        switch (c)
        {
            default:
                assert(0); /* if we get here, parse_conv() passed a broken conv spec */

            case 'd':
            case 'i':
                preflen = 1;
                if (arg.i < 0)
                    arg.u = -arg.i;
                else if (flags & FLG_SIGN)
                    prefix++;
                else if (flags & FLG_MARK)
                    prefix += 2;
                else
                    preflen = 0;
                /* fall through */
            case 'u':
                z = buf + sizeof buf;
                a = fmt_d(z, arg.u);
                break;

            case 'b':
            case 'B':
                if (flags & FLG_ALTF)
                {
                    prefix = "0B0b";
                    if (fmt[-1] & 32) prefix += 2;
                    preflen = 2;
                }
                z = buf + sizeof buf;
                a = fmt_b(z, arg.u);
                break;

            case 'o':
                z = buf + sizeof buf;
                a = fmt_o(z, arg.u);
                break;

            case 'p':
                flags |= FLG_ALTF;
                prec = 2 * sizeof (long);
                /* fall through */
            case 'x':
            case 'X':
                if ((flags & FLG_ALTF) && arg.u)
                {
                    prefix = "0X0x";
                    if (c & 32) prefix += 2;
                    preflen = 2;
                }
                z = buf + sizeof buf;
                a = fmt_x(z, arg.u, c & 32);
                break;

            case 'c':
            case 'C':
                if (type == WINT) {
                    a = buf;
                    int mblen = wctomb(buf, arg.i);
                    if (mblen < 0) return __set_errno(EILSEQ);
                    z = buf + mblen;
                } else {
                    a = buf;
                    buf[0] = arg.i;
                    z = buf + 1;
                }
                prec = 0;
                break;

            case 'm':
                arg.p = strerror(errno);
                /* fall through */
            case 's':
            case 'S':
                if (type == PWCHAR) {
                    const wchar_t *ws = arg.p;
                    size_t mbslen = 0;
                    size_t wcslen = 0;
                    for (;; wcslen++) {
                        wchar_t wc = ws[wcslen];
                        if (!wc) break;
                        int mblen = wctomb(buf, wc);
                        if (mblen < 0) return __set_errno(EILSEQ);
                        if (prec >= 0 && mbslen + mblen > prec) break;
                        mbslen += mblen;
                    }
                    if (addo(&rv, MAX(width, mbslen))) return __set_errno(EOVERFLOW);
                    pad(f, ' ', width, mbslen, flags);
                    for (size_t i = 0; i < wcslen; i++)
                    {
                        int mblen = wctomb(buf, ws[i]);
                        __fwritex(f, buf, mblen);
                    }
                    pad(f, ' ', width, mbslen, flags ^ FLG_LEFT);
                    continue;
                }
                a = arg.p;
                if (prec >= 0) {
                    z = memchr(a, 0, prec);
                    if (!z)
                        z = a + prec;
                }
                else
                    z = a + strlen(a);
                prec = 0;
                if (z - a > INT_MAX) return __set_errno(EOVERFLOW);
                break;

            case 'n':
                switch (type) {
                    case PSCHAR:        *(signed char *)arg.p = rv; break;
                    case PSHORT:        *(short *)arg.p = rv; break;
                    case PINT:          *(int *)arg.p = rv; break;
                    case PLONG:         *(long *)arg.p = rv; break;
                    case PLLONG:        *(long long *)arg.p = rv; break;
                    case PINTMAX:       *(intmax_t *)arg.p = rv; break;
                    case PPTRDIFF:      *(ptrdiff_t *)arg.p = rv; break;
                    case PINT8:         *(int8_t *)arg.p = rv; break;
                    case PINT16:        *(int16_t *)arg.p = rv; break;
                    case PINT32:        *(int32_t *)arg.p = rv; break;
                    case PINT64:        *(int64_t *)arg.p = rv; break;
                    case PINT_FAST8:    *(int_fast8_t *)arg.p = rv; break;
                    case PINT_FAST16:   *(int_fast16_t *)arg.p = rv; break;
                    case PINT_FAST32:   *(int_fast32_t *)arg.p = rv; break;
                    case PINT_FAST64:   *(int_fast64_t *)arg.p = rv; break;
                    default: assert(0); /* if we get here, parse_conv() returned a new type for 'n' conversion */
                }
                continue;

            case 'a': case 'e': case 'f': case 'g':
            case 'A': case 'E': case 'F': case 'G':
                if (addo(&rv, __fmt_fp(f, arg.f, width, prec, flags, c, type == DBL? fmt_double : fmt_long_double)))
                    return __set_errno(EOVERFLOW);
                continue;
        }

        /* this part prints everything between the a and z pointers */
        if (prec < 0) prec = 1;
        if (prec < z - a) prec = z - a;
        /* implementing this in case 'o' above would require some code duplication I'd like to avoid */
        if (c == 'o' && (flags & FLG_ALTF) && prec == z - a) prec++;
        if (addo(&rv, MAX(width, prec + preflen))) return __set_errno(EOVERFLOW);
        pad(f, ' ', width, prec + preflen, flags);
        __fwritex(f, prefix, preflen);
        pad(f, '0', width, prec + preflen, flags ^ FLG_ZERO);
        pad(f, '0', prec, z - a, 0);
        __fwritex(f, a, z - a);
        pad(f, ' ', width, prec + preflen, flags ^ FLG_LEFT);
    }
    if (positional > 0 && !f)
    {
        size_t i;
        for (i = 0; nl_type[i]; i++)
            nl_arg[i] = pop_arg(nl_type[i], pap);
        for (; i < NL_ARGMAX; i++)
            if (nl_type[i])
                return __set_errno(EINVAL);
    }
    return rv;
}

int vfprintf(FILE *restrict f, const char *restrict fmt, va_list ap)
{
    int nl_type[NL_ARGMAX + 1] = {0};
    union arg nl_arg[NL_ARGMAX];
    int rv;
    FLOCK(f);
    unsigned char tempbuf[80];
    unsigned char *oldbuf;
    if (!f->buf_size) {
        oldbuf = f->buf;
        f->buf = tempbuf;
        f->buf_size = sizeof tempbuf;
        f->dir = 0;
    }
    va_list ap2;
    va_copy(ap2, ap);
    __towrite(f);
    int olderr = f->flags & F_ERROR;
    f->flags &= ~F_ERROR;
    rv = printf_core(0, fmt, &ap2, nl_type, nl_arg);
    if (rv >= 0)
        rv = printf_core(f, fmt, &ap2, nl_type, nl_arg);
    if (f->flags & F_ERROR)
        rv = -1;
    f->flags |= olderr;
    va_end(ap2);
    if (f->buf == tempbuf) {
        rv |= fflush(f);
        f->buf = oldbuf;
        f->buf_size = 0;
        f->dir = 0;
    }
    FUNLOCK(f);
    return rv;
}
