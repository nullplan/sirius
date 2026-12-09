#ifndef __AIO_H
#define __AIO_H

#include <sirius/types/off_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>
#include <sirius/types/struct_timespec.h>
#include <sirius/features.h>
#include <signal.h>


#ifdef __cplusplus
extern "C" {
#endif

struct aiocb {
    int aio_fildes;
    int aio_reqprio;
    off_t aio_offset;
    volatile void *aio_buf;
    size_t aio_nbytes;
    int aio_lio_opcode;
    struct sigevent aio_sigevent;
};

#define AIO_ALLDONE 1
#define AIO_CANCELED 2
#define AIO_NOTCANCELED 3

#define LIO_NOP 0
#define LIO_READ 1
#define LIO_WRITE 2

#define LIO_NOWAIT 0
#define LIO_WAIT 1

int aio_cancel(int, struct aiocb *);
int aio_error(const struct aiocb *);
int aio_fsync(int, struct aiocb *);
int aio_read(struct aiocb *);
ssize_t aio_return(struct aiocb *);
int aio_suspend(const struct aiocb *const [], int, const struct timespec *);
int aio_write(struct aiocb *);
int lio_listio(int, struct aiocb *__restrict const [__restrict], int, struct sigevent *__restrict);

#ifdef __cplusplus
}
#endif
#endif
