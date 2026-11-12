#ifdef _LITTLE_ENDIAN
#define __SYSCALL_LL_E(x) (x), (x) >> 32
#else
#define __SYSCALL_LL_E(x) (x) >> 32, (x)
#endif
#define __SYSCALL_LL_O(x) 0, __SYSCALL_LL_E(x)
#define ARCH_HAS_NEG_SYSRET 1
