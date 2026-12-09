#ifndef __SYS_SELECT_H
#define __SYS_SELECT_H

#include <sirius/types/struct_timeval.h>
#include <sirius/types/struct_timespec.h>
#include <sirius/types/size_t.h>
#include <sirius/features.h>
#include <signal.h>
#include <bits/wordsize.h>

#ifdef __cplusplus
extern "C" {
#endif
#define FD_SETSIZE  1024
typedef struct {
    unsigned long __bits[FD_SETSIZE / __WORDSIZE];
} fd_set;

#define FD_SET(fd, set) ((void)((set)->__bits[(fd) / __WORDSIZE] |= (1ul << ((fd) % __WORDSIZE))))
#define FD_CLR(fd, set) ((void)((set)->__bits[(fd) / __WORDSIZE] &=~(1ul << ((fd) % __WORDSIZE))))
#define FD_ISSET(fd, set) ((int)(((set)->__bits[(fd) / __WORDSIZE] >> ((fd) % __WORDSIZE)) & 1))
static inline void __fd_zero(fd_set *fds)
{
    extern void *memset(const void *, int, size_t);
    memset(fds, 0, sizeof *fds);
}
#define FD_ZERO(set) __fd_zero(set)

int pselect(int, fd_set *__restrict, fd_set *__restrict, fd_set *__restrict, const struct timespec *__restrict, const sigset_t *__restrict);
int select(int, fd_set *__restrict, fd_set *__restrict, fd_set *__restrict, struct timeval *__restrict);
#ifdef __cplusplus
}
#endif
#endif
