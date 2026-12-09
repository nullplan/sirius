#ifndef __POLL_H
#define __POLL_H

#include <signal.h>
#include <sirius/types/struct_timespec.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

#define POLLIN          0x0001
#define POLLPRI         0x0002
#define POLLOUT         0x0004
#define POLLERR         0x0008
#define POLLHUP         0x0010
#define POLLNVAL        0x0020
#define POLLRDNORM      0x0040
#define POLLRDBAND      0x0080
#define POLLWRNORM      0x0100
#define POLLWRBAND      0x0200
#define POLLMSG         0x0400
#define POLLREMOVE      0x1000
#define POLLRDHUP       0x2000
#define POLLFREE        0x4000
#define POLL_BUSY_LOOP  0x8000

struct pollfd {
    int fd;
    short events;
    short revents;
};

typedef unsigned nfds_t;

int poll(struct pollfd *, nfds_t, int);
int ppoll(struct pollfd *, nfds_t, const struct timespec *__restrict, const struct sigset_t *__restrict);

#ifdef __cplusplus
}
#endif
#endif
