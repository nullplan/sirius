#ifndef SYSCALL_H
#define SYSCALL_H

#include "features.h"
#include <bits/syscalls.h>
/* early_syscall is self-contained. It doesn't need anything initialized, and it returns -ve */
extern hidden long __early_syscall(long, long, long, long, long, long, long);

#define __SYSCALL_NARGS2(nr, a, b, c, d, e, f, n, ...) n
#define __SYSCALL_NARGS(...) __SYSCALL_NARGS2(__VA_ARGS__, 6, 5, 4, 3, 2, 1, 0, )
#define __SYSCALL_CONCAT2(a, b) a##b
#define __SYSCALL_CONCAT(a, b) __SYSCALL_CONCAT2(a, b)
#define early_syscall(...) __SYSCALL_CONCAT(early_syscall, __SYSCALL_NARGS(__VA_ARGS__))(__VA_ARGS__)

#define early_syscall0(nr) __early_syscall(0, 0, 0, 0, 0, 0, nr)
#define early_syscall1(nr, a) __early_syscall((long)(a), 0, 0, 0, 0, 0, nr)
#define early_syscall2(nr, a, b) __early_syscall((long)(a), (long)(b), 0, 0, 0, 0, nr)
#define early_syscall3(nr, a, b, c) __early_syscall((long)(a), (long)(b), (long)(c), 0, 0, 0, nr)
#define early_syscall4(nr, a, b, c, d) __early_syscall((long)(a), (long)(b), (long)(c), (long)(d), 0, 0, nr)
#define early_syscall5(nr, a, b, c, d, e) __early_syscall((long)(a), (long)(b), (long)(c), (long)(d), (long)(e), 0, nr)
#define early_syscall6(nr, a, b, c, d, e, f) __early_syscall((long)(a), (long)(b), (long)(c), (long)(d), (long)(e), (long)(f), nr)

extern hidden long __syscall0(long);
extern hidden long __syscall1(long, long);
extern hidden long __syscall2(long, long, long);
extern hidden long __syscall3(long, long, long, long);
extern hidden long __syscall4(long, long, long, long, long);
extern hidden long __syscall5(long, long, long, long, long, long);
extern hidden long __syscall6(long, long, long, long, long, long, long);
extern hidden long __syscall_ret(long);
extern hidden long __set_errno(long);

#define syscall(...) __SYSCALL_CONCAT(syscall, __SYSCALL_NARGS(__VA_ARGS__))(__VA_ARGS__)
#define syscall0(nr) __syscall0(nr)
#define syscall1(nr, a) __syscall1((long)(a), nr)
#define syscall2(nr, a, b) __syscall2((long)(a), (long)(b), nr)
#define syscall3(nr, a, b, c) __syscall3((long)(a), (long)(b), (long)(c), nr)
#define syscall4(nr, a, b, c, d) __syscall4((long)(a), (long)(b), (long)(c), (long)(d), nr)
#define syscall5(nr, a, b, c, d, e) __syscall5((long)(a), (long)(b), (long)(c), (long)(d), (long)(e), nr)
#define syscall6(nr, a, b, c, d, e, f) __syscall6((long)(a), (long)(b), (long)(c), (long)(d), (long)(e), (long)(f), nr)
#endif
