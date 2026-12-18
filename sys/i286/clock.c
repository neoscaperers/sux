#include <machine/machdef.h>
#include <sys/clock.h>

void x86_clock(struct intstate* state, int irq) {
    (void)irq;
    hardclock((struct clockframe*)state);
}