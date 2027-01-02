#include "libc.h"
#include "pthread.h"
#include "cpu.h"
#include <elf.h>
#include <stdio.h>
#include "syscall.h"

char **__environ;
weak_alias(environ, __environ);
weak_alias(_environ, __environ);

#define AUX_CNT (AT_SYSINFO_EHDR + 1)
hidden const size_t *__auxv;

hidden size_t __get_sysinfo(const size_t *);
static size_t dummy0(const size_t *foo) { return 0; }
weak_alias(__get_sysinfo, dummy0);

hidden size_t __pagesz;

static void dummy(void) {}
weak_alias(__init_stdio_list, dummy);

hidden struct __localedef __global_locale = {
    {"C", "C", "C", "C", "C", "C"}, 0
};

void __init_libc(int argc, char **argv)
{
    static struct __pthread pt;
    char **envp = argv + argc + 1;
    __environ = envp;
    size_t *auxv = (void *)envp;
    while (*auxv++);
    __auxv = auxv;
    size_t aux[AUX_CNT] = {0};
    for (; *auxv; auxv += 2)
    {
        if (*auxv < 8 * sizeof (size_t))
            aux[0] |= 1ul << *auxv;
        if (*auxv < AUX_CNT)
            aux[auxv[0]] = auxv[1];
    }

    __pagesz = aux[AT_PAGESZ];

    pt.self = &pt;
    pt.sysinfo = __get_sysinfo(aux);
    if (__set_thread_area(__adjust_thread_ptr(&pt)))
        a_crash();
    pt.tid = syscall(SYS_gettid);
    pt.loc = &__global_locale;
    __init_stdio_list();
    __run_constructors();
}
