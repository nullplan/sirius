#include <stdlib.h>
#include "libc.h"

_Noreturn void exit(int code)
{
    __run_destructors();
    _Exit(code);
}
