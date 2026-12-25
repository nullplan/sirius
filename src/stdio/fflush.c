#include <stdio.h>
#include <errno.h>

static int fflush_single(FILE *f)
{
    int rv = 0;
    FLOCK(f);
    if (IS_READ(f) && f->pos != f->end)
    {
        if (f->seek(f, f->pos - f->end, SEEK_CUR) == -1 && errno != ESPIPE)
        {
            rv = EOF;
            f->flags |= F_ERROR;
        }
    }
    else if (IS_WRITE(f) && f->pos != f->buf)
    {
        int olderr = f->flags & F_ERROR;
        f->flags &= ~F_ERROR;
        f->write(f, 0, 0);
        if (f->flags & F_ERROR)
            rv = EOF;
        f->flags |= olderr;
    }
    f->dir = 0;
    FUNLOCK(f);
    return rv;
}

int fflush(FILE *f)
{
    int rv = 0;
    if (f)
        rv = fflush_single(f);
    else
    {
        FILE *head = __ofl_lock();
        for (FILE *f = head; f; f = f->next)
            rv |= fflush_single(f);
        __ofl_unlock(head);
    }
    return rv;
}
