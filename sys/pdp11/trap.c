#include <sys/machdef.h>
#include "io.h"

extern void vector_bus(void);
extern void vector_ill(void);
extern void vector_bpt(void);
extern void vector_iot(void);
extern void vector_pwr(void);
extern void vector_emt(void);
extern void vector_sys(void);
extern void vector_mmu(void);

void inittrap(void) {
    INSTALL_INTVEC(TRPBUS, vector_bus, PRIO(3));
    INSTALL_INTVEC(TRPILL, vector_ill, PRIO(3));
    INSTALL_INTVEC(TRPBPT, vector_bpt, PRIO(3));
    INSTALL_INTVEC(TRPIOT, vector_iot, PRIO(3));
    INSTALL_INTVEC(TRPPWR, vector_pwr, PRIO(7));
    INSTALL_INTVEC(TRPEMT, vector_emt, PRIO(3));
    INSTALL_INTVEC(TRPSYS, vector_sys, PRIO(2));
    INSTALL_INTVEC(TRPMMU, vector_mmu, PRIO(3));
    UNIBUS_WRITE_WORD(SSR0, 1 | (1 << 9));
}

/*
 * polled console output for trap reporting: touches the DL11 CSRs directly
 * so it works at any priority level without the console lock or interrupts
 */
static void trap_putc(char c) {
    while (!(UNIBUS_READ_WORD(XCSR) & 0x80))
        ;
    UNIBUS_WRITE_BYTE(XBUF, c);
}

static void trap_puts(const char* s) {
    while (*s)
        trap_putc(*s++);
}

static void trap_putx(unsigned int n) {
    static const char* digits = "0123456789abcdef";
    int shift;
    for (shift = 12; shift >= 0; shift -= 4)
        trap_putc(digits[(n >> shift) & 0xf]);
}

static void trap_report(const char* name, struct intstate* state) {
    trap_puts(name);
    trap_puts(" pc=");
    trap_putx((unsigned int)state->pc);
    trap_puts(" psw=");
    trap_putx((unsigned int)state->psw);
    trap_puts("\r\n");
}

void trap_bus(struct intstate* state) {
    trap_report("bus", state);
    halt();
}

void trap_ill(struct intstate* state) {
    trap_report("ill", state);
    halt();  
}

void trap_bpt(struct intstate* state) {
    trap_report("bpt", state);
    halt();
}

void trap_iot(struct intstate* state) {
    trap_report("iot", state);
    halt();
}

void trap_pwr(struct intstate* state) {
    trap_report("pwr", state);
    halt();
}

void trap_emt(struct intstate* state) {
    trap_report("emt", state);
    halt();
}

void trap_sys(struct intstate* state) {
    trap_report("sys", state);
    halt();
}

void trap_mmu(struct intstate* state) {
    trap_report("mmu", state);
    halt();
}