#ifndef __SIRIUS_SIGINFO_64_H
#define __SIRIUS_SIGINFO_64_H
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
 * 12
 * 13
 * 14
 * 15
 * 16   \           \               \           \           \
 * 17   | si_pid    | si_tid        | si_addr   | si_band   | si_call_addr
 * 18   |           |               |           |           |
 * 19   /           /               |           |           |
 * 20   \           \               |           |           |
 * 21   | si_uid    | si_overrun    |           |           |
 * 22   |           |               |           |           |
 * 23   /           /               /           /           /
 * 24   \           \               \               \               \               \           \
 * 25   | si_value  | si_status     | si_trapno     / si_addr_lsb   | si_perf_data  | si_fd     | si_syscall
 * 26   |           |               |                               |               |           |
 * 27   |           /               /                               |               /           /
 * 28   |                                                           |               \
 * 29   |                                                           |               | si_arch
 * 30   |                                                           |               |
 * 31   /                                                           /               /
 * 32   \                   \               \           \           \
 * 33   | si_sys_private    | si_utime      | si_lower  | si_pkey   | si_perf_type
 * 34   |                   |               |           |           |
 * 35   /                   |               |           /           /
 * 36                       |               |           \
 * 37                       |               |           | si_perf_flags
 * 38                       |               |           |
 * 39                       /               /           /
 * 40   \           \
 * 41   | si_stime  | si_upper
 * 42   |           |
 * 43   |           |
 * 44   |           |
 * 45   |           |
 * 46   |           |
 * 47   /           /
 * 48-127 padding
 */
typedef struct {
    int si_signo;
    int si_errno;
    int si_code;
    union {
        int _i[2];
        long _l;
        void *_p;
    } _u1;
    union {
        union sigval _v;
        int _i[2];
        short _s;
        unsigned long _ul;
        unsigned _u[2];
    } _u2;
    union {
        int _i;
        long _l;
        void *_p;
        unsigned _u[2];
    } _u3;
    union {
        long _l;
        void *_p;
    } _u4;
    char _pad[80];
} siginfo_t;

#define si_pid _u1._i[0]
#define si_uid _u1._i[1]
#define si_tid _u1._i[0]
#define si_overrun _u1._i[1]
#define si_addr _u1._p
#define si_band _u1._l
#define si_call_addr _u1._p
#define si_value _u2._v
#define si_status _u2._i[0]
#define si_trapno _u2._i[0]
#define si_addr_lsb _u2._s
#define si_fd _u2._i[0]
#define si_arch _u2._u[1]
#define si_syscall _u2._i[0]
#define si_perf_data _u2._ul
#define si_sys_private _u3._i
#define si_utime _u3._l
#define si_lower _u3._p
#define si_pkey _u3._u[0]
#define si_perf_type _u3._u[0]
#define si_perf_flags _u3._u[1]
#define si_stime _u4._l
#define si_upper _u4._p

#endif
