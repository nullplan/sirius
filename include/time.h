#ifndef __STDC_VERSION_TIME_H__
#define __STDC_VERSION_TIME_H__ 202311L

#include <sirius/null.h>
#include <sirius/types/size_t.h>
#include <sirius/types/struct_timespec.h>
#include <sirius/features.h>

#define CLOCKS_PER_SEC  1000000

#define TIME_UTC            1
#define TIME_MONOTONIC      2
#define TIME_ACTIVE         3
#define TIME_THREAD_ACTIVE  4

#ifdef __cplusplus
extern "C" {
#endif
typedef long long clock_t;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    int __tm_gmtoff;
    const char *__tm_zone;
};

clock_t clock(void);
double difftime(time_t, time_t);
time_t mktime(struct tm *);
time_t timegm(struct tm *);
time_t time(time_t *);
int timespec_get(struct timespec *, int);
int timespec_getres(struct timespec *, int);
__deprecated char *asctime(const struct tm *);
__deprecated char *ctime(const time_t *);
struct tm *gmtime(const time_t *);
struct tm *gmtime_r(const time_t *, struct tm *);
struct tm *localtime(const time_t *);
struct tm *localtime_r(const time_t *, struct tm *);
size_t strftime(char *__restrict, size_t, const char *__restrict, const struct tm *__restrict);


#define difftime(a, b) ((double)((a) - (b)))
#ifdef __cplusplus
}
#endif
#endif
