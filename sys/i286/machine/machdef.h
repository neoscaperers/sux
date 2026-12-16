#include <sys/coredef.h>
#include <sys/autoconf.h>
#include <sys/types.h>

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
    register_t cs;
    register_t ds;
    register_t es;
    register_t ss;
    register_t ax;
    register_t bx;
    register_t cx;
    register_t dx;
    register_t si;
    register_t di;
    register_t bp;
    register_t sp;
    register_t flags;
};

#if CONFIG_FPU == 1
struct fpustate {
    u16_t fpcw;
    u16_t fpsw;
    u16_t fptw;
    u32_t fpip;
    u32_t fpdp;
    char regstack[80];    
};
#endif /* CONFIG_FPU */

#define MMMODE_COMB     0
#define MMMODE_SPLIT    1
struct pcb {
    int mmmode;
    int stacksz;
    struct regstate state;
#if CONFIG_FPU == 1
    struct fpustate fpstate;
#endif /* CONFIG_FPU */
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

#define HZ          100
#define SEGSIZE     -1
#define PTRBASE     16
#define PTRPAD      4
#define LPTRPAD     8

/* machine-specific definitions */

#ifndef _ASM

struct intstate {
    register_t es;
    register_t ds;
    register_t ax;
    register_t bx;
    register_t cx;
    register_t dx;
    register_t si;
    register_t di;
    register_t bp;
    register_t sp;
    register_t flags;
};

extern void inittrap(void);

#endif /*_ASM*/