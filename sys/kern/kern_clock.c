#include <machine/machdef.h>

unsigned long jiffies = 0;

void hardclock(struct clockframe* frame) {
    jiffies++;
}