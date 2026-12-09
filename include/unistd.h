#ifndef __UNISTD_H
#define __UNISTD_H

#include <bits/wordsize.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>
#include <sirius/types/uid_t.h>
#include <sirius/types/gid_t.h>
#include <sirius/types/pid_t.h>
#include <sirius/types/off_t.h>
#include <stdint.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

#define _POSIX_VERSION 202405L
#define _POSIX2_VERSION 202405L
#define _XOPEN_VERSION 800

#define _POSIX_ADVISORY_INFO _POSIX_VERSION
#define _POSIX_ASYNCHRONOUS_IO _POSIX_VERSION
#define _POSIX_BARRIERS _POSIX_VERSION
#define _POSIX_CHOWN_RESTRICTED _POSIX_VERSION
#define _POSIX_CLOCK_SELECTION _POSIX_VERSION
#define _POSIX_CPUTIME _POSIX_VERSION
#define _POSIX_DEVICE_CONTROL _POSIX_VERSION
#define _POSIX_FSYNC _POSIX_VERSION
#define _POSIX_IPV6 _POSIX_VERSION
#define _POSIX_JOB_CONTROL _POSIX_VERSION
#define _POSIX_MAPPED_FILES _POSIX_VERSION
#define _POSIX_MEMLOCK _POSIX_VERSION
#define _POSIX_MEMLOCK_RANGE _POSIX_VERSION
#define _POSIX_MEMORY_PROTECTION _POSIX_VERSION
#define _POSIX_MESSAGE_PASSING _POSIX_VERSION
#define _POSIX_MONOTONIC_CLOCK _POSIX_VERSION
#define _POSIX_NO_TRUNC _POSIX_VERSION
#define _POSIX_RAW_SOCKETS _POSIX_VERSION
#define _POSIX_READER_WRITER_LOCKS _POSIX_VERSION
#define _POSIX_REALTIME_SIGNALS _POSIX_VERSION
#define _POSIX_REGEXP _POSIX_VERSION
#define _POSIX_SAVED_IDS _POSIX_VERSION
#define _POSIX_SEMAPHORES _POSIX_VERSION
#define _POSIX_SHARED_MEMORY_OBJECTS _POSIX_VERSION
#define _POSIX_SHELL _POSIX_VERSION
#define _POSIX_SPAWN _POSIX_VERSION
#define _POSIX_SPIN_LOCKS _POSIX_VERSION
#define _POSIX_THREAD_ATTR_STACKADDR _POSIX_VERSION
#define _POSIX_THREAD_ATTR_STACKSIZE _POSIX_VERSION
#define _POSIX_THREAD_CPUTIME _POSIX_VERSION
#define _POSIX_THREAD_PRIO_INHERIT _POSIX_VERSION
#define _POSIX_THREAD_PRIORITY_SCHEDULING _POSIX_VERSION
#define _POSIX_THREAD_PROCESS_SHARED _POSIX_VERSION
#define _POSIX_THREAD_ROBUST_PRIO_INHERIT _POSIX_VERSION
#define _POSIX_THREAD_SAFE_FUNCTIONS _POSIX_VERSION
#define _POSIX_THREADS _POSIX_VERSION
#define _POSIX_TIMEOUTS _POSIX_VERSION
#define _POSIX_TIMERS _POSIX_VERSION

#if __WORDSIZE == 32
#define _POSIX_V7_ILP32_OFFBIG _POSIX_VERSION
#define _POSIX_V8_ILP32_OFFBIG _POSIX_VERSION
#else
#define _POSIX_V7_LP64_OFF64 _POSIX_VERSION
#define _POSIX_V7_LPBIG_OFFBIG _POSIX_VERSION
#define _POSIX_V8_LP64_OFF64 _POSIX_VERSION
#define _POSIX_V8_LPBIG_OFFBIG _POSIX_VERSION
#endif

#define _POSIX2_C_BIND _POSIX_VERSION
#define _POSIX2_CHAR_TERM _POSIX_VERSION
#define _XOPEN_CRYPT _XOPEN_VERSION
#define _XOPEN_ENH_I18N _XOPEN_VERSION
#define _XOPEN_SHM _XOPEN_VERSION
#define _XOPEN_UNIX _XOPEN_VERSION

#define _POSIX_ASYNC_IO _POSIX_VERSION
#define _POSIX_FALLOC   _POSIX_VERSION
#define _POSIX_PRIO_IO (-1)
#define _POSIX_SYNC_IO (-1)

#include <sirius/null.h>
#include <fcntl.h>

#define F_OK    0
#define X_OK 1
#define W_OK 2
#define R_OK 4

#define _CS_PATH 0
#define _CS_POSIX_V8_ILP32_OFF32_CFLAGS 1
#define _CS_POSIX_V8_ILP32_OFF32_LDFLAGS 2
#define _CS_POSIX_V8_ILP32_OFF32_LIBS 3
#define _CS_POSIX_V8_ILP32_OFFBIG_CFLAGS 4
#define _CS_POSIX_V8_ILP32_OFFBIG_LDFLAGS 5
#define _CS_POSIX_V8_ILP32_OFFBIG_LIBS 6
#define _CS_POSIX_V8_LP64_OFF64_CFLAGS 7
#define _CS_POSIX_V8_LP64_OFF64_LDFLAGS 8
#define _CS_POSIX_V8_LP64_OFF64_LIBS 9
#define _CS_POSIX_V8_LPBIG_OFFBIG_CFLAGS 10
#define _CS_POSIX_V8_LPBIG_OFFBIG_LDFLAGS 11
#define _CS_POSIX_V8_LPBIG_OFFBIG_LIBS 12
#define _CS_POSIX_V8_THREADS_CFLAGS 13
#define _CS_POSIX_V8_THREADS_LDFLAGS 14
#define _CS_POSIX_V8_WIDTH_RESTRICTED_ENVS 15
#define _CS_V8_ENV 16

#define _CS_POSIX_V7_ILP32_OFF32_CFLAGS 17
#define _CS_POSIX_V7_ILP32_OFF32_LDFLAGS 18
#define _CS_POSIX_V7_ILP32_OFF32_LIBS 19
#define _CS_POSIX_V7_ILP32_OFFBIG_CFLAGS 20
#define _CS_POSIX_V7_ILP32_OFFBIG_LDFLAGS 21
#define _CS_POSIX_V7_ILP32_OFFBIG_LIBS 22
#define _CS_POSIX_V7_LP64_OFF64_CFLAGS 23
#define _CS_POSIX_V7_LP64_OFF64_LDFLAGS 24
#define _CS_POSIX_V7_LP64_OFF64_LIBS 25
#define _CS_POSIX_V7_LPBIG_OFFBIG_CFLAGS 26
#define _CS_POSIX_V7_LPBIG_OFFBIG_LDFLAGS 27
#define _CS_POSIX_V7_LPBIG_OFFBIG_LIBS 28
#define _CS_POSIX_V7_THREADS_CFLAGS 29
#define _CS_POSIX_V7_THREADS_LDFLAGS 30
#define _CS_POSIX_V7_WIDTH_RESTRICTED_ENVS 31
#define _CS_V7_ENV 32

#define SEEK_SET	0
#define SEEK_CUR	1
#define SEEK_END	2
#define SEEK_DATA	3
#define SEEK_HOLE	4

#define _PC_2_SYMLINKS 0
#define _PC_ALLOC_SIZE_MIN 1
#define _PC_ASYNC_IO 2
#define _PC_CHOWN_RESTRICTED 3
#define _PC_FALLOC 4
#define _PC_FILESIZEBITS 5
#define _PC_LINK_MAX 6
#define _PC_MAX_CANON 7
#define _PC_MAX_INPUT 8
#define _PC_NAME_MAX 9
#define _PC_NO_TRUNC 10
#define _PC_PATH_MAX 11
#define _PC_PIPE_BUF 12
#define _PC_PRIO_IO 13
#define _PC_REC_INCR_XFER_SIZE 14
#define _PC_REC_MAX_XFER_SIZE 15
#define _PC_REC_MIN_XFER_SIZE 16
#define _PC_REC_XFER_ALIGN 17
#define _PC_SYMLINK_MAX 18
#define _PC_SYNC_IO 19
#define _PC_TEXTDOMAIN_MAX 20
#define _PC_TIMESTAMP_RESOLUTION 21
#define _PC_VDISABLE 22

#define _SC_2_C_BIND 0
#define _SC_2_C_DEV 1
#define _SC_2_CHAR_TERM 2
#define _SC_2_FORT_RUN 3
#define _SC_2_LOCALEDEF 4
#define _SC_2_SW_DEV 5
#define _SC_2_UPE 6
#define _SC_2_VERSION 7
#define _SC_ADVISORY_INFO 8
#define _SC_AIO_LISTIO_MAX 9
#define _SC_AIO_MAX 10
#define _SC_AIO_PRIO_DELTA_MAX 11
#define _SC_ARG_MAX 12
#define _SC_ASYNCHRONOUS_IO 13
#define _SC_ATEXIT_MAX 14
#define _SC_BARRIERS 15
#define _SC_BC_BASE_MAX 16
#define _SC_BC_DIM_MAX 17
#define _SC_BC_SCALE_MAX 18
#define _SC_BC_STRING_MAX 19
#define _SC_CHILD_MAX 20
#define _SC_CLK_TCK 21
#define _SC_CLOCK_SELECTION 22
#define _SC_COLL_WEIGHTS_MAX 23
#define _SC_CPUTIME 24
#define _SC_DELAYTIMER_MAX 25
#define _SC_DEVICE_CONTROL 26
#define _SC_EXPR_NEST_MAX 27
#define _SC_FSYNC 28
#define _SC_GETGR_R_SIZE_MAX 29
#define _SC_GETPW_R_SIZE_MAX 30
#define _SC_HOST_NAME_MAX 31
#define _SC_IOV_MAX 32
#define _SC_IPV6 33
#define _SC_JOB_CONTROL 34
#define _SC_LINE_MAX 35
#define _SC_LOGIN_NAME_MAX 36
#define _SC_MAPPED_FILES 37
#define _SC_MEMLOCK 38
#define _SC_MEMLOCK_RANGE 39
#define _SC_MEMORY_PROTECTION 40
#define _SC_MESSAGE_PASSING 41
#define _SC_MONOTONIC_CLOCK 42
#define _SC_MQ_OPEN_MAX 43
#define _SC_MQ_PRIO_MAX 44
#define _SC_NGROUPS_MAX 45
#define _SC_NPROCESSORS_CONF 46
#define _SC_NPROCESSORS_ONLN 47
#define _SC_NSIG 48
#define _SC_OPEN_MAX 49
#define _SC_PAGE_SIZE 50
#define _SC_PAGESIZE 51
#define _SC_PRIORITIZED_IO 52
#define _SC_PRIORITY_SCHEDULING 53
#define _SC_RAW_SOCKETS 54
#define _SC_RE_DUP_MAX 55
#define _SC_READER_WRITER_LOCKS 56
#define _SC_REALTIME_SIGNALS 57
#define _SC_REGEXP 58
#define _SC_RTSIG_MAX 59
#define _SC_SAVED_IDS 60
#define _SC_SEM_NSEMS_MAX 61
#define _SC_SEM_VALUE_MAX 62
#define _SC_SEMAPHORES 63
#define _SC_SHARED_MEMORY_OBJECTS 64
#define _SC_SHELL 65
#define _SC_SIGQUEUE_MAX 66
#define _SC_SPAWN 67
#define _SC_SPIN_LOCKS 68
#define _SC_SPORADIC_SERVER 69
#define _SC_SS_REPL_MAX 70
#define _SC_STREAM_MAX 71
#define _SC_SYMLOOP_MAX 72
#define _SC_SYNCHRONIZED_IO 73
#define _SC_THREAD_ATTR_STACKADDR 74
#define _SC_THREAD_ATTR_STACKSIZE 75
#define _SC_THREAD_CPUTIME 76
#define _SC_THREAD_DESTRUCTOR_ITERATIONS 77
#define _SC_THREAD_KEYS_MAX 78
#define _SC_THREAD_PRIO_INHERIT 79
#define _SC_THREAD_PRIO_PROTECT 80
#define _SC_THREAD_PRIORITY_SCHEDULING 81
#define _SC_THREAD_PROCESS_SHARED 82
#define _SC_THREAD_ROBUST_PRIO_INHERIT 83
#define _SC_THREAD_ROBUST_PRIO_PROTECT 84
#define _SC_THREAD_SAFE_FUNCTIONS 85
#define _SC_THREAD_SPORADIC_SERVER 86
#define _SC_THREAD_STACK_MIN 87
#define _SC_THREAD_THREADS_MAX 88
#define _SC_THREADS 89
#define _SC_TIMEOUTS 90
#define _SC_TIMER_MAX 91
#define _SC_TIMERS 92
#define _SC_TTY_NAME_MAX 93
#define _SC_TYPED_MEMORY_OBJECTS 94
#define _SC_TZNAME_MAX 95
#define _SC_V8_ILP32_OFF32 96
#define _SC_V8_ILP32_OFFBIG 97
#define _SC_V8_LP64_OFF64 98
#define _SC_V8_LPBIG_OFFBIG 99
#define _SC_V7_ILP32_OFF32 100
#define _SC_V7_ILP32_OFFBIG 101
#define _SC_V7_LP64_OFF64 102
#define _SC_V7_LPBIG_OFFBIG 103
#define _SC_VERSION 104
#define _SC_XOPEN_CRYPT 105
#define _SC_XOPEN_ENH_I18N 106
#define _SC_XOPEN_REALTIME 107
#define _SC_XOPEN_REALTIME_THREADS 108
#define _SC_XOPEN_SHM 109
#define _SC_XOPEN_UNIX 110
#define _SC_XOPEN_UUCP 111
#define _SC_XOPEN_VERSION 112

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

#define _POSIX_VDISABLE 0
#define POSIX_CLOSE_RESTART 0

int          access(const char *, int);
unsigned     alarm(unsigned);
int          chdir(const char *);
int          chown(const char *, uid_t, gid_t);
int          close(int);
size_t       confstr(int, char *, size_t);
int          dup(int);


int          dup2(int, int);
int          dup3(int, int, int);
_Noreturn void
             _exit(int);
int          execl(const char *, const char *, ...);
int          execle(const char *, const char *, ...);
int          execlp(const char *, const char *, ...);
int          execv(const char *, char *const []);
int          execve(const char *, char *const [], char *const []);
int          execvp(const char *, char *const []);
int          faccessat(int, const char *, int, int);
int          fchdir(int);
int          fchown(int, uid_t, gid_t);
int          fchownat(int, const char *, uid_t, gid_t, int);
int          fdatasync(int);
int          fexecve(int, char *const [], char *const []);
pid_t        _Fork(void);
pid_t        fork(void);
long         fpathconf(int, int);
int          fsync(int);
int          ftruncate(int, off_t);
char        *getcwd(char *, size_t);
gid_t        getegid(void);
int          getentropy(void *, size_t);
uid_t        geteuid(void);
gid_t        getgid(void);
int          getgroups(int, gid_t []);
int          gethostname(char *, size_t);
char        *getlogin(void);
int          getlogin_r(char *, size_t);
int          getopt(int, char * const [], const char *);
pid_t        getpgid(pid_t);
pid_t        getpgrp(void);
pid_t        getpid(void);
pid_t        getppid(void);
pid_t        getsid(pid_t);
uid_t        getuid(void);
int          isatty(int);
int          lchown(const char *, uid_t, gid_t);
int          link(const char *, const char *);
int          linkat(int, const char *, int, const char *, int);
off_t        lseek(int, off_t, int);
long         pathconf(const char *, int);
int          pause(void);
int          pipe(int [2]);
int          pipe2(int [2], int);
int          posix_close(int, int);
ssize_t      pread(int, void *, size_t, off_t);
ssize_t      pwrite(int, const void *, size_t, off_t);
ssize_t      read(int, void *, size_t);
ssize_t      readlink(const char *__restrict, char *__restrict, size_t);
ssize_t      readlinkat(int, const char *__restrict, char *__restrict,
                 size_t);
int          rmdir(const char *);
int          setegid(gid_t);
int          seteuid(uid_t);
int          setgid(gid_t);


int          setpgid(pid_t, pid_t);
pid_t        setsid(void);
int          setuid(uid_t);
unsigned     sleep(unsigned);
int          symlink(const char *, const char *);
int          symlinkat(const char *, int, const char *);
long         sysconf(int);
pid_t        tcgetpgrp(int);
int          tcsetpgrp(int, pid_t);
int          truncate(const char *, off_t);
char        *ttyname(int);
int          ttyname_r(int, char *, size_t);
int          unlink(const char *);
int          unlinkat(int, const char *, int);
ssize_t      write(int, const void *, size_t);

extern char  *optarg;
extern int    opterr, optind, optopt;

#ifdef _XOPEN_SOURCE
#define F_LOCK 0
#define F_TEST 1
#define F_TLOCK 2
#define F_ULOCK 3

char        *crypt(const char *, const char *);
long         gethostid(void);
int          getresgid(gid_t *__restrict, gid_t *__restrict, gid_t *__restrict);
int          getresuid(uid_t *__restrict, uid_t *__restrict, uid_t *__restrict);
int          lockf(int, int, off_t);
int          nice(int);
int          setregid(gid_t, gid_t);
int          setresgid(gid_t, gid_t, gid_t);
int          setresuid(uid_t, uid_t, uid_t);
int          setreuid(uid_t, uid_t);
void         swab(const void *__restrict, void *__restrict, ssize_t);
void         sync(void);
#endif

#ifdef __cplusplus
}
#endif
#endif
