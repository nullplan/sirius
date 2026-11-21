#ifndef __STRING_H
#define __STRING_H

#include <sirius/types/size_t.h>
#include <sirius/features.h>

void *memcpy(void *__restrict, const void *__restrict, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);

#endif
