#ifndef __GRP_H
#define __GRP_H

#include <sirius/types/gid_t.h>
#include <sirius/types/size_t.h>
#include <sirius/features.h>

struct group {
    char *gr_name;
    gid_t gr_gid;
    char **gr_mem;
};

struct group *getgrgid(gid_t);
int getgrgid_r(gid_t, struct group *, char *, size_t, struct group **);
struct group *getgrnam(const char *);
int getgrnam_r(const char *, struct group *, char *, size_t, struct group **);

#ifdef _XOPEN_SOURCE
void setgrent(void);
struct group *getgrent(void);
void endgrent(void);
#endif
#endif
