#ifndef LIBC_H
#define LIBC_H

#include <features.h>
#include <stddef.h>
#include <limits.h>

hidden void __run_constructors(void);
hidden void __run_destructors(void);
void __init_libc(int argc, char **argv);

extern hidden size_t __pagesz;
#ifdef PAGESIZE
#define PAGE_SIZE PAGESIZE
#else
#define PAGE_SIZE __pagesz
#endif

extern hidden int __threaded;

#define NBPW (8 * sizeof (size_t))
#define MIN(a, b) ((a) < (b)? (a) : (b))
#define MAX(a, b) ((a) > (b)? (a) : (b))

#endif
