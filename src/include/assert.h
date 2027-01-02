#ifndef ASSERT_H
#define ASSERT_H

#include "../../include/assert.h"
#include <features.h>
hidden _Noreturn void __libc_assert_fail(const char *, const char *, const char *, int);

#endif

#undef assert
#define assert(c) ((c)? (void)0 : __libc_assert_fail(#c, __func__, __FILE__, __LINE__))
