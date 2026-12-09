#define SA_RESTORER 0x04000000
#define MINSIGSTKSZ     2048
#define SIGSTKSZ        8192
#ifdef _GNU_SOURCE
typedef struct {
    unsigned short gs, __gsh;
    unsigned short fs, __fsh;
    unsigned short es, __esh;
    unsigned short ds, __dsh;
    unsigned di, si, bp, sp, bx, dx, cx, ax, trapno, err, ip;
    unsigned short cs, __csh;
    unsigned flags, sp_at_signal;
    unsigned short ss, __ssh;
    unsigned fpstate, oldmask, cr2;
} mcontext_t;
#else
typedef struct {
    unsigned __content[22];
} mcontext_t;
#endif
typedef struct __ucontext {
    unsigned long uc_flags;
    struct __ucontext *uc_link;
    stack_t uc_stack;
    mcontext_t uc_mcontext;
    sigset_t uc_sigmask;
} ucontext_t;
#include <sirius/siginfo-32.h>
