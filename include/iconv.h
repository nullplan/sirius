#ifndef __ICONV_H
#define __ICONV_H

#include <sirius/types/size_t.h>
#include <sirius/features.h>

typedef int iconv_t;

#ifdef __cplusplus
extern "C" {
#endif

size_t iconv(iconv_t, char **__restrict, size_t *__restrict, char **__restrict, size_t *__restrict);
int iconv_close(iconv_t);
iconv_t iconv_open(const char *, const char *);

#ifdef __cplusplus
}
#endif
#endif
