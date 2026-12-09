#ifndef __DEVCTL_H
#define __DEVCTL_H
#include <sirius/types/size_t.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C"
#endif
int posix_devctl(int, int, void *__restrict, size_t, int *__restrict);

#endif
