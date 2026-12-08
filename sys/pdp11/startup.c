#include <sys/cons.h>
#include "io.h"
#include "machdef.h"

long memsize;
int incritical;

void startup(int memsz) {
    unsigned stack_base;
    unsigned curovl;
    initovl();
    inittrap();
    initkw11();
    
    memsize = (long)memsz << 13;
    incritical = 0;

    if (consoledev.cn_probe(&consoledev) == 0) {
        consoledev.cn_init(&consoledev);
    }

    /* init our page allocator */
    stack_base = UNIBUS_READ_WORD(KDSAB + (7 * 2));
    stack_base++;
    
}

