#ifndef __SIRIUS_TYPES_STRUCT_IOVEC_H
#define __SIRIUS_TYPES_STRUCT_IOVEC_H
#include <sirius/types/size_t.h>
struct iovec {
    void *iov_base;
    size_t iov_len;
};
#endif
