#ifndef __UTMPX_H
#define __UTMPX_H

#include <sirius/types/pid_t.h>
#include <sirius/types/struct_timeval.h>

#ifdef __cplusplus
extern "C" {
#endif
struct utmpx {
    char            ut_user[32];
    char            ut_id[32];
    char            ut_line[32];
    pid_t           ut_pid;
    short           ut_type;
    struct timeval  ut_tv;
};

#define EMPTY 0
#define BOOT_TIME 1
#define OLD_TIME 2
#define NEW_TIME 3
#define USER_PROCESS 4
#define INIT_PROCESS 5
#define LOGIN_PROCESS 6
#define DEAD_PROCESS 7

void          endutxent(void);
struct utmpx *getutxent(void);
struct utmpx *getutxid(const struct utmpx *);
struct utmpx *getutxline(const struct utmpx *);
struct utmpx *pututxline(const struct utmpx *);
void          setutxent(void);

#ifdef __cplusplus
}
#endif
#endif
