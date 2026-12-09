/* no SA_RESTORER - all supported kernels have their own sig trampoline */
#define MINSIGSTKSZ 8192
#define SIGSTKSZ    32768
#ifdef _GNU_SOURCE
typedef struct {
    unsigned long _unused[4];
    int signal;
    int _pad0;
    unsigned long handler;
    unsigned long oldmask;
    long _pad1;
    unsigned long gp_regs[48];
    double fp_regs[33];
    struct {
        _Alignas(16) unsigned u[4];
    } (*v_regs)[34];
    long vmx_reserve[101];
} mcontext_t;
#else
typedef struct {
    _Alignas(16) unsigned char __content[1528];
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
