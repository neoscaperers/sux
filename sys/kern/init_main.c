#include <machine/machdef.h>
#include <sys/hwdevice.h>
#include <sys/cons.h>
#include <sys/util.h>

void main(void) {
    printf("mem = %ld\n", memsize);
    probe();
    while (1);
}