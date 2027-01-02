#include <assert.h>
#include <string.h>
#include <sys/uio.h>
#include "cpu.h"
#include "syscall.h"

static char *fmt_d(char *z, unsigned x)
{
    do *--z = '0' + x % 10;
    while (x /= 10);
    return z;
}
/* if we get here, something failed internally.
 * I cannot trust anything anymore, so I will only write the error message in a single writev call and then crash.
 */
hidden _Noreturn void __libc_assert_fail(const char *cond, const char *func, const char *file, int line)
{
    char linebuf[10];
    struct iovec iov[] = {
        {(void *)file, strlen(file)},
        {":", 1},
        {0},
        {": In function `", 15},
        {(void *)func, strlen(func)},
        {"': Internal assertion `", 14},
        {(void *)cond, strlen(cond)},
        {"' failed.\n", 10},
    };
    if (line >= 0) {
        char *z = linebuf + sizeof linebuf;
        char *a = fmt_d(z, line);
        iov[2].iov_base = a;
        iov[2].iov_len = z - a;
        syscall(SYS_writev, 2, iov, 8);
    }
    a_crash();
    for (;;);
}
