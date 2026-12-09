#ifndef __SYS_STAT_H
#define __SYS_STAT_H
#include <sirius/features.h>
#include <sirius/types/dev_t.h>
#include <sirius/types/ino_t.h>
#include <sirius/types/mode_t.h>
#include <sirius/types/off_t.h>
#include <sirius/types/time_t.h>
#include <sirius/types/nlink_t.h>
#include <sirius/types/struct_timespec.h>
#include <sirius/types/blksize_t.h>
#include <sirius/types/blkcnt_t.h>
#include <sirius/types/uid_t.h>
#include <sirius/types/gid_t.h>

#ifdef __cplusplus
extern "C" {
#endif
struct stat {
    dev_t st_dev;
    ino_t st_ino;
    mode_t st_mode;
    nlink_t st_nlink;
    uid_t st_uid;
    gid_t st_gid;
    dev_t __NSX(st_rdev);
    off_t st_size;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
    blksize_t __NSX(st_blksize);
    blkcnt_t __NSX(st_blocks);
};

#define st_atime st_atim.tv_sec
#define st_mtime st_mtim.tv_sec
#define st_ctime st_ctim.tv_sec

#define S_IFMT  00170000
#define S_IFSOCK 0140000
#define S_IFLNK	 0120000
#define S_IFREG  0100000
#define S_IFBLK  0060000
#define S_IFDIR  0040000
#define S_IFCHR  0020000
#define S_IFIFO  0010000
#define S_ISUID  0004000
#define S_ISGID  0002000
#define S_ISVTX  0001000

#define S_ISLNK(m)	(((m) & S_IFMT) == S_IFLNK)
#define S_ISREG(m)	(((m) & S_IFMT) == S_IFREG)
#define S_ISDIR(m)	(((m) & S_IFMT) == S_IFDIR)
#define S_ISCHR(m)	(((m) & S_IFMT) == S_IFCHR)
#define S_ISBLK(m)	(((m) & S_IFMT) == S_IFBLK)
#define S_ISFIFO(m)	(((m) & S_IFMT) == S_IFIFO)
#define S_ISSOCK(m)	(((m) & S_IFMT) == S_IFSOCK)

#define S_IRWXU 00700
#define S_IRUSR 00400
#define S_IWUSR 00200
#define S_IXUSR 00100

#define S_IRWXG 00070
#define S_IRGRP 00040
#define S_IWGRP 00020
#define S_IXGRP 00010

#define S_IRWXO 00007
#define S_IROTH 00004
#define S_IWOTH 00002
#define S_IXOTH 00001

#define S_TYPEISMQ(sb)  0
#define S_TYPEISSEM(sb) 0
#define S_TYPEISSHM(sb) 0

#define UTIME_NOW	((1l << 30) - 1l)
#define UTIME_OMIT	((1l << 30) - 2l)

int    chmod(const char *, mode_t);
int    fchmod(int, mode_t);
int    fchmodat(int, const char *, mode_t, int);
int    fstat(int, struct stat *);
int    fstatat(int, const char *__restrict, struct stat *__restrict, int);
int    futimens(int, const struct timespec [2]);
int    lstat(const char *__restrict, struct stat *__restrict);
int    mkdir(const char *, mode_t);
int    mkdirat(int, const char *, mode_t);
int    mkfifo(const char *, mode_t);
int    mkfifoat(int, const char *, mode_t);
int    stat(const char *__restrict, struct stat *__restrict);
mode_t umask(mode_t);
int    utimensat(int, const char *, const struct timespec [2], int);

#ifdef _XOPEN_SOURCE
int    mknod(const char *, mode_t, dev_t);
int    mknodat(int, const char *, mode_t, dev_t);
#endif

#ifdef _GNU_SOURCE
struct statx_timestamp {
    long long   tv_sec;
    unsigned    tv_nsec;
    int         __reserved;
};

#define STATX_TYPE              0x00000001U
#define STATX_MODE              0x00000002U
#define STATX_NLINK             0x00000004U
#define STATX_UID               0x00000008U
#define STATX_GID               0x00000010U
#define STATX_ATIME             0x00000020U
#define STATX_MTIME             0x00000040U
#define STATX_CTIME             0x00000080U
#define STATX_INO               0x00000100U
#define STATX_SIZE              0x00000200U
#define STATX_BLOCKS            0x00000400U
#define STATX_BASIC_STATS       0x000007ffU
#define STATX_BTIME             0x00000800U
#define STATX_MNT_ID            0x00001000U
#define STATX_DIOALIGN          0x00002000U
#define STATX_MNT_ID_UNIQUE     0x00004000U
#define STATX_SUBVOL            0x00008000U
#define STATX_WRITE_ATOMIC      0x00010000U
#define STATX_DIO_READ_ALIGN    0x00020000U

#define STATX_ATTR_COMPRESSED           0x00000004
#define STATX_ATTR_IMMUTABLE            0x00000010
#define STATX_ATTR_APPEND               0x00000020
#define STATX_ATTR_NODUMP               0x00000040
#define STATX_ATTR_ENCRYPTED            0x00000800
#define STATX_ATTR_AUTOMOUNT            0x00001000
#define STATX_ATTR_MOUNT_ROOT           0x00002000
#define STATX_ATTR_VERITY               0x00100000
#define STATX_ATTR_DAX                  0x00200000
#define STATX_ATTR_WRITE_ATOMIC         0x00400000

struct statx {
    unsigned    stx_mask;
    unsigned    stx_blksize;
    unsigned long long  stx_attributes;
    unsigned    stx_nlink;
    unsigned    stx_uid;
    unsigned    stx_gid;
    unsigned short      stx_mode;
    unsigned short      __spare0[1];
    unsigned long long  stx_ino;
    unsigned long long  stx_size;
    unsigned long long  stx_blocks;
    unsigned long long  stx_attributes_mask;
    struct statx_timestamp      stx_atime;
    struct statx_timestamp      stx_btime;
    struct statx_timestamp      stx_ctime;
    struct statx_timestamp      stx_mtime;
    unsigned    stx_rdev_major;
    unsigned    stx_rdev_minor;
    unsigned    stx_dev_major;
    unsigned    stx_dev_minor;
    unsigned long long  stx_mnt_id;
    unsigned    stx_dio_mem_align;
    unsigned    stx_dio_offset_align;
    unsigned long long  stx_subvol;
    unsigned    stx_atomic_write_unit_min;
    unsigned    stx_atomic_write_unit_max;
    unsigned    stx_atomic_write_segments_max;
    unsigned    stx_dio_read_offset_align;
    unsigned    stx_atomic_write_unit_max_opt;
    unsigned    __spare2[1];
    unsigned long long  __spare3[8];    /* Spare space for future expansion */
};

int statx(int, const char *__restrict, int, unsigned, struct statx *__restrict);
#endif
#ifdef __cplusplus
}
#endif
#endif
