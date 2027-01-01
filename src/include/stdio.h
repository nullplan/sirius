#ifndef STDIO_H
#define STDIO_H

#include "../../include/stdio.h"
#include <unistd.h>
#include <features.h>

struct __file {
    int fd;
    int flags;
    unsigned char *buf;
    size_t buf_size;
    unsigned char *pos;
    unsigned char *end;
    int dir;
    int lbf;
    size_t (*read)(FILE *, void *, size_t);
    size_t (*write)(FILE *, const void *, size_t);
    off_t (*seek)(FILE *, off_t, int);
    int (*close)(FILE *);
    FILE *next, *prev;
    FILE *lnext, *lprev;
    int lock;
    int waiters;
    void *cookie;
};

#define UNGET   8

#define IS_READ(f) ((f)->dir > 0)
#define IS_WRITE(f) ((f)->dir < 0)

#define F_NORD      1   /* file not open for reading */
#define F_NOWR      2   /* file not open for writing */
#define F_ERROR     4   /* file has an error */
#define F_EOF       8   /* file encountered EOF */
#define F_SETBUF    16  /* setbuf was used on the file */
#define F_PERM      32  /* file not allocated with malloc() */

hidden size_t __stdio_read(FILE *, void *, size_t);
hidden size_t __stdio_write(FILE *, const void *, size_t);
hidden off_t __stdio_seek(FILE *, off_t, int);
hidden int __stdio_close(FILE *);

hidden void __toread(FILE *);
hidden void __towrite(FILE *);

hidden int __underflow(FILE *);
hidden int __overflow(FILE *, int);
#define getc_unlocked(f) (IS_READ(f) && (f)->pos != (f)->end? *(f)->pos++ : __underflow(f))
#define putc_unlocked(c, f) (IS_WRITE(f) && (f)->pos != (f)->end && (c) != f->lbf? (*(f)->pos++ = (c)) : __overflow((f), (c)))

hidden void __stdio_exit(void);
hidden void __stdio_exit_needed(void);
hidden void __init_stdio_list(void);

hidden FILE *__ofl_lock(void);
hidden void __ofl_unlock(FILE *);

extern hidden FILE *const __stdin_used;
extern hidden FILE *const __stdout_used;
extern hidden FILE *const __stderr_used;

hidden int __flockfile(FILE *);
hidden void __funlockfile(FILE *);
#define FLOCK(f) do { int __needs_unlock = __flockfile(f)
#define FUNLOCK(f) if (__needs_unlock) __funlockfile(f); } while (0)

hidden int __open_mode(const char *);
hidden FILE *__fdopen(int, int);

hidden size_t __fwritex(FILE *, const unsigned char *, size_t);

#define FLG(x) (1 << ((x) - ' '))
#define FLG_MARK FLG(' ')
#define FLG_LEFT FLG('-')
#define FLG_SIGN FLG('+')
#define FLG_ZERO FLG('0')
#define FLG_THOU FLG('\'')
#define FLG_ALTF FLG('#')

enum fmt {
    fmt_float,
    fmt_double,
    fmt_long_double,
};

hidden size_t __fmt_fp(FILE *, long double, int, int, int, int, enum fmt);

#endif
