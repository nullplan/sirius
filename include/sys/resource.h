#ifndef __SYS_RESOURCE_H
#define __SYS_RESOURCE_H

#include <sirius/features.h>
#include <sirius/types/struct_timeval.h>
#include <bits/wordsize.h>

typedef unsigned long long rlim_t;

#define RLIM_INFINITY   (-1ull)
#define RLIM_SAVED_MAX  RLIM_INFINITY
#define RLIM_SAVED_CUR  RLIM_INFINITY

struct rlimit {
    rlim_t rlim_cur;
    rlim_t rlim_max;
};

struct rusage {
#if __WORDSIZE == 64
    struct timeval ru_utime;
    struct timeval ru_stime;
#else
    long __ru_utime;
    long __ru_utime_usecs;
    long __ru_stime;
    long __ru_stime_usecs;
#endif
    long __NSG(ru_maxrss);
    long __NSG(ru_idrss);
    long __NSG(ru_isrss);
    long __NSG(ru_minflt);
    long __NSG(ru_majflt);
    long __NSG(ru_nswap);
    long __NSG(ru_inblock);
    long __NSG(ru_oublock);
    long __NSG(ru_msgsnd);
    long __NSG(ru_msgrcv);
    long __NSG(ru_nsignals);
    long __NSG(ru_nvcsw);
    long __NSG(ru_nivcsw);
#if __WORDSIZE == 32
    struct timeval ru_utime;
    struct timeval ru_stime;
#endif
};

#define RLIMIT_CPU		0
#define RLIMIT_FSIZE		1
#define RLIMIT_DATA		2
#define RLIMIT_STACK		3
#define RLIMIT_CORE		4
#define RLIMIT_RSS		5
#define RLIMIT_NPROC		6
#define RLIMIT_NOFILE		7
#define RLIMIT_MEMLOCK		8
#define RLIMIT_AS		9
#define RLIMIT_LOCKS		10
#define RLIMIT_SIGPENDING	11
#define RLIMIT_MSGQUEUE		12
#define RLIMIT_NICE		13
#define RLIMIT_RTPRIO		14
#define RLIMIT_RTTIME		15

#ifdef __cplusplus
extern "C" {
#endif

int getrlimit(int, struct rlimit *);
int setrlimit(int, const struct rlimit *);

#ifdef _XOPEN_SOURCE
#include <sirius/types/id_t.h>
#define PRIO_PROCESS    0
#define PRIO_PGRP       1
#define PRIO_USER       2

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)
#define RUSAGE_BOTH     (-2)
#define RUSAGE_THREAD   1

int getpriority(int, id_t);
int getrusage(int, struct rusage *);
int setpriority(int, id_t);
#endif

#ifdef __cplusplus
}
#endif
#endif
