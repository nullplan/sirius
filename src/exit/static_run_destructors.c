#include "libc.h"
#include <stdint.h>
#include <stddef.h>

extern void (*const __fini_array_start[])(void) __attribute__((weak));
extern void (*const __fini_array_end[])(void) __attribute__((weak));

static void static_run_destructors(void)
{
    size_t n = ((uintptr_t)__fini_array_end - (uintptr_t)__fini_array_start)/sizeof (void (*)(void));
    for (void (*const *i)(void) = __fini_array_start + n; i-- > __fini_array_start;)
        (*i)();
}
weak_alias(__run_destructors, static_run_destructors);
