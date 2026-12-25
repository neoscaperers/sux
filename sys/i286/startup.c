#include <sys/cons.h>
#include <sys/util.h>
#include <sys/alloc.h>
#include <machine/machdef.h>

FARPTR(struct map, coremap);
unsigned int coresize;

unsigned long jiffies;
unsigned long memsize;

extern int _cpuinfo;
extern char _data_len[];

static void initcore(int lomem, int himem) {
    int coreseg;
    long base;

    coresize = (lomem + himem) / 16;
    coresize = (coresize < 64 ? 64 : coresize); 
    base = (((long)(DSBASE + (unsigned int)&_data_len) + (long)(coresize * sizeof(struct map))) >> CORECLICKS) + 1;

    coreseg = newseg(DSBASE + (unsigned int)&_data_len, coresize * sizeof(struct map), GDT_WRITE | GDT_SYSTEM | GDT_PRESENT);
    if (!coreseg) {
        panic("failed to init coremap segment\n");
    }

    coremap = (__far void*)((u32_t)(coreseg << 3) << 16);

    coremap[0].size = (((unsigned long)lomem * 1024) >> CORECLICKS) - ((DSBASE + (unsigned int)&_data_len) >> CORECLICKS);
    coremap[0].addr = base;
    coremap[1].size = ((unsigned long)himem * 1024) >> CORECLICKS;
    coremap[1].addr = (0x100000 >> CORECLICKS);
    coremap[2].size = 0;
    coremap[2].addr = 0;
} 

void startup(int lomem, int himem) {
    long trunc;

    inittrap();
    initint();

    if (!consoledev.cn_probe(&consoledev)) {
        consoledev.cn_init(&consoledev);
    }

    if (_cpuinfo & 1) {
        printf("warning: 16-bit kernel on 32-bit cpu\n");
    }
    
    if (himem > 15744 /* account for lower memory gap */) {
        trunc = ((long)1L << 24) - ((long)lomem * 1024);
        printf("warning: truncated upper memory to %ld (was %ld)\n", trunc + ((long)lomem) * 1024, ((long)himem * 1024) + ((long)lomem) * 1024);
        printf(" -- use a 32-bit kernel to use more than 16mb of memory\n");
        himem = (int)(trunc / 1024);
    }

    memsize = ((unsigned long)lomem * 1024) + ((unsigned long)himem * 1024);
    initcore(lomem, himem);
}