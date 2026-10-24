#include "features.h"
#include <stdlib.h>

extern void __init_libc(long *);
extern int main(int, char **, char **);
extern char **__environ;

hidden _Noreturn void _start_c(long *sp)
{
    __init_libc(sp);
    int argc = *sp;
    char **argv = (void *)(sp + 1);
    exit(main(argc, argv, __environ));
}
