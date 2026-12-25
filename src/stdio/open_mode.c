#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

hidden int __open_mode(const char *m)
{
    if (!strchr("rwa", *m)) {
        errno = EINVAL;
        return -1;
    }
    int rv = 0;
    if (strchr(m, '+')) rv |= O_RDWR;
    else if (*m == 'r') rv |= O_RDONLY;
    else rv |= O_WRONLY;

    if (*m == 'w') rv |= O_CREAT | O_TRUNC;
    else if (*m == 'a') rv |= O_CREAT | O_APPEND;

    if (strchr(m, 'e')) rv |= O_CLOEXEC;
    if (strchr(m, 'x')) rv |= O_EXCL;
    return rv;
}
