#ifndef __SYS_SEM_H
#define __SYS_SEM_H

#include <sys/ipc.h>
#include <sirius/types/pid_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/time_t.h>

#define SEM_UNDO    0x1000
#define GETPID      11
#define GETVAL      12
#define GETALL      13
#define GETNCNT     14
#define GETZCNT     15
#define SETVAL      16
#define SETALL      17
#define SEM_STAT    18
#define SEM_INFO    19
#define SEM_STAT_ANY    20

#ifdef __cplusplus
extern "C" {
#endif

#include <bits/semid.h>

struct sembuf {
    unsigned short sem_num;
    short sem_op;
    short sem_flg;
};

int semctl(int, int, int, ...);
int semget(key_t, int, int);
int semop(int, struct sembuf *, size_t);

#ifdef __cplusplus
}
#endif
#endif
