#include "features.h"
#include <stdlib.h>

extern void __init_libc(int, char **);
extern int main(int, char **, char **);
extern char **__environ;

hidden _Noreturn void _start_c(long *sp)
{
    int argc = *sp;
    char **argv = (void *)(sp + 1);
    __init_libc(argc, argv);
    exit(main(argc, argv, __environ));
}
