#include <sys/auxv.h>
#include "libc.h"
#include <stddef.h>

extern hidden const size_t *__auxv;
hidden unsigned long __getauxval(unsigned long t)
{
    for (const size_t *p = __auxv; *p; p += 2)
        if (p[0] == t)
            return p[1];
    return 0;
}
weak_alias(getauxval, __getauxval);
