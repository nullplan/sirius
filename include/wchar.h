#ifndef __STDC_VERSION_WCHAR_H__
#define __STDC_VERSION_WCHAR_H__ 202311L

#include <sirius/types/size_t.h>
#include <sirius/types/wchar_t.h>
#include <sirius/types/mbstate_t.h>
#include <sirius/null.h>
#include <sirius/wchar_limits.h>
#include <sirius/types/FILE.h>
#include <sirius/types/va_list.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int wint_t;
struct tm;
#define WEOF (-1)

int fwprintf(FILE *__restrict, const wchar_t *__restrict, ...);
int fwscanf(FILE *__restrict, const wchar_t *__restrict, ...);
int swprintf(wchar_t *__restrict, size_t, const wchar_t *__restrict, ...);
int swscanf(const wchar_t *__restrict, const wchar_t *__restrict, ...);
int wprintf(const wchar_t *__restrict, ...);
int wscanf(const wchar_t *__restrict, ...);
int vfwprintf(FILE *__restrict, const wchar_t *__restrict, va_list);
int vfwscanf(FILE *__restrict, const wchar_t *__restrict, va_list);
int vswprintf(wchar_t *__restrict, size_t, const wchar_t *__restrict, va_list);
int vswscanf(const wchar_t *__restrict, const wchar_t *__restrict, va_list);
int vwprintf(const wchar_t *__restrict, va_list);
int vwscanf(const wchar_t *__restrict, va_list);
wint_t fgetwc(FILE *);
wchar_t *fgetws(wchar_t *__restrict, int, FILE *__restrict);
wint_t fputwc(wchar_t, FILE *);
int fputws(const wchar_t *__restrict, FILE *__restrict);
int fwide(FILE *, int);
wint_t getwc(FILE *);
wint_t getwchar(void);
wint_t putwc(wchar_t, FILE *);
wint_t putwchar(wchar_t);
wint_t ungetwc(wint_t, FILE *);

double wcstod(const wchar_t *__restrict, wchar_t **__restrict);
float wcstof(const wchar_t *__restrict, wchar_t **__restrict);
long double wcstold(const wchar_t *__restrict, wchar_t **__restrict);
long wcstol(const wchar_t *__restrict, wchar_t **__restrict, int);
long long wcstoll(const wchar_t *__restrict, wchar_t **__restrict, int);
unsigned long wcstoul(const wchar_t *__restrict, wchar_t **__restrict, int);
unsigned long long wcstoull(const wchar_t *__restrict, wchar_t **__restrict, int);
wchar_t *wcscpy(wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcsncpy(wchar_t *__restrict, const wchar_t *__restrict, size_t);
wchar_t *wmemcpy(wchar_t *__restrict, const wchar_t *, size_t);
wchar_t *wmemmove(wchar_t *, const wchar_t *, size_t);
wchar_t *wcscat(wchar_t *__restrict, const wchar_t *__restrict);
wchar_t *wcsncat(wchar_t *__restrict, const wchar_t *__restrict, size_t);
int wcscmp(const wchar_t *, const wchar_t *);
int wcscoll(const wchar_t *, const wchar_t *);
int wcsncmp(const wchar_t *, const wchar_t *, size_t);
size_t wcsxfrm(wchar_t *__restrict, const wchar_t *__restrict, size_t);
wchar_t *wcschr(const wchar_t *, wchar_t);
size_t wcscspn(const wchar_t *, const wchar_t *);
wchar_t *wcspbrk(const wchar_t *, const wchar_t *);
wchar_t *wcsrchr(const wchar_t *, wchar_t);
size_t wcsspn(const wchar_t *, const wchar_t *);
wchar_t *wcsstr(const wchar_t *, const wchar_t *);
wchar_t *wcstok(wchar_t *__restrict, const wchar_t *__restrict, wchar_t **__restrict);
wchar_t *wmemchr(const wchar_t *, wchar_t, size_t);
size_t wcslen(const wchar_t *);
wchar_t *wmemset(wchar_t *, wchar_t, size_t);
size_t wcsftime(wchar_t *__restrict, size_t, const wchar_t *__restrict, const struct tm *__restrict);
wint_t btowc(int);
int wctob(wint_t);
int mbsinit(const mbstate_t *);
size_t mbrlen(const char *__restrict, size_t, mbstate_t *__restrict);
size_t mbrtowc(wchar_t *__restrict, const char *__restrict, size_t, mbstate_t *__restrict);
size_t wcrtomb(char *__restrict, wchar_t, mbstate_t *_restrict);
size_t mbsrtowcs(wchar_t *__restrict, const char **__restrict, size_t, mbstate_t *__restrict);
size_t wcsrtombs(char *__restrict, const wchar_t **__restrict, size_t, mbstate_t *__restrict);


#if __STDC_VERSION__ > 202300L
#define wcschr(s, c) (typeof(1? (s) : (wchar_t *)L"")wcschr(s, c))
#define wcsrchr(s, c) (typeof(1? (s) : (wchar_t *)L"")wcsrchr(s, c))
#define wcspbrk(s, r) (typeof(1? (s) : (wchar_t *)L"")wcspbrk(s, r))
#define wcsstr(h, n) (typeof(1? (h) : (wchar_t *)L"")wcsstr(h, n))
#define wmemchr(s, c, n) (typeof(1? (s) : (wchar_t *)L"")wmemchr(s, c, n))
#endif

#ifdef _POSIX_C_SOURCE
#include <sirius/types/locale_t.h>

size_t        mbsnrtowcs(wchar_t *__restrict, const char **__restrict, size_t, size_t, mbstate_t *__restrict);
FILE         *open_wmemstream(wchar_t **, size_t *);
wchar_t      *wcpcpy(wchar_t *__restrict, const wchar_t *__restrict);
wchar_t      *wcpncpy(wchar_t *__restrict, const wchar_t *__restrict, size_t);
int           wcscasecmp(const wchar_t *, const wchar_t *);
int           wcscasecmp_l(const wchar_t *, const wchar_t *, locale_t);
int           wcscoll_l(const wchar_t *, const wchar_t *, locale_t);
wchar_t      *wcsdup(const wchar_t *);
size_t        wcslcat(wchar_t *__restrict, const wchar_t *__restrict, size_t);
size_t        wcslcpy(wchar_t *__restrict, const wchar_t *__restrict, size_t);
int           wcsncasecmp(const wchar_t *, const wchar_t *, size_t);
int           wcsncasecmp_l(const wchar_t *, const wchar_t *, size_t, locale_t);
size_t        wcsnlen(const wchar_t *, size_t);
size_t        wcsnrtombs(char *__restrict, const wchar_t **__restrict, size_t, size_t, mbstate_t *__restrict);
size_t        wcsxfrm_l(wchar_t *__restrict, const wchar_t *__restrict, size_t, locale_t);
#endif

#ifdef _XOPEN_SOURCE
int           wcswidth(const wchar_t *, size_t);
int           wcwidth(wchar_t);
#endif

#ifdef __cplusplus
}
#endif
#endif
