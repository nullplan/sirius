#ifndef __MONETARY_H
#define __MONETARY_H

#include <sirius/types/locale_t.h>
#include <sirius/types/size_t.h>
#include <sirius/types/ssize_t.h>

#ifdef __cplusplus
extern "C" {
#endif
ssize_t strfmon(char *restrict, size_t, const char *restrict, ...);
ssize_t strfmon_l(char *restrict, size_t, locale_t, const char *restrict, ...);
#ifdef __cplusplus
}
#endif
#endif
