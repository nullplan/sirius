#ifndef STDLIB_H
#define STDLIB_H

#include "../../include/stdlib.h"
#include <pthread.h>
#undef MB_CUR_MAX
#define MB_CUR_MAX (CURRENT_UTF8? 4 : 1)

#endif
