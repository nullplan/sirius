#ifndef __FNMATCH_H
#define __FNMATCH_H

#define FNM_NOMATCH 1
#define FNM_PATHNAME    1
#define FNM_PERIOD      2
#define FNM_NOESCAPE    4
#define FNM_CASEFOLD    8
#define FNM_IGNORECASE  FNM_CASEFOLD

#ifdef __cplusplus
extern "C"
#endif
int fnmatch(const char *, const char *, int);

#endif
