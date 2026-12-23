#define a_barrier a_barrier
static inline void a_barrier(void)
{
    __asm__("dmb ish" ::: "memory");
}
 
#define a_pre_llsc()
#define a_post_llsc()

#define a_ll a_ll
static inline int a_ll(volatile int *p)
{
    int v;
    __asm__ volatile("ldaxr %w0, [%1]" : "=r"(v) : "r"(p), "m"(*p));
    return v;
}

#define a_ll_p a_ll_p
static inline void *a_ll_p(void *volatile *p)
{
    void *v;
    __asm__ volatile("ldaxr %0, [%1]" : "=r"(v) : "r"(p), "m"(*p));
    return v;
}

#define a_sc a_sc
static inline int a_sc(volatile int *p, int v)
{
    int rv;
    __asm__ volatile("stlxr %w0, %w2, [%3]" : "=&r"(rv), "=m"(*p) : "r"(v), "r"(p));
    return rv == 0;
}

#define a_sc_p a_sc_p
static inline int a_sc_p(void *volatile *p, void *v)
{
    int rv;
    __asm__ volatile("stlxr %w0, %2, [%3]" : "=&r"(rv), "=m"(*p) : "r"(v), "r"(p));
    return rv == 0;
}

#define a_cas a_cas
static inline int a_cas(volatile int *p, int e, int n)
{
    int v;
    do {
        v = a_ll(p);
        if (v != e)
        {
            a_barrier();
            break;
        }
    } while (!a_sc(p, n));
    return v;
}

#define a_cas_p a_cas_p
static inline void *a_cas_p(void *volatile *p, void *e, void *n)
{
    void *v;
    do {
        v = a_ll_p(p);
        if (v != e) {
            a_barrier();
            break;
        }
    } while (!a_sc_p(p, n));
    return v;
}

#define a_clz a_clz
static inline int a_clz(size_t x)
{
    __asm__("clz %0, %1" : "=r"(x) : "r"(x));
    return x;
}

#define a_ctz a_ctz
static inline int a_ctz(size_t x)
{
    __asm__("rbit %0, %1; clz %0, %0" : "=r"(x) : "r"(x));
    return x;
}

static inline _Noreturn void a_crash(void)
{
    __asm__("udf 0");
    __builtin_unreachable();
}
