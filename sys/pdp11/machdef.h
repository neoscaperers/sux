/* required definitions */
#ifndef _ASM

typedef int register_t;

struct regstate {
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

/*
 * pointer to allocated memory
 */
struct externptr {
    int ovlid;
    void* ptr;
};

#define OVERLAY(var, exptr) \
    var = curdovl; \
    loadovld((exptr)->ovlid)

#define RESTOREOVL(var) \
    loadovld(var)

#define MMMODE_COMB     0
#define MMMODE_SPLIT    1
#define PCB_8KBSTACK    0
#define PCB_16KBSTACK   1
struct pcb {
    int mmmode;
    int stacksz;
    struct segstate segments;
};

struct tcb {
    struct regstate state;
    int stackpar[2];
    int stackpdr[2];
    unsigned kstackptr;
    int kstackindx;
};

extern long jiffies;
extern long memsize;
extern int incritical;

extern void wait(void);
extern void halt(void);

/* 
 * raise priority level to 7, save previous priority level
 * use this when managing overlays[*] or dealing w/ memory management on the kernel's address space
 * [*changing the current kernel data/text overlay doesn't need critical sections, as interrupt code will properly save and restore it]
 * do not use the console inside a critical section. you will hang the system.
 */
extern int entercritical(void);

/* restore priority level */
extern void exitcritical(int state);

#endif /*_ASM*/

#define KSTKSZ      256
#define SEGSIZE     8192
#define HZ          60
#define PTRBASE     8
#define PTRPAD      6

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
    int dovl;
    int iovl;
    int r0;
    int r1;
    int r2;
    int r3;
    int r4;
    int r5;
    int pc;
    int psw;
};

#define MAXOVLS         16

/* overlays apply to I/D pages 2-5 on the pdp-11, interrupt code will ensure a given overlay is present */
#define OVLMODE_TEXT    0
#define OVLMODE_DATA    1
struct ovldef {
    int mode;
    int nr;
    int ovllen;
    int pars[4];
    int pdrs[4];
};

extern struct ovldef iovls[MAXOVLS];
extern struct ovldef dovls[MAXOVLS];
extern int curiovl;
extern int curdovl;

extern void initovl(void);
extern void initkw11(void);
extern void inittrap(void);
extern void loadovl(struct ovldef* ovl);
extern void loadovld(int ovl);
extern void loadovli(int ovl);
#endif /*_ASM*/