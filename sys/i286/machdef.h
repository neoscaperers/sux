#include <sys/coredef.h>

/* required definitions */
#ifndef _ASM

/*
 *  define a far pointer
 */
#define FARPTR(t, n) \
    __far t* n

/*
 *  ensure a far pointer is in memory
 */
#define BRINGFORTH(p)

/*
 *  return the base pointer value of the far pointer
 */
#define DEREF(p) \
    (p)

typedef int register_t;

struct regstate {
};

#define MMMODE_COMB     0
#define MMMODE_SPLIT    1
struct pcb {
    int mmmode;
    int stacksz;
};

struct tcb {
    struct regstate state;
};

extern long jiffies;
extern long memsize;
extern int incritical;

extern void wait(void);
extern void halt(void);
extern void kernmain(void);
extern int entercritical(void);
extern void exitcritical(int state);

#endif /*_ASM*/

#define ENDIAN      ENDIAN_LITTLE
#define KSTKSZ      256
#define SEGSIZE     -1
#define HZ          60
#define PTRBASE     16
#define PTRPAD      4
#define LPTRPAD     8

/* machine-specific definitions */

#ifndef _ASM

struct intstate {
};

extern void inittrap(void);

#endif /*_ASM*/