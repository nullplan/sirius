#include <stdlib.h>
#include "syscall.h"

_Noreturn void _Exit(int code)
{
    early_syscall(SYS_exit_group, code);
    for (;;)
        early_syscall(SYS_exit, code);
}
