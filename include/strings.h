#ifndef __STRINGS_H
#define __STRINGS_H

#include <sirius/types/locale_t.h>
#include <sirius/types/size_t.h>
#include <sirius/features.h>

int strcasecmp(const char *, const char *);
int strcasecmp_l(const char *, const char *, locale_t);
int strncasecmp(const char *, const char *, size_t);
int strncasecmp_l(const char *, const char *, size_t, locale_t);

#ifdef _XOPEN_SOURCE
int ffs(int);
int ffsl(long);
int ffsll(long long);
#endif

#endif
