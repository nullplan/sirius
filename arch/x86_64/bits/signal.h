#define SA_RESTORER 0x04000000
#define MINSIGSTKSZ     2048
#define SIGSTKSZ        8192
#ifdef _GNU_SOURCE
typedef struct {
    unsigned long long r8, r9, r10, r11, r12, r13, r14, r15, di, si, bp, bx, dx, ax, cx;
    unsigned long long sp, ip, flags;
    unsigned short cs, gs, fs, ss;
    unsigned long long err, trapno, oldmask, cr2, fpstate, reserved1[8];
} mcontext_t;
#else
typedef struct {
    unsigned long long __content[32];
} mcontext_t;
#endif
typedef struct __ucontext {
    unsigned long uc_flags;
    struct __ucontext *uc_link;
    stack_t uc_stack;
    mcontext_t uc_mcontext;
    sigset_t uc_sigmask;
} ucontext_t;

#include <sirius/siginfo-64.h>
