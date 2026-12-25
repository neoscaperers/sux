/* required definitions */
#ifndef _ASM
#include <sys/coredef.h>
#include <sys/autoconf.h>
#include <sys/types.h>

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
    int fpsave;
    struct fpustate fpstate;
#endif /* CONFIG_FPU */
};

extern unsigned long jiffies;
extern unsigned long memsize;

struct intstate {
    register_t oldspl;
    register_t es;
    register_t ds;
    register_t ax;
    register_t bx;
    register_t cx;
    register_t dx;
    register_t si;
    register_t di;
    register_t bp;
    register_t pad;
    register_t ip;
    register_t cs;
    register_t flags;
    register_t sp;
    register_t ss;
};

typedef struct clockframe intstate;

extern void wait(void);
extern void halt(void);
extern int splhigh(void);
extern int splclock(void);
extern int splimp(void);
extern int splbio(void);
extern int spltty(void);
extern int splnet(void);
extern int splsoftclock(void);
extern int spl0(void);
extern void splx(int);

#endif /*_ASM*/

#define ENDIAN      ENDIAN_LITTLE

#define HZ          100
#define PTRBASE     16
#define PTRPAD      4
#define LPTRPAD     8
#define CORECLICKS  8 /* 256 byte map clicks, 65,536 * 256 = 16M */
#define CSBASE      0x00000L 
#define DSBASE      0x10000L

/* machine-specific definitions */

#define IRQBASE     32
#define SYSCALLISR  0x16

#ifndef _ASM

struct trapstate {
    register_t es;
    register_t ds;
    register_t ax;
    register_t bx;
    register_t cx;
    register_t dx;
    register_t si;
    register_t di;
    register_t bp;
    register_t trapid;
    register_t ecode;
    register_t ip;
    register_t cs;
    register_t flags;
    register_t sp;
    register_t ss;
};

#define GDT_ACCESSED    1
#define GDT_READ        2
#define GDT_WRITE       2
#define GDT_CONFORM     4
#define GDT_EXPAND      4
#define GDT_CODE        8
#define GDT_SYSTEM      16
#define GDT_DPL(l)      (l << 5)
#define GDT_PRESENT     128

struct descriptor {
    u16_t limit;
    u16_t base0;
    u8_t base1;
    u8_t flags;
    u16_t reserved;
} __attribute__((packed));

extern void inittrap(void);
extern void initint(void);
extern int allocgdt(void);
extern int newseg(long, int, int);

#endif /*_ASM*/