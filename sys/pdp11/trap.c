#include <sys/machdef.h>
#include <sys/cons.h>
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
    INSTALL_INTVEC(TRPBUS, vector_bus, PRIO(0));
    INSTALL_INTVEC(TRPILL, vector_ill, PRIO(0));
    INSTALL_INTVEC(TRPBPT, vector_bpt, PRIO(0));
    INSTALL_INTVEC(TRPIOT, vector_iot, PRIO(0));
    INSTALL_INTVEC(TRPPWR, vector_pwr, PRIO(0));
    INSTALL_INTVEC(TRPEMT, vector_emt, PRIO(0));
    INSTALL_INTVEC(TRPSYS, vector_sys, PRIO(0));
    INSTALL_INTVEC(TRPMMU, vector_mmu, PRIO(0));
    UNIBUS_WRITE_WORD(SSR0, 1 | (1 << 9));
}

void trap_bus(struct intstate* state) {
    puts("bus fault\r\n");
    while (1);
}

void trap_ill(struct intstate* state) {
    puts("illegal insn\r\n");
    while (1); 
}

void trap_bpt(struct intstate* state) {
    puts("breakpoint\r\n");
    while (1);
}

void trap_iot(struct intstate* state) {
    puts("io trap\r\n");
    while (1);
}

void trap_pwr(struct intstate* state) {
    puts("power fault\r\n");
    while (1);
}

void trap_emt(struct intstate* state) {
    puts("emt fault\r\n");
    while (1);
}

void trap_sys(struct intstate* state) {
    puts("sys exception\r\n");
    while (1);
}

void trap_mmu(struct intstate* state) {
    halt();
}