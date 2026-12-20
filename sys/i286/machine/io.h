#ifndef _MACHIO_H
#define _MACHIO_H

/* 
 * gcc-ia16 thinks it is appropriate to allocate the high byte of AX for in/out, despite those instructions explicitly only taking %al 
 * this ugly hack tells the compiler to recieve a higher education, and stop allocating other registers on fixed operand instructions
 */

static inline void outb(short port, unsigned char val) {
    register unsigned char v asm("al") = val;
    asm volatile ("outb %b0, %w1" : : "a"(v), "d"(port));
}

static inline unsigned char inb(short port) {
    register unsigned char ret asm("al");
    asm volatile ("inb %1, %b0" : "=a"(ret) : "d"(port));
    return ret;
}

#define IRQBASE         32
#define NIRQS           16
#define PITBASE         0x40
#define PITCMD          0x43
#define PICMASTER       0x20
#define PICSLAVE        0xA0
#define PICDATA         1
#define ICW1_ICW4	    0x01
#define ICW1_SINGLE	    0x02
#define ICW1_INTERVAL4	0x04
#define ICW1_LEVEL	    0x08
#define ICW1_INIT	    0x10
#define ICW4_8086	    0x01
#define ICW4_AUTO	    0x02
#define ICW4_BUF_SLAVE	0x08
#define ICW4_BUF_MASTER	0x0C
#define ICW4_SFNM	    0x10
#define CASCADE_IRQ     2
#define EOI             0x20

#define PIT_HZ          1193182L

extern void iowait(void);

void maskirq(int irq);
void unmaskirq(int irq);

struct intstate;

int installirq(int irq, void (*handler)(struct intstate*, int));

#endif /*_MACHIO_H*/