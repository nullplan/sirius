#ifndef LOCK_H
#define LOCK_H

#include <features.h>

struct lock {
    volatile int lock;
};

hidden void __lock(struct lock *);
hidden void __unlock(struct lock *);

#endif
