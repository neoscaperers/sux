#ifndef _MACHIO_H
#define _MACHIO_H

static inline void outb(short port, unsigned char val) {
    asm volatile ( "outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
}

static inline unsigned char inb(short port) {
    unsigned char ret;
    asm volatile ( "inb %w1, %b0" : "=a"(ret) : "Nd"(port) : "memory");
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

#define PIT_HZ          1193181L

#endif /*_MACHIO_H*/