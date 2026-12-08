#include <sys/machdef.h>
#include <sys/cons.h>

void kernmain(void) {
    printf("mem = %dk\r\n", (int)(memsize / 1024));
}