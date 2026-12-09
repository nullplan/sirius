#ifndef __SIGNAL_H
#define __SIGNAL_H

#include <sirius/features.h>

typedef int sig_atomic_t;

#define SIG_DFL ((void (*)(int))0)
#define SIG_IGN ((void (*)(int))1)
#define SIG_ERR ((void (*)(int))-1)

#define SIGHUP           1
#define SIGINT           2
#define SIGQUIT          3
#define SIGILL           4
#define SIGTRAP          5
#define SIGABRT          6
#define SIGBUS           7
#define SIGFPE           8
#define SIGKILL          9
#define SIGUSR1         10
#define SIGSEGV         11
#define SIGUSR2         12
#define SIGPIPE         13
#define SIGALRM         14
#define SIGTERM         15
#define SIGSTKFLT       16
#define SIGCHLD         17
#define SIGCONT         18
#define SIGSTOP         19
#define SIGTSTP         20
#define SIGTTIN         21
#define SIGTTOU         22
#define SIGURG          23
#define SIGXCPU         24
#define SIGXFSZ         25
#define SIGVTALRM       26
#define SIGPROF         27
#define SIGWINCH        28
#define SIGPOLL         29
#define SIGPWR          30
#define SIGSYS          31
#define SIGRTMIN        35
#define SIGRTMAX        64
#define _NSIG           65

#ifdef __cplusplus
extern "C" {
#endif

void (*signal(int, void (*)(int)))(int);
int raise(int);

#ifdef _POSIX_C_SOURCE
#include <sirius/types/pthread_t.h>
#include <sirius/types/pthread_attr_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/uid_t.h>
#include <sirius/types/pid_t.h>
#include <sirius/types/struct_timespec.h>

typedef struct {
    long __ss[128/sizeof (long)];
} sigset_t;

union sigval {
    int sival_int;
    void *sival_ptr;
};

#define SIGEV_SIGNAL    0
#define SIGEV_NONE      1
#define SIGEV_THREAD    2
#define SIGEV_THREAD_ID 4

struct sigevent {
    union sigval sigev_value;
    int sigev_signo;
    int sigev_notify;
    union {
        char _pad[56 - sizeof (void *)];
        int _tid;
        struct {
            void (*_fn)(union sigval);
            pthread_attr_t *_attr;
        } _thr;
    } _u;
};

typedef struct {
    void *ss_sp;
    int ss_flags;
    size_t ss_size;
} stack_t;

#define sigev_notify_function _u._thr._fn
#define sigev_notify_attributes _u._thr._attr
#define sigev_notify_thread_id _u._tid

#include <bits/signal.h>
#define SIG2STR_MAX 20
struct sigaction {
    union {
        void (*_h)(int);
        void (*_act)(int, siginfo_t *, void *);
    } _u;
    sigset_t sa_mask;
    int sa_flags;
};

#define sa_handler _u._h
#define sa_sigaction _u._act

#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2

#define SA_NOCLDSTOP    0x00000001
#define SA_NOCLDWAIT    0x00000002
#define SA_SIGINFO      0x00000004
#define SA_UNSUPPORTED  0x00000400
#define SA_EXPOSE_TAGBITS       0x00000800
#define SA_ONSTACK      0x08000000
#define SA_RESTART      0x10000000
#define SA_NODEFER      0x40000000
#define SA_RESETHAND    0x80000000

#define SA_NOMASK       SA_NODEFER
#define SA_ONESHOT      SA_RESETHAND

#define SS_ONSTACK      1
#define SS_DISABLE      2

#define SI_USER         0
#define SI_KERNEL       0x80
#define SI_QUEUE        -1
#define SI_TIMER        -2
#define SI_MESGQ        -3
#define SI_ASYNCIO      -4
#define SI_SIGIO        -5
#define SI_TKILL        -6
#define SI_DETHREAD     -7
#define SI_ASYNCNL      -60
#define SI_FROMUSER(siptr)      ((siptr)->si_code <= 0)
#define SI_FROMKERNEL(siptr)    ((siptr)->si_code > 0)

#define ILL_ILLOPC      1
#define ILL_ILLOPN      2
#define ILL_ILLADR      3
#define ILL_ILLTRP      4
#define ILL_PRVOPC      5
#define ILL_PRVREG      6
#define ILL_COPROC      7
#define ILL_BADSTK      8
#define ILL_BADIADDR    9
#define __ILL_BREAK     10
#define __ILL_BNDMOD    11

#define FPE_INTDIV      1
#define FPE_INTOVF      2
#define FPE_FLTDIV      3
#define FPE_FLTOVF      4
#define FPE_FLTUND      5
#define FPE_FLTRES      6
#define FPE_FLTINV      7
#define FPE_FLTSUB      8
#define __FPE_DECOVF    9
#define __FPE_DECDIV    10
#define __FPE_DECERR    11
#define __FPE_INVASC    12
#define __FPE_INVDEC    13
#define FPE_FLTUNK      14
#define FPE_CONDTRAP    15

#define SEGV_MAPERR     1
#define SEGV_ACCERR     2
#define SEGV_BNDERR     3
#define SEGV_PKUERR     4
#define SEGV_ACCADI     5
#define SEGV_ADIDERR    6
#define SEGV_ADIPERR    7
#define SEGV_MTEAERR    8
#define SEGV_MTESERR    9
#define SEGV_CPERR      10

#define BUS_ADRALN      1
#define BUS_ADRERR      2
#define BUS_OBJERR      3
#define BUS_MCEERR_AR   4
#define BUS_MCEERR_AO   5

#define TRAP_BRKPT      1
#define TRAP_TRACE      2
#define TRAP_BRANCH     3
#define TRAP_HWBKPT     4
#define TRAP_UNK        5
#define TRAP_PERF       6

#define TRAP_PERF_FLAG_ASYNC (1u << 0)

#define CLD_EXITED      1
#define CLD_KILLED      2
#define CLD_DUMPED      3
#define CLD_TRAPPED     4
#define CLD_STOPPED     5
#define CLD_CONTINUED   6

#define POLL_IN         1
#define POLL_OUT        2
#define POLL_MSG        3
#define POLL_ERR        4
#define POLL_PRI        5
#define POLL_HUP        6

#define SYS_SECCOMP     1
#define SYS_USER_DISPATCH 2

#define EMT_TAGOVF      1

int    kill(pid_t, int);
void   psiginfo(const siginfo_t *, const char *);
void   psignal(int, const char *);
int    pthread_kill(pthread_t, int);
int    pthread_sigmask(int, const sigset_t *__restrict, sigset_t *__restrict);
int    sig2str(int, char *);
int    sigaction(int, const struct sigaction *__restrict, struct sigaction *__restrict);
int    sigaddset(sigset_t *, int);
int    sigdelset(sigset_t *, int);
int    sigemptyset(sigset_t *);
int    sigfillset(sigset_t *);
int    sigismember(const sigset_t *, int);
int    sigpending(sigset_t *);
int    sigprocmask(int, const sigset_t *__restrict, sigset_t *__restrict);
int    sigqueue(pid_t, int, union sigval);
int    sigsuspend(const sigset_t *);
int    sigtimedwait(const sigset_t *__restrict, siginfo_t *__restrict, const struct timespec *__restrict);
int    sigwait(const sigset_t *__restrict, int *__restrict);
int    sigwaitinfo(const sigset_t *__restrict, siginfo_t *__restrict);
int    str2sig(const char *__restrict, int *__restrict);
#endif

#ifdef _XOPEN_SOURCE
int    killpg(pid_t, int);
int    sigaltstack(const stack_t *__restrict, stack_t *__restrict);
#endif

#ifdef __cplusplus
}
#endif
#endif
