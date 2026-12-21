#include "lock.h"
#include "futex.h"
#include "cpu.h"
#include <limits.h>

hidden void __lock(struct lock *l)
{
    if (!a_cas(&l->lock, 0, INT_MIN + 1)) return;
    int v = l->lock;
    for (;;)
    {
        int n = a_cas(&l->lock, v, v + 1);
        if (n == v)
            break;
        v = n;
    }
    for (;;) {
        if (v < 0) {
            __futex_wait(&l->lock, v, 1);
            v -= INT_MIN + 1;
        }
        int n = a_cas(&l->lock, v, v + INT_MIN);
        if (n == v) return;
        v = n;
    }
}

hidden void __unlock(struct lock *l)
{
    int v = l->lock;
    for (;;) {
        int n = a_cas(&l->lock, v, v - (INT_MIN + 1));
        if (n == v) break;
        v = n;
    }
    if (v > INT_MIN + 1)
        __futex_wake(&l->lock, 1, 1);
}


