#include <stdio.h>
#include <stdint.h>
#include "libc.h"

int vsprintf(char *restrict dst, const char *restrict fmt, va_list ap)
{
    return vsnprintf(dst, MIN(~(uintptr_t)dst, PTRDIFF_MAX), fmt, ap);
}

