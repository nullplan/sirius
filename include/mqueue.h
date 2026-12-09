#ifndef __MQUEUE_H
#define __MQUEUE_H

#include <sirius/types/struct_timespec.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>
#include <sirius/features.h>
#include <fcntl.h>

#ifdef __cplusplus
extern "C" {
#endif
struct sigevent;
typedef int mqd_t;

struct mq_attr {
    long mq_flags;     
    long mq_maxmsg;    
    long mq_msgsize;   
    long mq_curmsgs;   
    long __reserved[4];
};

int      mq_close(mqd_t);
int      mq_getattr(mqd_t, struct mq_attr *);
int      mq_notify(mqd_t, const struct sigevent *);
mqd_t    mq_open(const char *, int, ...);
ssize_t  mq_receive(mqd_t, char *, size_t, unsigned *);
int      mq_send(mqd_t, const char *, size_t, unsigned);
int      mq_setattr(mqd_t, const struct mq_attr *__restrict, struct mq_attr *__restrict);
ssize_t  mq_timedreceive(mqd_t, char *__restrict, size_t, unsigned *__restrict, const struct timespec *__restrict);
int      mq_timedsend(mqd_t, const char *, size_t, unsigned, const struct timespec *);
int      mq_unlink(const char *);

#ifdef __cplusplus
}
#endif
#endif
