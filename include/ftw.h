#ifndef __FTW_H
#define __FTW_H

#include <sys/stat.h>

struct FTW {
    int base;
    int level;
};

#define FTW_F   0
#define FTW_D   1
#define FTW_DNR 2
#define FTW_DP  3
#define FTW_NS  4
#define FTW_SL  5
#define FTW_SLN 6

#define FTW_PHYS    1
#define FTW_MOUNT   2
#define FTW_XDEV    4
#define FTW_DEPTH   8
#define FTW_CHDIR   16

#ifdef __cplusplus
extern "C"
#endif
int nftw(const char *, int (*)(const char *, const struct stat *, int, struct FTW *), int, int);

#endif
