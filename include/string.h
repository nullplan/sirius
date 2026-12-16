#ifndef __STDC_VERSION_STRING_H__
#define __STDC_VERSION_STRING_H__ 202311L

#include <sirius/types/size_t.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

void *memcpy(void *__restrict, const void *__restrict, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);

void *memccpy(void *__restrict, const void *__restrict, int, size_t);
char *strcpy(char *__restrict, const char *__restrict);
char *strncpy(char *__restrict, const char *__restrict, size_t);
char *strdup(const char *);
char *strndup(const char *, size_t);
char *strcat(char *__restrict, const char *__restrict);
char *strncat(char *__restrict, const char *__restrict, size_t);
int strcmp(const char *, const char *);
int strcoll(const char *, const char *);
int strncmp(const char *, const char *, size_t);
size_t strxfrm(char *__restrict, const char *__restrict, size_t);
void *memchr(const void *, int, size_t);
char *strchr(const char *, int);
size_t strcspn(const char *, const char *);
char *strpbrk(const char *, const char *);
char *strrchr(const char *, int);
size_t strspn(const char *, const char *);
char *strstr(const char *, const char *);
char *strtok(char *__restrict, const char *__restrict);
void *memset_explicit(void *, int, size_t);
char *strerror(int);
size_t strlen(const char *);

#if __STDC_VERSION__ >= 202311L
#define memchr(s, c, n) ((typeof(1 ? (s) : (void *)""))memchr(s, c, n))
#define strchr(s, c) ((typeof(1 ? (s) : (char *)""))strchr(s, c))
#define strrchr(s, c) ((typeof(1 ? (s) : (char *)""))strrchr(s, c))
#define strpbrk(s, t) ((typeof(1 ? (s) : (char *)""))strpbrk(s, t))
#define strstr(h, n) ((typeof(1 ? (h) : (char *)""))strstr(h, n))
#endif

#ifdef _POSIX_C_SOURCE
#include <sirius/types/locale_t.h>

void *memmem(const void *, size_t, const void *, size_t);
char *stpcpy(char *__restrict, const char *__restrict);
char *stpncpy(char *__restrict, const char *__restric,t size_t);
int strcoll_l(const char *, const char *, locale_t);
char *strerror_l(int, locale_t);
int strerror_r(int, char *, size_t);
size_t strlcat(char *__restrict, const char *__restrict, size_t);
size_t strlcpy(char *__restrict, const char *__restrict, size_t);
size_t strnlen(const char *, size_t);
char *strsignal(int);
char *strtok_r(char *__restrict, const char *__restrict, char **__restrict);
size_t strxfrm_l(char *__restrict, const char *__restrict, size_t, locale_t);

#if __STDC_VERSION >= 202311L
#define memmem(h, hl, n, nl) ((typeof(1 ? (h) : (void *)""))memmem(h, hl, n, nl))
#endif

#endif

#ifdef __cplusplus
}
#endif
#endif
