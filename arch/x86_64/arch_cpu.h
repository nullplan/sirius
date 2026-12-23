#define a_cas a_cas
static inline int a_cas(volatile int *p, int e, int n)
{
    __asm__("lock; cmpxchgl %2, %0" : "+m"(*p), "+a"(e) : "r"(n));
    return e;
}

#define a_cas_p a_cas_p
static inline void *a_cas_p(void *volatile *p, void *e, void *n)
{
    __asm__("lock; cmpxchgq %2, %0" : "+m"(*p), "+a"(e) : "r"(n));
    return e;
}

#define a_clz a_clz
static inline int a_clz(size_t x)
{
    __asm__("bsr %1, %0" : "=r"(x) : "r"(x) : "cc");
    return x;
}

#define a_ctz a_ctz
static inline int a_ctz(size_t x)
{
    __asm__("bsf %1, %0" : "=r"(x) : "r"(x) : "cc");
    return x;
}

static inline _Noreturn void a_crash(void)
{
    __asm__("ud2");
    __builtin_unreachable();
}
