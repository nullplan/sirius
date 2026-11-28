#ifndef __STDC_VERSION_FENV_H__
#define __STDC_VERSION_FENV_H__ 202311L

typedef struct {int __dummy;} fenv_t;
typedef struct {int __dummy;} fexcept_t;
typedef struct {int __dummy;} femode_t;

#define FE_DIVBYZERO    1
#define FE_INEXACT      2
#define FE_INVALID      4
#define FE_OVERFLOW     8
#define FE_UNDERFLOW    16
#define FE_ALL_EXCEPT   31

#define FE_DFL_MODE ((const femode_t *)-1)
#define FE_DFL_ENV ((const fenv_t *)-1)

#define FE_TONEAREST    0
#define FE_TONEARESTFROMZERO 1
#define FE_DOWNWARD     2
#define FE_TOWARDZERO   3
#define FE_UPWARD       4

#ifdef __cplusplus
extern "C" {
#endif
int feclearexcept(int);
int fegetexceptflag(fexcept_t *, int);
int feraiseexcept(int);
int fesetexcept(int);
int fesetexceptflag(const fexcept_t *, int);
int fetestexceptflag(const fexcept_t *, int);
int fetestexcept(int);
int fegetmode(femode_t *);
int fegetround(void);
int fesetmode(const femode_t *);
int fesetround(int);
int fegetenv(fenv_t *);
int feholdexcept(fenv_t *);
int fesetenv(const fenv_t *);
int feupdateenv(const fenv_t *);
#ifdef __cplusplus
}
#endif
#endif

