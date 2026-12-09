#ifndef __SYS_SHM_H
#define __SYS_SHM_H

#include <sys/ipc.h>
#include <sirius/types/time_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/pid_t.h>
#include <bits/shmid.h>

#define SHM_FAILED ((void *)-1)
typedef unsigned long shmatt_t;


#ifdef __cplusplus
extern "C" {
#endif

void *shmat(int, const void *, int);
int shmctl(int, int, struct shmid_ds *);
int shmdt(const void *);
int shmget(key_t, size_t, int);

#ifdef __cplusplus
}
#endif
#endif
