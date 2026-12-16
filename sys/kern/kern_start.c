#include <machine/machdef.h>
#include <sys/hwdevice.h>
#include <sys/cons.h>

void kernmain(void) {
    printf("mem = %dk\r\n", (int)(memsize / 1024));
    probe();
}