#ifndef _MACHSPL_H
#define _MACHSPL_H
#define IPL_NONE        0
#define IPL_SOFTCLOCK   1
#define IPL_BIO         2
#define IPL_NET         3
#define IPL_TTY         4
#define IPL_IMP         5
#define IPL_CLOCK       6
#define IPL_HIGH        7
#define IPL_NOASSIGN    8

void assignmask(int level, int mask);

#endif /*_MACHSPL_H*/