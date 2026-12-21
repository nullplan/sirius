#ifndef FUTEX_H
#define FUTEX_H

#include <features.h>

#define FUTEX_WAIT  0
#define FUTEX_WAKE  1
#define FUTEX_PRIVATE_FLAG  128

hidden int __futex_wait(volatile int *, int, int);
hidden int __futex_wake(volatile int *, int, int);

#endif
