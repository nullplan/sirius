#include <stdio.h>
#include "lock.h"

static FILE *head;
static struct lock lock;


hidden FILE *__ofl_lock(void)
{
    __lock(&lock);
    return head;
}

hidden void __ofl_unlock(FILE *h)
{
    head = h;
    __unlock(&lock);
}


static void add_file(FILE *f)
{
    if (f) {
        f->next = head;
        if (head) head->prev = f;
        head = f;
    }
}

static FILE *const null = 0;
weak_alias(__stdin_used, null);
weak_alias(__stdout_used, null);
weak_alias(__stderr_used, null);

hidden void __init_stdio_list(void)
{
    add_file(__stderr_used);
    add_file(__stdout_used);
    add_file(__stdin_used);
}

hidden void __stdio_exit(void)
{
    __lock(&lock);
    for (FILE *f = head; f; f = f->next)
    {
        if (IS_READ(f) && f->pos != f->end)
            f->seek(f, f->pos - f->end, SEEK_CUR);
        else if (IS_WRITE(f) && f->pos != f->buf)
            f->write(f, 0, 0);
    }
    /* no unlock, stdio is broken now and mustn't be repaired */
}
weak_alias(__stdio_exit_needed, __stdio_exit);
