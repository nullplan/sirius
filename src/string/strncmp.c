#include <string.h>

int strncmp(const char *a, const char *b, size_t n)
{
    int res = 0;
    while (res == 0 && n--)
        res = *a++ - *b++;
    return res;
}
