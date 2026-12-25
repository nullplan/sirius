#include <stdio.h>
#include "cpu.h"
#include "futex.h"
#include <pthread.h>

hidden int __flockfile(FILE *f)
{
    if (f->lock == -1) return 0;
    int tid = __pthread_self()->tid;
    if (f->lock == tid) return 0;
    for (;;)
    {
        int n = a_cas(&f->lock, 0, tid);
        if (!n) return 1;
        __futex_wait(&f->lock, n, 1);
    }
}

hidden void __funlockfile(FILE *f)
{
    f->lock = 0;
    a_barrier();
    __futex_wake(&f->lock, 1, 1);
}
