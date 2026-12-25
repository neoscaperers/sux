#include <sys/alloc.h>

unsigned int mpalloc(FARARG(struct map, mp), unsigned int clicks) {
    unsigned int a;
    FARPTR(struct map, bp);

    BRINGFORTH(mp);

    for (ASSIGN(bp, mp); DEREF(bp)->size; DEREF(bp)++) {
        if (DEREF(bp)->size >= clicks) {
            a = DEREF(bp)->addr;
            DEREF(bp)->addr += clicks;
            
            if ((DEREF(bp)->size -= clicks) == 0) {
                while (((DEREF(bp) - 1)->size = DEREF(bp)->size) != 0) {
                    DEREF(bp)++;
                    (DEREF(bp) - 1)->addr = DEREF(bp)->addr;
                }
            }
            
            return a;
        }
    }

    return 0;
}

void mpfree(FARARG(struct map, mp), unsigned int clicks, unsigned int blk) {
    unsigned int a, t;
    FARPTR(struct map, bp);

    a = blk;

    for (ASSIGN(bp, mp); DEREF(bp)->addr <= a && DEREF(bp)->size != 0; DEREF(bp)++);

    if (DEREF(bp) > DEREF(mp) && (DEREF(bp) - 1)->addr + (DEREF(bp) - 1)->size == a) {
        (DEREF(bp) - 1)->size += clicks;

        if (a + clicks == DEREF(bp)->addr) {
            (DEREF(bp) - 1)->size += DEREF(bp)->size;
            while (DEREF(bp)->size) {
                DEREF(bp)++;
                (DEREF(bp) - 1)->addr = DEREF(bp)->addr;
                (DEREF(bp) - 1)->size = DEREF(bp)->size;
            }
        }
    } else {
        if (a + clicks == DEREF(bp)->addr && DEREF(bp)->size) {
            DEREF(bp)->addr -= clicks;
            DEREF(bp)->size += clicks;
        } else if (clicks) {
            while ((clicks = t) != 0) {
                t = DEREF(bp)->addr;
                DEREF(bp)->addr = a;
                a = t;
                t = DEREF(bp)->size;
                DEREF(bp)->size = clicks;
                DEREF(bp)++;
            }
        }
    }
}