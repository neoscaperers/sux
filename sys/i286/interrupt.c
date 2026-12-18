#include <sys/autoconf.h>
#include <machine/machdef.h>
#include <machine/io.h>
#include <machine/spl.h>

static int singlepic;
extern void iowait(void);

void eoi(int irq) {
    if (irq >= 8 && !singlepic)
        outb(PICSLAVE, 0x20);
    outb(PICMASTER, 0x20);
}

void maskirq(int irq) {
    int mask;
    if (irq >= 8) {
        if (!singlepic) {
            mask = inb(PICSLAVE + PICDATA) | (1 << (irq - 8));
            iowait();
            outb(PICSLAVE + PICDATA, mask);
        }
    } else {
        mask = inb(PICMASTER + PICDATA) | (1 << irq);
        iowait();
        outb(PICMASTER + PICDATA, mask);
    }
}

void unmaskirq(int irq) {
    int mask;
    if (irq >= 8) {
        if (!singlepic) {
            mask = inb(PICSLAVE + PICDATA) & ~(1 << (irq - 8));
            iowait();
            outb(PICSLAVE + PICDATA, mask);
        }
    } else {
        mask = inb(PICMASTER + PICDATA) & ~(1 << irq);
        iowait();
        outb(PICMASTER + PICDATA, mask);
    }
}

void unassignedirq(struct intstate* state, int irq) {
    eoi(irq);
    maskirq(irq);
}

void (*x86_irq_handlers[16])(struct intstate*, int) = {
    &unassignedirq, &unassignedirq, &unassignedirq, &unassignedirq,
    &unassignedirq, &unassignedirq, &unassignedirq, &unassignedirq,
    &unassignedirq, &unassignedirq, &unassignedirq, &unassignedirq,
    &unassignedirq, &unassignedirq, &unassignedirq, &unassignedirq
};

int installirq(int irq, void (*handler)(struct intstate*, int)) {
    if (irq >= 8 && singlepic)
        return 1; /* only 8 irqs */
    x86_irq_handlers[irq] = handler;
    unmaskirq(irq); /* just incase it was masked before */
    return 0;
}

static int checkslave(void) {
    char imr;

    imr = inb(PICSLAVE + PICDATA);
    iowait();
    outb(PICSLAVE + PICDATA, 0x55);
    iowait();
    if (inb(PICSLAVE + PICDATA) == 0x55u) {
        iowait();
        outb(PICSLAVE + PICDATA, 0xAAu);
        iowait();
        if (inb(PICSLAVE + PICDATA) == 0xAAu) {
            iowait();
            outb(PICSLAVE + PICDATA, imr);
            return 0;
        }
    }

    return 1;
}

static void initpic(int single) {
    if (!single) { /* chained PICs */
        outb(PICMASTER, ICW1_INIT | ICW1_ICW4);
        iowait();
        outb(PICSLAVE, ICW1_INIT | ICW1_ICW4);
        iowait();
        outb(PICMASTER + PICDATA, 32);
        iowait();
        outb(PICSLAVE + PICDATA, 40);
        iowait();
        outb(PICMASTER + PICDATA, 1 << CASCADE_IRQ);
        iowait();
        outb(PICSLAVE + PICDATA, CASCADE_IRQ);
        iowait();
        outb(PICMASTER + PICDATA, ICW4_8086);
        iowait();
        outb(PICSLAVE + PICDATA, ICW4_8086); 
    } else { /* single PIC */

    }
}

static void initpit(void) {
    int divisor = (int)((long)PIT_HZ / HZ);
    outb(PITCMD, 0x34); /* rate generator, hi-byte/lo-byte access mode */
    iowait();
    outb(PITBASE, divisor & 0xff);
    iowait();
    outb(PITBASE, (divisor >> 8) & 0xff);
}

extern void x86_clock(struct intstate*, int);

void initint(void) {
    singlepic = checkslave();
    initpic(singlepic);
    initpit();
    installirq(0, x86_clock);
    assignmask(IPL_CLOCK, 1);
    outb(PICMASTER + PICDATA, 0);
    if (!singlepic)
        outb(PICSLAVE + PICDATA, 0);
}