#ifndef __STDC_VERSION_STDARG_H__
#define __STDC_VERSION_STDARG_H__ 202311L

#include <sirius/types/va_list.h>
#define va_arg(a, t) __builtin_va_arg(a, t)
#define va_copy(d, s) __builtin_va_copy(d, s)
#define va_end(a) __builtin_va_end(a)
#define va_start __builtin_va_start
#endif
