#define SA_RESTORER 0x04000000
#define MINSIGSTKSZ 5120
#define SIGSTKSZ    16384
#ifdef _GNU_SOURCE
typedef struct {
    unsigned long long fault_address;
    unsigned long long regs[31];
    unsigned long long sp, pc, pstate;
    unsigned long long __pad;
    _Alignas(16) unsigned char __reserved[4096];
} mcontext_t;
#else
typedef struct {
    _Alignas(16) unsigned char __content[4384];
} mcontext_t;
#endif
typedef struct __ucontext {
    unsigned long uc_flags;
    struct __ucontext *uc_link;
    stack_t uc_stack;
    sigset_t uc_sigmask;
    mcontext_t uc_mcontext;
} ucontext_t;
#include <sirius/siginfo-64.h>
