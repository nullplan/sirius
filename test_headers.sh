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

POSIX_HEADER="$ISO_C23_HEADERS
aio.h
arpa/inet.h
cpio.h
devctl.h
dirent.h
dlfcn.h
endian.h
fcntl.h
fnmatch.h
glob.h
grp.h
iconv.h
langinfo.h
libintl.h
monetary.h
mqueue.h
net/if.h
netdb.h
netinet/in.h
netinet/tcp.h
nl_types.h
poll.h
pthread.h
pwd.h
regex.h
sched.h
semaphore.h
spawn.h
strings.h
sys/mman.h
sys/resource.h
sys/select.h
sys/socket.h
sys/stat.h
sys/statvfs.h
sys/times.h
sys/types.h
sys/un.h
sys/utsname.h
sys/wait.h
tar.h
termios.h
uchar.h
unistd.h
wordexp.h"

XSI_HEADERS="$POSIX_HEADER
fmtmsg.h
ftw.h
libgen.h
search.h
sys/ipc.h
sys/msg.h
sys/sem.h
sys/shm.h
sys/time.h
sys/uio.h
syslog.h
utmpx.h
"

EXT_HEADERS="$XSI_HEADERS
sys/ioctl.h
sys/sysmacros.h
elf.h"

run_test() {
    for header in $2; do
        echo "#include <$header>" > test.c && $CC -c -o /dev/null -nostdinc -isystem include -isystem arch/$ARCH $1 test.c || exit
    done
}

run_test -std=c99 "$ISO_C99_HEADERS" \
    && run_test -std=c11 "$ISO_C11_HEADERS" \
    && run_test -std=c23 "$ISO_C23_HEADERS" \
    && run_test "-std=c23 -D_POSIX_C_SOURCE" "$POSIX_HEADER" \
    && run_test "-std=c23 -D_XOPEN_SOURCE" "$XSI_HEADERS" \
    && run_test "-std=c23 -D_GNU_SOURCE" "$EXT_HEADERS"
