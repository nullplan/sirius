#ifndef __SIRIUS_NULL_H
#define __SIRIUS_NULL_H

#if __STDC_VERSION__ > 202300L || __cplusplus > 201100L
#define NULL nullptr
#elif defined __cplusplus
#define NULL 0L
#else
#define NULL ((void *)0)
#endif

#endif
