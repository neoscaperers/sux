#ifndef _NBCONFIG_COMPAT_H_
#define _NBCONFIG_COMPAT_H_

#include <sys/types.h>
#include <sys/cdefs.h>
#include <bsd/stdlib.h>
#include <bsd/string.h>
#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <inttypes.h>
#include <sys/sysmacros.h>
#include <stdarg.h>

static inline int evasprintf(char **ret, const char *fmt, va_list ap) {
    int r = vasprintf(ret, fmt, ap);
    if (r < 0) err(1, "vasprintf");
    return r;
}

static inline int easprintf(char **ret, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = evasprintf(ret, fmt, ap);
    va_end(ap);
    return r;
}

#ifndef __RCSID
#define __RCSID(x)
#endif

#ifndef __COPYRIGHT
#define __COPYRIGHT(x)
#endif

#ifndef __dead
#define __dead __attribute__((__noreturn__))
#endif

#ifndef __printflike
#define __printflike(fmtarg, firstvararg) \
    __attribute__((__format__(__printf__, fmtarg, firstvararg)))
#endif

#ifndef __UNCONST
#define __UNCONST(a) ((void *)(unsigned long)(const void *)(a))
#endif

#ifndef devmajor_t
typedef int32_t devmajor_t;
#endif

#ifndef NODEVMAJOR
#define NODEVMAJOR ((devmajor_t)-1)
#endif

#ifndef devminor_t
typedef int32_t devminor_t;
#endif

#ifndef NODEVMINOR
#define NODEVMINOR ((devminor_t)-1)
#endif

/* NetBSD libutil ecalloc wrapper */
static inline void *ecalloc(size_t nmemb, size_t size) {
    void *p = calloc(nmemb, size);
    if (!p && nmemb && size) err(1, "calloc");
    return p;
}

/* NetBSD libutil wrappers (estrdup, emalloc, erealloc, efopen) */
static inline void *emalloc(size_t len) {
    void *p = malloc(len);
    if (!p && len) err(1, "malloc");
    return p;
}

static inline void *erealloc(void *ptr, size_t len) {
    void *p = realloc(ptr, len);
    if (!p && len) err(1, "realloc");
    return p;
}

static inline char *estrdup(const char *s) {
    char *p = strdup(s);
    if (!p) err(1, "strdup");
    return p;
}

static inline FILE *efopen(const char *p, const char *m) {
    FILE *fp = fopen(p, m);
    if (!fp) err(1, "Cannot open `%s'", p);
    return fp;
}

#endif /* _NBCONFIG_COMPAT_H_ */