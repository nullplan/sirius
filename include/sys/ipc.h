#ifndef __SYS_IPC_H
#define __SYS_IPC_H

#include <sirius/types/key_t.h>
#include <sirius/types/uid_t.h>
#include <sirius/types/gid_t.h>
#include <sirius/types/mode_t.h>
#include <sirius/features.h>

struct ipc_perm {
    key_t __NSG(key);
    uid_t uid;
    gid_t gid;
    uid_t cuid;
    gid_t cgid;
    mode_t mode;
    unsigned short : 32 - 8 * sizeof (mode_t);
    unsigned short __NSG(seq);
    unsigned short __pad2;
    unsigned long __unused[2];
};

#define IPC_PRIVATE 0
#define IPC_64      0x0100
#define IPC_CREAT   0x0200
#define IPC_EXCL    0x0400
#define IPC_NOWAIT  0x0800
#define IPC_DIPC    0x1000
#define IPC_OWN     0x2000

#define IPC_RMID    0
#define IPC_SET     1
#define IPC_STAT    2
#define IPC_INFO    3

#ifdef _GNU_SOURCE
#define SEMOP		 1
#define SEMGET		 2
#define SEMCTL		 3
#define SEMTIMEDOP	 4
#define MSGSND		11
#define MSGRCV		12
#define MSGGET		13
#define MSGCTL		14
#define SHMAT		21
#define SHMDT		22
#define SHMGET		23
#define SHMCTL		24
#endif

key_t ftok(const char *, int);
#endif
