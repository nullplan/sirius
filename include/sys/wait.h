#ifndef __SYS_WAIT_H
#define __SYS_WAIT_H

#include <sirius/features.h>
#include <sirius/types/id_t.h>
#include <signal.h>

/* Linux exit status definition:
 * It is a 16 bit integer. The low 7 bits are a signal number, then comes 1 core
 * dump bit, and then 8 bits exit status.
 *
 * If a process exits normally, the signal field is set 0 and the exit status field
 * is set to the low 8 bits of the exit() argument.
 * If a process is killed, the exit status field is set to 0 and the signal field
 * is set to the signal number.
 * If a process is stopped, the signal field is set to 0x7f and the exit status
 * field is set to the stop signal number.
 * If a process is continued, the exit status is set to 0xffff
 */

#ifdef __cplusplus
extern "C" {
#endif
#define WEXITSTATUS(s)  (((s) & 0xff00) >> 8)
#define WTERMSIG(s)     ((s) & 0x7f)
#define WCOREDUMP(s)    ((s) & 0x80)
#define WIFEXITED(s)    (((s) & 0x7f) == 0)
#define WIFSIGNALED(s)  ((s) - 1u < 0xff)
#define WIFSTOPPED(s)   (WTERMSIG(s) == 0x7f && WEXITSTATUS(s) - 1u < 0x7fu)
#define WSTOPSIG(s)     WEXITSTATUS(s)

#define WNOHANG         1
#define WUNTRACED       2
#define WEXITED         4
#define WNOWAIT         0x01000000
#define __WNOTHREAD     0x20000000
#define __WALL          0x40000000
#define __WCLONE        0x80000000

typedef enum {
    P_ALL,
    P_PID,
    P_PGID,
    P_PIDFD,
} idtype_t;

#ifdef _XOPEN_SOURCE
#define WCONTINUED      8
#define WIFCONTINUED(s) ((s) == 0xffff)
#endif

pid_t wait(int *);
int waitid(idtype_t, id_t, siginfo_t *, int);
pid_t waitpid(pid_t, int *, int);
#ifdef _GNU_SOURCE
#include <sys/resource.h>
pid_t wait3(int *, int, struct rusage *);
pid_t wait4(pid_t, int *, int, struct rusage *);
#endif
#ifdef __cplusplus
}
#endif
#endif
