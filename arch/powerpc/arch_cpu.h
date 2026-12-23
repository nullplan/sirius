#define a_barrier a_barrier
static inline void a_barrier(void)
{
    __asm__("sync" ::: "memory");
}

#define a_pre_llsc a_barrier
#define a_post_llsc a_post_llsc
static inline void a_post_llsc(void)
{
    __asm__("isync" ::: "memory");
}

#define a_ll a_ll
static inline int a_ll(volatile int *p)
{
    int rv;
    __asm__ volatile("lwarx %0, 0, %1" : "=r"(rv) : "r"(p), "m"(*p));
    return rv;
}

#define a_sc a_sc
static inline int a_sc(volatile int *p, int v)
{
    int cr;
    __asm__("stwcx. %3, 0, %2; mfcr %1" : "=m"(*p), "=r"(cr) : "r"(p), "r"(v) : "cc");
    return cr & 0x20000000;
}

#define a_clz a_clz
static inline int a_clz(size_t x)
{
    __asm__("cntlzw %0, %1" : "=r"(x) : "r"(x));
    return x;
}

#ifdef __ARCH_PWR9
#define a_ctz a_ctz
static inline int a_ctz(size_t x)
{
    __asm__("cnttzw %0, %1" : "=r"(x) : "r"(x));
    return x;
}
#endif

static inline _Noreturn void a_crash(void)
{
    __asm__(".long 0");
    __builtin_unreachable();
}
