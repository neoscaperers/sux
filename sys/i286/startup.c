#include <sys/cons.h>
#include <machine/machdef.h>

long jiffies;
long memsize;

extern int _cpuinfo;

void startup(int lomem, int himem) {
    memsize = ((long)lomem * 1024) + ((long)himem * 1024);

    if (!consoledev.cn_probe(&consoledev)) {
        consoledev.cn_init(&consoledev);
    }

    if (_cpuinfo & 1) {
        printf("warning: 16-bit kernel on 32-bit cpu\r\n");
    }

}