#include <sys/cons.h>
#include <sys/machdef.h>

long memsize;
int incritical;

void startup(int memsz) {
    initovl();
    inittrap();
    initkw11();
    
    memsize = (long)memsz << 13;
    incritical = 0;

    if (consoledev.cn_probe(&consoledev) == 0) {
        consoledev.cn_init(&consoledev);
    }

    printf("avail mem\t= %dk\r\n", memsz << 3);
}

