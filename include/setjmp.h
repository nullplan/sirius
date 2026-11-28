#ifndef __STDC_VERSION_SETJMP_H__
#define __STDC_VERSION_SETJMP_H__ 202311L

#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef long jmp_buf[1]; // to be replaced
int setjmp(jmp_buf) __ret_twice;
_Noreturn void longjmp(jmp_buf);

#ifdef __cplusplus
}
#endif
#endif
