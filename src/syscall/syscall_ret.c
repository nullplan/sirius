#include "syscall.h"

hidden long __syscall_ret(long rv)
{
    if (rv > -4096ul)
        return __set_errno(-rv);
    return rv;
}
