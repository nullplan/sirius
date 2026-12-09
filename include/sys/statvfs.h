#ifndef __SYS_STATVFS_H
#define __SYS_STATVFS_H

#include <sirius/types/fsblkcnt_t.h>
#include <sirius/types/fsfilcnt_t.h>
#include <sirius/features.h>

#ifdef __cplusplus
extern "C" {
#endif

struct statvfs {
    unsigned long __NSG(f_type);
    unsigned long f_bsize;
    unsigned long long f_blocks, f_bfree, f_bavail, f_files, f_ffree;
    unsigned long f_fsid;
    int __pad;
    unsigned long f_namemax;
    unsigned long f_frsize;
    unsigned long f_flag;
    long __space[4];
    unsigned long long f_favail;
};

#define ST_RDONLY       0x0001
#define ST_NOSUID       0x0002
#define ST_NODEV        0x0004
#define ST_NOEXEC       0x0008
#define ST_SYNCHRONOUS  0x0010
#define ST_VALID        0x0020
#define ST_MANDLOCK     0x0040
#define ST_NOATIME      0x0400
#define ST_NODIRATIME   0x0800
#define ST_RELATIME     0x1000
#define ST_NOSYMFOLLOW  0x2000

int fstatvfs(int, struct statvfs *);
int statvfs(const char *__restrict, struct statvfs *__restrict);
#ifdef __cplusplus
}
#endif
#endif
