#ifdef __ARMEB__
#define __SYSCALL_LL_E(x) (x) >> 32, (x)
#else
#define __SYSCALL_LL_E(x) (x), (x) >> 32
#endif
#define __SYSCALL_LL_O(x) __SYSCALL_LL_E(x)
