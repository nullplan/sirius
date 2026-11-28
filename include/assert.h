#ifndef __STDC_VERSION_ASSERT_H__
#define __STDC_VERSION_ASSERT_H__ 202311L
#include <sirius/features.h>
#ifdef __cplusplus
extern "C"
#endif
_Noreturn void __assert_fail(const char *, const char *, const char *, int);
#if __STDC_VERSION < 202300L
#define static_assert _Static_assert
#endif
#endif

#undef assert
#ifdef NDEBUG
#define assert(...) ((void)0)
#else
#define assert(c) ((c)? (void)0 : __assert_fail(#c, __func__, __FILE__, __LINE__))
#endif
