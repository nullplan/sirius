#if __ARM_ARCH < 7
#if __ARM_ARCH > 4
#define BLX "blx "
#elif defined __thumb__
#define BLX "bl __thumb_bx_"
#else
#define BLX "mov lr,pc; bx "
#endif
#include <features.h>
#include <stddef.h>

#define a_barrier a_barrier
static inline void a_barrier(void)
{
    extern hidden size_t __a_barrier_ptr;
    __asm__(BLX "%0" :: "r"(__a_barrier_ptr) : "lr","memory");
}

#define a_cas a_cas
static inline int a_cas(volatile int *p, int e, int n)
{
    extern hidden size_t __a_cas_ptr;
    register int r0 __asm__("r0");
    register int r1 __asm__("r1") = n;
    register volatile int *r2 __asm__("r2") = p;
    for (;;)
    {
        r0 = e;
        __asm__(BLX "%2" : "+r"(r0), "+m"(*p) : "r"(__a_cas_ptr), "r"(r1), "r"(r2) : "cc","lr","r3","ip");
        if (!r0) return e;
        int v = *p;
        if (v != e) return v;
    }
}
#else
#define a_barrier a_barrier
static inline void a_barrier(void)
{
    __asm__("dmb ish" ::: "memory");
}

#define a_pre_llsc a_barrier
#define a_post_llsc a_barrier

#define a_ll a_ll
static inline int a_ll(volatile int *p)
{
    int v;
    __asm__ volatile("ldrex %0, [%1]" : "=r"(v) : "r"(p), "m"(*p));
    return v;
}

#define a_sc a_sc
static inline int a_sc(volatile int *p, int v)
{
    int rv;
    __asm__("strex %0, %2, [%3]" : "=&r"(rv), "=m"(*p) : "r"(v), "r"(p));
    return rv == 0;
}
#endif

#if __ARM_ARCH >= 5 && (!defined __thumb__ || defined __thumb2__)
#define a_clz a_clz
static inline int a_clz(size_t x)
{
    __asm__("clz %0, %1" : "=r"(x) : "r"(x));
    return x;
}
#endif

#if __ARM_ARCH >= 7 || defined __ARM_ARCH_6T2__
#define a_ctz a_ctz
static inline int a_ctz(size_t x)
{
    __asm__("rbits %0, %1; clz %0, %0" : "=r"(x) : "r"(x));
    return x;
}
#endif

static inline _Noreturn void a_crash(void)
{
    __asm__(".syntax unified\n\tudf 0");
    __builtin_unreachable();
}
