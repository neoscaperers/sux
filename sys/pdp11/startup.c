#include <sys/cons.h>
#include "io.h"
#include "machdef.h"

long memsize;
int incritical;

void startup(int memsz) {
    inittrap();
    initkw11();
    
    memsize = (long)memsz << 13;
    incritical = 0;

    if (!consoledev.cn_probe(&consoledev)) {
        consoledev.cn_init(&consoledev);
    }

    return;
}

