#!/bin/sh

CC="$1"
ARCH="$2"

ISO_C99_HEADERS="assert.h
complex.h
ctype.h
errno.h
fenv.h
float.h
inttypes.h
iso646.h
limits.h
locale.h
math.h
setjmp.h
signal.h
stdarg.h
stdbool.h
stddef.h
stdint.h
stdio.h
stdlib.h
time.h
wchar.h
wctype.h"

ISO_C11_HEADERS="$ISO_C99_HEADERS
stdalign.h
stdnoreturn.h
threads.h
uchar.h"

ISO_C23_HEADERS="$ISO_C11_HEADERS
stdbit.h"

run_test() {
    for header in $2; do
        echo "#include <$header>" > test.c && $CC -c -o /dev/null -nostdinc -isystem include -isystem arch/$ARCH "$1" test.c || exit
    done
}

run_test -std=c99 "$ISO_C99_HEADERS" \
    && run_test -std=c11 "$ISO_C11_HEADERS" \
    && run_test -std=c23 "$ISO_C23_HEADERS"
