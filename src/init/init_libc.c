#include "pthread.h"
#include "cpu.h"

char **__environ;

void __init_libc(long *sp)
{
    static struct __pthread pt;
    int argc = *sp;
    char **argv = (char **)(sp + 1);
    char **envp = argv + argc + 1;
    __environ = envp;
    pt.self = &pt;
    if (__set_thread_area((uintptr_t)&pt))
        a_crash();
}
