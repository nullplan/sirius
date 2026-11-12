#define __SYSCALL_LL_E(x) (x), (x) >> 32
#define __SYSCALL_LL_O(x) __SYSCALL_LL_E(x)
