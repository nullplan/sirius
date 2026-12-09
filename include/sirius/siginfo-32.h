#ifndef __SIRIUS_SIGINFO_32_H
#define __SIRIUS_SIGINFO_32_H
/* siginfo_t layout:
 * 0    \
 * 1    | si_signo
 * 2    |
 * 3    /
 * 4    \
 * 5    | si_errno
 * 6    |
 * 7    /
 * 8    \
 * 9    | si_code
 * 10   |
 * 11   /
 * 12   \           \                   \           \           \                   \
 * 13   | si_pid    | si_tid            | si_addr   | si_band   | si_call_addr      | si_perf_data
 * 14   |           |                   |           |           |                   |
 * 15   /           /                   /           /           /                   /
 * 16   \           \                   \               \               \           \           \       \               \
 * 17   | si_uid    | si_overrun        | si_trapno     / si_addr_lsb   | si_lower  | si_pkey   | si_fd | si_syscall    | si_perf_type
 * 18   |           |                   |                               |           |           |       |               |
 * 19   /           /                   /                               /           /           /       /               /
 * 20   \           \                   \           \           \
 * 21   | si_value  | si_status         | si_upper  | si_arch   | si_perf_flags
 * 22   |           |                   |           |           |
 * 23   /           /                   /           /           /
 * 24   \                   \
 * 25   | si_sys_private    | si_utime
 * 26   |                   |
 * 27   /                   /
 * 28   \
 * 29   | si_stime
 * 30   |
 * 31   /
 * 32-127 padding
 */
typedef struct {
    int si_signo;
    int si_errno;
    int si_code;
    union {
        int _i;
        long _l;
        void *_p;
        unsigned _u;
    } u1;
    union {
        int _i;
        short _s;
        void *p;
        unsigned _u;
    } _u2;
    union {
        int _i;
        void *_p;
        union sigval _v;
        unsigned _u;
    } _u3;
    union {
        int _i;
        long _l;
    } _u4;
    long si_stime;
    char _pad[96];
} siginfo_t;

#define si_pid _u1._i
#define si_tid _u1._i
#define si_addr _u1._p
#define si_call_addr _u1._p
#define si_band _u1._l
#define si_perf_data _u1._u
#define si_uid _u2._i
#define si_overrun _u2._i
#define si_trapno _u2._i
#define si_addr_lsb _u2._s
#define si_lower _u2._p
#define si_pkey _u2._u
#define si_perf_type _u2._u
#define si_fd _u2._i
#define si_syscall _u2._i
#define si_value _u3._v
#define si_status _u3._i
#define si_upper _u3._p
#define si_arch _u3._u
#define si_perf_flags _u3._u
#define si_sys_private _u4._i
#define si_utime _u4._l

#endif
