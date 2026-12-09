#ifndef __SYS_MSG_H
#define __SYS_MSG_H

#include <sys/ipc.h>
#include <sirius/types/time_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>
#include <sirius/types/pid_t.h>
#include <sirius/features.h>

typedef unsigned long msgqnum_t;
typedef unsigned long msglen_t;

#include <bits/msgid.h>

#define MSG_STAT    11
#define MSG_INFO    12
#define MSG_STAT_ANY    13

#define MSG_NOERROR 0x1000
#define MSG_EXCEPT  0x2000
#define MSG_COPY    0x4000

#ifdef _GNU_SOURCE
struct msginfo {
    int msgpool, msgmap, msgmax, msgmnb, msgssz, msgtql;
    unsigned short msgseq;
};
#endif
#ifdef __cplusplus
extern "C" {
#endif

int msgctl(int, int, struct msqid_ds *);
int msgget(key_t, int);
ssize_t msgrcv(int, void *, size_t, long, int);
int msgsnd(int, const void *, size_t, int);

#ifdef __cplusplus
}
#endif
#endif
