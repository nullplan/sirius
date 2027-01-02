#include <string.h>
#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <errno.h>

static const struct errtab {
    char dummybuf;
#define E(n,s) char str_##n [sizeof s];
#include "strerror.h"
} errtab = {
#undef E
#define E(n, s) .str_##n = s,
#include "strerror.h"
};

_Static_assert(sizeof errtab <= USHRT_MAX, "");
static const unsigned short offtab[] = {
#undef E
#define E(n,s) [n] = offsetof(struct errtab, str_##n),
#include "strerror.h"
};

char *strerror(int e)
{
    if (e >= sizeof offtab / sizeof *offtab || !offtab[e]) return "Unknown error";
    return (char *)&errtab + offtab[e];
}
