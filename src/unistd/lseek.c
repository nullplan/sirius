#include <unistd.h>
#include "syscall.h"

hidden off_t __lseek(int fd, off_t off, int whence)
{
#ifdef SYS__llseek
}
weak_alias(lseek, __lseek);
