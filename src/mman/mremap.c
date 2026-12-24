#define _GNU_SOURCE
#include <sys/mman.h>
#include <stdarg.h>

void *mremap(void *oldaddr, size_t oldlen, size_t newlen, int flags, ...)
{
    void *newaddr = 0;
    if (flags & MREMAP_FIXED)
    {
        va_list ap;
        va_start(ap, flags);
        newaddr = va_arg(ap, void *);
        va_end(ap);
    }
    return __mremap(oldaddr, oldlen, newlen, flags, newaddr);

}
