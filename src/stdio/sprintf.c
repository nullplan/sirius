#include <stdio.h>
#include <stdarg.h>

int sprintf(char *restrict dst, const char *restrict fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int rv = vsprintf(dst, fmt, ap);
    va_end(ap);
    return rv;
}
