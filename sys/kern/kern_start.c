#include <machine/machdef.h>
#include <sys/hwdevice.h>
#include <sys/cons.h>

void kernmain(void) {
    printf("mem = %ld\n", memsize);
    probe();
    //splhigh();
    while (1);
}