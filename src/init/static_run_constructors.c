#include "libc.h"
#include <stdint.h>
#include <stddef.h>

extern void (*const __init_array_start[])(void) __attribute__((weak));
extern void (*const __init_array_end[])(void) __attribute__((weak));
extern void (*const __preinit_array_start[])(void) __attribute__((weak));
extern void (*const __preinit_array_end[])(void) __attribute__((weak));

static void run_array(void (*const *start)(void), void (*const *end)(void))
{
    size_t n = ((uintptr_t)end - (uintptr_t)start)/sizeof (void (*)(void));
    for (void (*const *i)(void) = start; i < start + n; i++)
        (*i)();
}
static void static_run_constructors(void)
{
    run_array(__preinit_array_start, __preinit_array_end);
    run_array(__init_array_start, __init_array_end);
}
weak_alias(__run_constructors, static_run_constructors);
