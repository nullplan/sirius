#ifndef __SYS_UIO_H
#define __SYS_UIO_H

#include <sirius/types/struct_iovec.h>
#include <sirius/types/ssize_t.h>

#ifdef __cplusplus
extern "C" {
#endif

ssize_t readv(int, const struct iovec *, int);
ssize_t writev(int, const struct iovec *, int);

#ifdef __cplusplus
}
#endif
#endif
