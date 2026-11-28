#ifndef __SIRIUS_FEATURES_H
#define __SIRIUS_FEATURES_H

#ifdef __cplusplus
#define __restrict
#else
#define __restrict restrict
#endif

#if __STDC_VERSION__ > 202300L
#define __const [[unsequenced]]
#elif defined __GNUC__
#define __const __attribute__((const))
#else
#define __const
#endif

#ifdef __GNUC__
#define __ret_twice __attribute__((returns_twice))
#else
#define __ret_twice
#endif

#if __STDC_VERSION__ > 202300L || __cplusplus > 201400L
#define __deprecated [[deprecated]]
#else
#define __deprecated
#endif

#endif
