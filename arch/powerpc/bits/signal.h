#define SA_RESTORER 0x04000000
#define MINSIGSTKSZ 2048
#define SIGSTKSZ    8192
#ifdef _GNU_SOURCE
typedef struct {
    unsigned long _unused[4];
    int signal;
    unsigned long handler;
    unsigned long oldmask;
    unsigned long _pad;
    unsigned long mc_gregs[48];
    double mc_fregs[33];
    unsigned long mc_pad[2];
    _Alignas(16) struct {
        unsigned u[4];
    } mc_vregs[33];
} mcontext_t;
#else
typedef struct {
    _Alignas(16) unsigned long __content[256];
} mcontext_t;
#endif
typedef struct __ucontext {
    unsigned long uc_flags;
    struct __ucontext *uc_link;
    stack_t uc_stack;
    long __pad[8];
    sigset_t uc_sigmask;
    long __pad2[3];
    mcontext_t uc_mcontext;
} ucontext_t;
#include <sirius/siginfo-32.h>
