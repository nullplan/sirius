#ifndef __STDC_VERSION_MATH_H__
#define __STDC_VERSION_MATH_H__ 202311L

#include <bits/eval_method.h>
#include <limits.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif
#if __FLT_EVAL_METHOD == 2
typedef long double float_t;
typedef long double double_t;
#else
typedef float float_t;
typedef double double_t;
#endif

#define HUGE_VALF __builtin_inff()
#define HUGE_VAL __builtin_inf()
#define HUGE_VALL __builtin_infl()
#define INFINITY HUGE_VALF
#define NAN __builtin_nanf("")

#define FP_ZERO         0
#define FP_SUBNORMAL    1
#define FP_NORMAL       2
#define FP_INFINITE     3
#define FP_NAN          4

#define FP_INT_UPWARD               0
#define FP_INT_DOWNWARD             1
#define FP_INT_TOWARDZERO           2
#define FP_INT_TONEARESTFROMZERO    3
#define FP_INT_TONEAREST            4

#define FP_ILOGB0   (-INT_MAX)
#define FP_ILOGBNAN INT_MIN
#define FP_LLOGB0   (-LONG_MAX)
#define FP_LLOGBNAN LONG_MIN

#define MATH_ERRNO  1
#define MATH_ERREXCEPT 2
#define math_errhandling 2

#ifdef __cplusplus
#include <sirius/types/size_t.h>
static inline unsigned __float_bits(float __x) {
    extern void *memcpy(void *, const void *, size_t);
    unsigned __rv;
    memcpy(&__rv, &__x, sizeof (float));
    return __rv;
}
static inline unsigned long long __double_bits(double __x) {
    extern void *memcpy(void *, const void *, size_t);
    unsigned long long __rv;
    memcpy(&__rv, &__x, sizeof (double));
    return __rv;
}
#else
#define __float_bits(x) ((union {float __x; unsigned __rv;}){x}.__rv)
#define __double_bits(x) ((union {double __x; unsigned long long __rv;}){x}.__rv)
#endif

int __fpclassifyl(long double);
int __signbitl(long double);
int __issignalingl(long double);
#define __fpclassifyf(x) ((x) == 0? FP_ZERO : (x) < 1u << 23? FP_SUBNORMAL : (x) < 0xffu << 23? FP_NORMAL : (x) == 0xffu << 23? FP_INFINITE : FP_NAN)
#define __fpclassifyd(x) ((x) == 0? FP_ZERO : (x) < 1ull << 52? FP_SUBNORMAL : (x) < 0x7ffull << 52? FP_NORMAL : (x) == 0x7ffull << 52? FP_INFINITE : FP_NAN)
#define fpclassify(x) (sizeof (x) == sizeof (float)? __fpclassifyf(__float_bits(x) << 1 >> 1) : sizeof (x) == sizeof (double)? __fpclassifyd(__double_bits(x << 1 >> 1)) : __fpclassifyl(x))
#define __discard(t, x) ((t)(x), 1)
#define iscanonical(x) (sizeof (x) == sizeof (float)? __discard(float, x) : sizeof (x) == sizeof (double)? __discard(double, x) : __discard(long double, x))
#define isfinite(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) < 0xffu << 23 : sizeof (x) == sizeof (double)? __double_bits(x) << 1 >> 1 < 0x7ffull << 52 : __fpclassifyl(x) < FP_INFINITE)
#define isinf(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) == 0xffu << 23 : sizeof (x) == sizeof (double)? __double_bits(x) << 1 >> 1 == 0x7ffull << 52 : __fpclassifyl(x) == FP_INFINITE)
#define isnan(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) > 0xffu << 23 : sizeof (x) == sizeof (double)? __double_bits(x) << 1 >> 1 > 0x7ffull << 52 : __fpclassifyl(x) > FP_INFINITE)
#define isnormal(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) - (1u << 23) < 0xfeu << 23 : \
        sizeof (x) == sizeof (double)? (__double_bits(x) << 1 >> 1) - (1ull << 52) < 0x7feull << 52 : __fpclassifyl(x) == FP_NORMAL)
#define signbit(x) (sizeof (x) == sizeof (float)? (int)((__float_bits(x) >> 31) & 1) : sizeof (x) == sizeof (double)? (int)((__double_bits(x) >> 63) & 1) : __signbitl(x))
#define issignaling(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) - (0xffu << 23) - 1u < (1u << 22) - 1 : \
        sizeof (x) == sizeof (double)? (__double_bits(x) << 1 >> 1) - (0x7ffull << 52) - 1u < (1ull << 51) - 1u : __issignalingl(x))
#define issubnormal(x) (sizeof (x) == sizeof (float)? (__float_bits(x) << 1 >> 1) - 1u < (1u << 23) - 1u : \
        sizeof (x) == sizeof (double)? (__double_bits(x) << 1 >> 1) - 1u < (1ull << 52) - 1u : __fpclassifyl(x) == FP_SUBNORMAL)
#define iszero(x) (sizeof (x) == sizeof (float)? (_float_bits(x) << 1 >> 1) == 0 : sizeof (x) == sizeof (double)? (__double_bits(x) << 1 >> 1) == 0 : __fpclassifyl(x) == FP_ZERO)

double              nan(const char *);
double              sin(double);
double              cos(double);
double              tan(double);
double             asin(double);
double             acos(double);
double             atan(double);
double            sinpi(double);
double            cospi(double);
double            tanpi(double);
double           asinpi(double);
double           acospi(double);
double           atanpi(double);
double             sinh(double);
double             cosh(double);
double             tanh(double);
double            asinh(double);
double            acosh(double);
double            atanh(double);
double              exp(double);
double            exp10(double);
double          exp10m1(double);
double             exp2(double);
double           exp2m1(double);
double            expm1(double);
double            frexp(double, int *);
double            ldexp(double, int);
double              log(double);
double            log10(double);
double          log10p1(double);
double            log1p(double);
double            logp1(double);
double             log2(double);
double           log2p1(double);
double             logb(double);
double           scalbn(double, int);
double          scalbln(double, long);
double             cbrt(double);
double        compoundn(double, long long);
double             fabs(double);
double             pown(double, long long);
double            rootn(double, long long);
double            rsqrt(double);
double             sqrt(double);
double              erf(double);
double             erfc(double);
double           lgamma(double);
double           tgamma(double);
double             ceil(double);
double            floor(double);
double        nearbyint(double);
double             rint(double);
double            round(double);
double        roundeven(double);
double            trunc(double);
double           fromfp(double, int, unsigned);
double          ufromfp(double, int, unsigned);
double          fromfpx(double, int, unsigned);
double         ufromfpx(double, int, unsigned);
double       nexttoward(double, long double);
double           nextup(double);
double         nextdown(double);
double             fdim(double, double);
double             fmax(double, double);
double             fmin(double, double);
double         fmaximum(double, double);
double         fminimum(double, double);
double     fmaximum_mag(double, double);
double     fminimum_mag(double, double);
double     fmaximum_num(double, double);
double     fminimum_num(double, double);
double fmaximum_mag_num(double, double);
double fminimum_mag_num(double, double);
double            atan2(double, double);
double          atan2pi(double, double);
double             modf(double, double *);
double            hypot(double, double);
double              pow(double, double);
double             fmod(double, double);
double        remainder(double, double);
double           remquo(double, double, int *);
double         copysign(double, double);
double        nextafter(double, double);
double              fma(double, double, double);
int        canonicalize(double *, const double *);
int               ilogb(double);
long              llogb(double);
long              lrint(double);
long long        llrint(double);
long             lround(double);
long long       llround(double);

float              nanf(const char *);
float              sinf(float);
float              cosf(float);
float              tanf(float);
float             asinf(float);
float             acosf(float);
float             atanf(float);
float            sinpif(float);
float            cospif(float);
float            tanpif(float);
float           asinpif(float);
float           acospif(float);
float           atanpif(float);
float             sinhf(float);
float             coshf(float);
float             tanhf(float);
float            asinhf(float);
float            acoshf(float);
float            atanhf(float);
float              expf(float);
float            exp10f(float);
float          exp10m1f(float);
float             exp2f(float);
float           exp2m1f(float);
float            expm1f(float);
float            frexpf(float, int *);
float            ldexpf(float, int);
float              logf(float);
float            log10f(float);
float          log10p1f(float);
float            log1pf(float);
float            logp1f(float);
float             log2f(float);
float           log2p1f(float);
float             logbf(float);
float           scalbnf(float, int);
float          scalblnf(float, long);
float             cbrtf(float);
float        compoundnf(float, long long);
float             fabsf(float);
float             pownf(float, long long);
float            rootnf(float, long long);
float            rsqrtf(float);
float             sqrtf(float);
float              erff(float);
float             erfcf(float);
float           lgammaf(float);
float           tgammaf(float);
float             ceilf(float);
float            floorf(float);
float        nearbyintf(float);
float             rintf(float);
float            roundf(float);
float        roundevenf(float);
float            truncf(float);
float           fromfpf(float, int, unsigned);
float          ufromfpf(float, int, unsigned);
float          fromfpxf(float, int, unsigned);
float         ufromfpxf(float, int, unsigned);
float       nexttowardf(float, long double);
float           nextupf(float);
float         nextdownf(float);
float             fdimf(float, float);
float             fmaxf(float, float);
float             fminf(float, float);
float         fmaximumf(float, float);
float         fminimumf(float, float);
float     fmaximum_magf(float, float);
float     fminimum_magf(float, float);
float     fmaximum_numf(float, float);
float     fminimum_numf(float, float);
float fmaximum_mag_numf(float, float);
float fminimum_mag_numf(float, float);
float            atan2f(float, float);
float          atan2pif(float, float);
float             modff(float, float *);
float            hypotf(float, float);
float              powf(float, float);
float             fmodf(float, float);
float        remainderf(float, float);
float           remquof(float, float, int *);
float         copysignf(float, float);
float        nextafterf(float, float);
float              fmaf(float, float, float);
int       canonicalizef(float *, const float *);
int              ilogbf(float);
long             llogbf(float);
long             lrintf(float);
long long       llrintf(float);
long            lroundf(float);
long long      llroundf(float);

long double              nanl(const char *);
long double              sinl(long double);
long double              cosl(long double);
long double              tanl(long double);
long double             asinl(long double);
long double             acosl(long double);
long double             atanl(long double);
long double            sinpil(long double);
long double            cospil(long double);
long double            tanpil(long double);
long double           asinpil(long double);
long double           acospil(long double);
long double           atanpil(long double);
long double             sinhl(long double);
long double             coshl(long double);
long double             tanhl(long double);
long double            asinhl(long double);
long double            acoshl(long double);
long double            atanhl(long double);
long double              expl(long double);
long double            exp10l(long double);
long double          exp10m1l(long double);
long double             exp2l(long double);
long double           exp2m1l(long double);
long double            expm1l(long double);
long double            frexpl(long double, int *);
long double            ldexpl(long double, int);
long double              logl(long double);
long double            log10l(long double);
long double          log10p1l(long double);
long double            log1pl(long double);
long double            logp1l(long double);
long double             log2l(long double);
long double           log2p1l(long double);
long double             logbl(long double);
long double           scalbnl(long double, int);
long double          scalblnl(long double, long);
long double             cbrtl(long double);
long double        compoundnl(long double, long long);
long double             fabsl(long double);
long double             pownl(long double, long long);
long double            rootnl(long double, long long);
long double            rsqrtl(long double);
long double             sqrtl(long double);
long double              erfl(long double);
long double             erfcl(long double);
long double           lgammal(long double);
long double           tgammal(long double);
long double             ceill(long double);
long double            floorl(long double);
long double        nearbyintl(long double);
long double             rintl(long double);
long double            roundl(long double);
long double        roundevenl(long double);
long double            truncl(long double);
long double           fromfpl(long double, int, unsigned);
long double          ufromfpl(long double, int, unsigned);
long double          fromfpxl(long double, int, unsigned);
long double         ufromfpxl(long double, int, unsigned);
long double       nexttowardl(long double, long double);
long double           nextupl(long double);
long double         nextdownl(long double);
long double             fdiml(long double, long double);
long double             fmaxl(long double, long double);
long double             fminl(long double, long double);
long double         fmaximuml(long double, long double);
long double         fminimuml(long double, long double);
long double     fmaximum_magl(long double, long double);
long double     fminimum_magl(long double, long double);
long double     fmaximum_numl(long double, long double);
long double     fminimum_numl(long double, long double);
long double fmaximum_mag_numl(long double, long double);
long double fminimum_mag_numl(long double, long double);
long double            atan2l(long double, long double);
long double          atan2pil(long double, long double);
long double             modfl(long double, long double *);
long double            hypotl(long double, long double);
long double              powl(long double, long double);
long double             fmodl(long double, long double);
long double        remainderl(long double, long double);
long double           remquol(long double, long double, int *);
long double         copysignl(long double, long double);
long double        nextafterl(long double, long double);
long double              fmal(long double, long double, long double);
int        canonicalizel(long double *, const long double *);
int               ilogbl(long double);
long              llogbl(long double);
long              lrintl(long double);
long long        llrintl(long double);
long             lroundl(long double);
long long       llroundl(long double);

float fadd(double, double);
float faddl(long double, long double);
double daddl(long double, long double);
float fsub(double, double);
float fsubl(long double, long double);
double dsubl(long double, long double);
float fmul(double, double);
float fmull(long double, long double);
double dmull(long double, long double);
float fdiv(double, double);
float fdivl(long double, long double);
double ddivl(long double, long double);
float ffma(double, double, double);
float ffmal(long double, long double, long double);
double dfmal(long double, long double, long double);
float fsqrt(double);
float fsqrtl(long double);
double dsqrtl(long double);

#define isunordered(x, y) (isnan(x) || isnan(y))
#define __iscmp(x, c, y) (!isunordered(x, y) && (x) c (y))
#define isgreater(x, y) __iscmp(x, >, y)
#define isgreaterequal(x, y) __iscmp(x, >=, y)
#define isless(x, y) __iscmp(x, <, y)
#define islessequal(x, y) __iscmp(x, <=, y)
#define islessgreater(x, y) __iscmp(x, !=, y)
#define iseqsig(x, y) ((x) * 1 == (y) * 1)

#ifdef __STDC_WANT_IEC_60559_EXT__
int    totalorder(const double *, const double *);
int totalordermag(const double *, const double *);
double getpayload(const double *x);
int    setpayload(double *, double);
int setpayloadsig(double *, double);

int    totalorderf(const float *, const float *);
int totalordermagf(const float *, const float *);
float getpayloadf(const float *x);
int    setpayloadf(float *, float);
int setpayloadsigf(float *, float);

int    totalorderl(const long double *, const long double *);
int totalordermagl(const long double *, const long double *);
long double getpayloadl(const long double *x);
int    setpayloadl(long double *, long double);
int setpayloadsigl(long double *, long double);
#endif

#ifdef _XOPEN_SOURCE
#define M_E         0x1.5bf0a8b145769p1
#define M_EGAMMA    0x1.2788cfc6fb619p-1
#define M_LOG2E     0x1.71547652b82fep0
#define M_LOG10E    0x1.bcb7b1526e50dp-2
#define M_LN2       0x1.62e42fefa39efp-1
#define M_LN10      0x1.26bb1bbb55516p1
#define M_PHI       0x1.9e3779b97f4a8p0
#define M_PI        0x1.921fb54442d18p1
#define M_PI_2      0x1.921fb54442d18p0
#define M_PI_4      0x1.921fb54442d18p-1
#define M_1_PI      0x1.45f306dc9c883p-2
#define M_2_PI      0x1.45f306dc9c883p-1
#define M_1_SQRTPI  0x1.20dd750429b6dp-1
#define M_2_SQRTPI  0x1.20dd750429b6dp0
#define M_SQRT2     0x1.6a09e667f3bcdp0
#define M_1_SQRT2   0x1.6a09e667f3bcdp-1
#define M_SQRT3     0x1.bb67ae8584caap0
#define M_1_SQRT3   0x1.279a74590331dp-1

#define M_El        0x1.5bf0a8b1457695355fb8ac404e7ap1L
#define M_EGAMMAl   0x1.2788cfc6fb618f49a37c7f0202a5p-1L
#define M_LOG2El    0x1.71547652b82fe1777d0ffda0d23ap0L
#define M_LOG10El   0x1.bcb7b1526e50e32a6ab7555f5a67p-2L
#define M_LN2l      0x1.62e42fefa39ef35793c7673007e5p-2L
#define M_LN10l     0x1.26bb1bbb5551582dd4adac5705a6p1L
#define M_PHI       0x1.9e3779b97f4a7c15f39cc0605cedp0L
#define M_PIl       0x1.921fb54442d18469898cc51701b8p1L
#define M_PI_2l     0x1.921fb54442d18469898cc51701b8p0L
#define M_PI_4l     0x1.921fb54442d18469898cc51701b8p-1L
#define M_1_PIl     0x1.45f306dc9c882a53f84eafa3ea69p-2L
#define M_2_PIl     0x1.45f306dc9c882a53f84eafa3ea69p-1L
#define M_1_SQRTPIl 0x1.20dd750429b6d11ae3a914fed7fdp-1L
#define M_2_SQRTPIl 0x1.20dd750429b6d11ae3a914fed7fdp0L
#define M_SQRT2l    0x1.6a09e667f3bcc908b2fb1366ea95p0L
#define M_1_SQRT2l  0x1.6a09e667f3bcc908b2fb1366ea95p-1L
#define M_SQRT3     0x1.bb67ae8584caa73b25742d7078b8p0L
#define M_1_SQRT3   0x1.279a74590331c4d218f81e4afb25p-1L

double j0(double);
double j1(double);
double jn(int, double);
double y0(double);
double y1(double);
double yn(int, double);
extern int signgam;
#endif
#ifdef __cplusplus
}
#endif
#endif
