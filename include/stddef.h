#ifndef __STDDEF_H
#define __STDDEF_H

#include <sirius/types/ptrdiff_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/wchar_t.h>
#include <sirius/null.h>
#if __STDC_VERSION__ > 201100L
typedef struct { _Alignas(16) char _x; } max_align_t;
#endif
#if __STDC_VERSION__ > 202300L
typedef typeof_unqual(nullptr) nullptr_t;
#endif

#define unreachable() __builtin_unreachable()
#ifdef __GNUC__
#define offsetof(type, member) __builtin_offsetof(type, member)
#else
#define offsetof(type, member) (((char *)&((type *)0)->member) - (char *)0)
#endif
#endif
