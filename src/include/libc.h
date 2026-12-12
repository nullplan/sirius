#ifndef LIBC_H
#define LIBC_H

#include <features.h>

hidden void __run_constructors(void);
hidden void __run_destructors(void);
void __init_libc(int argc, char **argv);

#endif
