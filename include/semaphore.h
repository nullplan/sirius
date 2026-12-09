#ifndef __SEMAPHORE_H
#define __SEMAPHORE_H
#include <sirius/types/struct_timespec.h>
#include <sirius/types/clockid_t.h>
#include <sirius/features.h>
#include <fcntl.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    int __cnt;
    int __flg;
} sem_t;

#define SEM_FAILED ((sem_t *)-1)

int    sem_clockwait(sem_t *__restrict, clockid_t, const struct timespec *__restrict);
int    sem_close(sem_t *);
int    sem_destroy(sem_t *);
int    sem_getvalue(sem_t *__restrict, int *__restrict);
int    sem_init(sem_t *, int, unsigned);
sem_t *sem_open(const char *, int, ...);
int    sem_post(sem_t *);
int    sem_timedwait(sem_t *__restrict, const struct timespec *__restrict);
int    sem_trywait(sem_t *);
int    sem_unlink(const char *);
int    sem_wait(sem_t *);

#ifdef __cplusplus
}
#endif
#endif
