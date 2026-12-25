#ifndef CPU_H
#define CPU_H
#include <stddef.h>
#include <stdint.h>
#include "arch_cpu.h"

#ifndef a_barrier
static inline void a_barrier(void)
{
    __asm__("" ::: "memory");
}
#endif

#ifndef a_cas
static inline int a_cas(volatile int *p, int e, int n)
{
    int v;
    a_pre_llsc();
    do {
        v = a_ll(p);
        if (v != e)
            break;
    } while (!a_sc(p, n));
    a_post_llsc();
    return v;
}
#endif

#ifndef a_cas_p
#ifdef a_ll_p
static inline void *a_cas_p(void *volatile *p, void *e, void *n)
{
    void *v;
    a_pre_llsc();
    do {
        v = a_ll_p(p);
        if (v != e)
            break;
    } while (!a_sc_p(p, n));
    a_post_llsc();
    return v;
}
#else
_Static_assert(sizeof (void *) == sizeof (int), "");
static inline void *a_cas_p(void *volatile *p, void *e, void *n)
{
    return ((void *)a_cas((volatile int *)(p), (int)(e), (int)(n)));
}
#endif
#endif

#ifndef a_ctz
#ifdef a_clz
static inline int a_ctz(size_t x)
{
    return 8 * sizeof (size_t) - 1 - a_clz(x & -x);
}
#else
#define a_ctz32 a_ctz32
static inline int a_ctz32(uint32_t x)
{
    /*           1         2         3
     * 01234567890123456789012345678901
     * 00000111110111001101011000101001
     *                            ^^^^
     * 00000    0
     * 00001    1
     * 00010    23
     * 00011    2
     * 00100    29
     * 00101    24
     * 00110    14
     * 00111    3
     * 01000    30
     * 01001    27
     * 01010    25
     * 01011    18
     * 01100    20
     * 01101    15
     * 01110    10
     * 01111    4
     * 10000    31
     * 10001    22
     * 10010    28
     * 10011    13
     * 10100    26
     * 10101    17
     * 10110    19
     * 10111    9
     * 11000    21
     * 11001    12
     * 11010    16
     * 11011    8
     * 11100    11
     * 11101    7
     * 11110    6
     * 11111    5
     *
     * 0000 0111 1101 1100 1101 0110 0010 1001
     *
     */
    static const unsigned char tab[] = {
        0, 1, 23, 2, 29, 24, 14, 3,
        30, 27, 25, 18, 20, 15, 10, 4,
        31, 22, 28, 13, 26, 17, 19, 9,
        21, 12, 16, 8, 11, 7, 6, 5,
    };
    return tab[((x & -x) * 0x07dcd629u) >> 27];
}

#define a_ctz64 a_ctz64
static inline int a_ctz64(uint64_t x)
{
    /*           1         2         3         4         5         6
     * 0123456789012345678901234567890123456789012345678901234567890123
     * 0000001111110111100111010111000110110100110010110000101010001001
     *
     * 000000   0           100000  63
     * 000001   1           100001  47
     * 000010   48          100010  56
     * 000011   2           100011  27
     * 000100   57          100100  60
     * 000101   49          100101  41
     * 000110   28          100110  37
     * 000111   3           100111  16
     * 001000   61          101000  54
     * 001001   58          101001  35
     * 001010   50          101010  52
     * 001011   42          101011  21
     * 001100   38          101100  44
     * 001101   29          101101  32
     * 001110   17          101110  23
     * 001111   4           101111  11
     * 010000   62          110000  46
     * 010001   55          110001  26
     * 010010   59          110010  40
     * 010011   36          110011  15
     * 010100   53          110100  34
     * 010101   51          110101  20
     * 010110   43          110110  31
     * 010111   22          110111  10
     * 011000   45          111000  25
     * 011001   39          111001  14
     * 011010   33          111010  19
     * 011011   30          111011  9
     * 011100   24          111100  13
     * 011101   18          111101  8
     * 011110   12          111110  7
     * 011111   5           111111  6
     *
     * 0000 0011 1111 0111 1001 1101 0111 0001 1011 0100 1100 1011 0000 1010 1000 1001
     */
    if (sizeof (long) == 4) {
        if ((uint32_t)x) return a_ctz32(x);
        return 32 + a_ctz32(x >> 32);
    }
    static const unsigned char tab[] = {
        0, 1, 48, 2, 57, 49, 28, 3,
        61, 58, 50, 42, 38, 29, 17, 4,
        62, 55, 59, 36, 53, 51, 43, 22,
        45, 39, 33, 30, 24, 18, 12, 5,
        63, 47, 56, 27, 60, 41, 37, 16,
        54, 35, 52, 21, 44, 32, 23, 11,
        46, 26, 40, 15, 34, 20, 31, 10,
        25, 14, 19, 9, 13, 8, 7, 6,
    };
    return tab[((x & -x) * 0x03f79d71b4cb0a89ull) >> 58];
}

static inline int a_ctz(size_t x)
{
    if (sizeof (size_t) == 4)
        return a_ctz32(x);
    return a_ctz64(x);
}
#endif
#endif

#ifndef a_ctz32
#define a_ctz32 a_ctz
#endif
#ifndef a_ctz64
static inline int a_ctz64(uint64_t x)
{
    if (sizeof (long) == 8) return a_ctz(x);
    if ((size_t)x) return a_ctz(x);
    return 32 + a_ctz(x >> 32);
}
#endif
#endif
