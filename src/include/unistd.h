#ifndef UNISTD_H
#define UNISTD_H

#include "../../include/unistd.h"
#include <features.h>

hidden off_t __lseek(int, off_t, int);
hidden int __openat(int, const char *, int, int);

#endif
