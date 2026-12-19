#include <string.h>

int strcmp(const char *a, const char *b)
{
    while (*a == *b && *a)
        a++, b++;
    return *a - *b;
}
