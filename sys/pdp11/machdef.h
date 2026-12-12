#include <sys/coredef.h>

/* required definitions */
#ifndef _ASM

/*
 *  define a far pointer
 */
#define FARPTR(t, n) \
    struct { unsigned par; t* ptr; } n

/*
 *  ensure a far pointer is in memory
 */
#define BRINGFORTH(p) \
    *((volatile short*)KDSAB + (5 * 2)) = (p).par; \
    *((volatile short*)KDSDB + (5 * 2)) = 077406

/*
 *  return the base pointer value of the far pointer
 */
#define DEREF(p) \
    ((p).ptr)

typedef int register_t;

struct regstate {
    register_t wpar;
    register_t r0;
    register_t r1;
    register_t r2;
    register_t r3;
    register_t r4;
    register_t r5;
    register_t sp;
    register_t pc;
    register_t psw;
};

struct segstate {
    union {
        struct {
            int pars[8];
            int pdrs[8];
        } comb;
        struct {
            int ipars[8];
            int ipdrs[8];
            int dpars[8];
            int dpdrs[8];
        } split;
    } segments;
};

#define MMMODE_COMB     0
#define MMMODE_SPLIT    1
#define PCB_8KBSTACK    0
#define PCB_16KBSTACK   1
struct pcb {
    int mmmode;
    int stacksz;
    struct segstate segments;
    unsigned kstackptr;
    int kstackindx;
};

struct tcb {
    struct regstate state;
    int stackpar[2];
    int stackpdr[2];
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

#define ENDIAN      ENDIAN_PDP
#define KSTKSZ      256
#define SEGSIZE     8192
#define HZ          60
#define PTRBASE     8
#define PTRPAD      6
#define LPTRPAD     8

/* machine-specific definitions */

#define PRIO(n) (n << 5)

/* device CSRs */

/* PDP-11/70 memory size register */
#define LOWSZ   0177760

/* PSW + hardware memory management CSRs */
#define PSW     0177776
#define SSR0    0177572
#define SSR1    0177574
#define SSR2    0177576
#define SSR3    0177516

/* 
 * Supervisor PARs/PDRs
 */
#define SISDB   0172200 /* I space PDR */
#define SDSDB   0172220 /* D space PDR */
#define SISAB   0172240 /* I space PAR */
#define SDSAB   0172260 /* D space PAR */

/*
 * Kernel PARs/PDRs
 */
#define KISDB   0172300 /* I space PDR */
#define KDSDB   0172320 /* D space PDR */
#define KISAB   0172340 /* I space PAR */
#define KDSAB   0172360 /* D space PAR */

/*
 * User PARs/PDRs
 */
#define UISDB   0177600 /* I space PDR */
#define UDSDB   0177620 /* D space PDR */
#define UISAB   0177640 /* I space PAR */
#define UDSAB   0177660 /* D space PAR */

/*
 * DL11 CSRs
 */
#define RCSR    0177560
#define RBUF    0177562
#define XCSR    0177564
#define XBUF    0177566
#define LKS     0177546
#define CONVEC  0060
#define XMITVEC 0064
#define CLKVEC  0100

/*
 * RK11 CSRs
 */
#define RKDS    0177400
#define RKER    0177402
#define RKCS    0177404
#define RKWC    0177406
#define RKBA    0177410
#define RKDA    0177412
#define RKDB    0177416

/*
 * Trap vectors
 */
#define TRPBUS  000004
#define TRPILL  000010
#define TRPBPT  000014
#define TRPIOT  000020
#define TRPPWR  000024
#define TRPEMT  000030
#define TRPSYS  000034
#define TRPMMU  000250

#ifndef _ASM

struct intstate {
    int wpar;
    int r0;
    int r1;
    int r2;
    int r3;
    int r4;
    int r5;
    int pc;
    int psw;
};

extern void initkw11(void);
extern void inittrap(void);

#endif /*_ASM*/