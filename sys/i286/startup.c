#include <sys/cons.h>
#include <machine/machdef.h>

unsigned long jiffies;
unsigned long memsize;

extern int _cpuinfo;

void startup(int lomem, int himem) {
    memsize = ((unsigned long)lomem * 1024) + ((unsigned long)himem * 1024);

    inittrap();
    initint();

    if (!consoledev.cn_probe(&consoledev)) {
        consoledev.cn_init(&consoledev);
    }

    if (_cpuinfo & 1) {
        printf("warning: 16-bit kernel on 32-bit cpu\r\n");
    }
    
}