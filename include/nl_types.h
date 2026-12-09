#ifndef __NL_TYPES_H
#define __NL_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

typedef const struct __catalogue *nl_catd;
typedef int nl_item;

#define NL_SETD 0
#define NL_CAT_LOCALE 1
int catclose(nl_catd);
char *catgets(nl_catd, int, int, const char *);
nl_catd catopen(const char *, int);

#ifdef __cplusplus
}
#endif
#endif
