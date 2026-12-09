#ifndef __STDC_VERSION_SETJMP_H__
#define __STDC_VERSION_SETJMP_H__ 202311L

#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef long jmp_buf[1]; // to be replaced
int setjmp(jmp_buf) __ret_twice;
_Noreturn void longjmp(jmp_buf);

#ifdef _POSIX_C_SOURCE
typedef struct {
    jmp_buf __jb;
    long __ss[128/sizeof (long)];
} sigjmp_buf[1];

int sigsetjmp(sigjmp_buf, int) __ret_twice;
_Noreturn void siglongjmp(sigjmp_buf, int);
#endif
#ifdef __cplusplus
}
#endif
#endif
