#include <stdio.h>
#include <errno.h>

char *fgets(char *restrict buf, int buflen, FILE *restrict f)
{
    if (!buflen) {
        errno = EINVAL;
        return 0;
    }
    buflen--;
    char *rv = 0;
    int rd = 0;
    FLOCK(f);
    int olderr = f->flags & F_ERROR;
    f->flags &= ~F_ERROR;
    while (rd < buflen && !(f->flags & F_EOF))
    {
        int c = getc_unlocked(f);
        if (c == EOF) break;
        buf[rd++] = c;
        rv = buf;
        if (c == '\n') break;
    }
    if (f->flags & F_ERROR)
        rv = 0;
    else
        buf[rd] = 0;
    f->flags |= olderr;
    FUNLOCK(f);
    return rv;
}
