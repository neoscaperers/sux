#ifndef _ALLOC_H
#define _ALLOC_H
#include <machine/farptr.h>

struct map {
    unsigned int size;
    unsigned int addr;
};

EXTERNFAR(struct map, coremap);
extern unsigned int coresize;

unsigned int mpalloc(FARARG(struct map, mp), unsigned int clicks);
void mpfree(FARARG(struct map, mp), unsigned int clicks, unsigned int blk);

#endif /*_ALLOC_H*/