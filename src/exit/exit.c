#include <stdlib.h>
#include <stdio.h>
#include "libc.h"

static void dummy(void) {}
weak_alias(__stdio_exit, dummy);

_Noreturn void exit(int code)
{
    __run_destructors();
    __stdio_exit();
    _Exit(code);
}
