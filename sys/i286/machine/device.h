#ifndef _MACHDEVICE_H
#define _MACHDEVICE_H

struct intstate;

struct machdevparam {
    int ioport;
    int irq;
    int drq;
    void (*intr)(struct intstate*, int);
    int spl;
};

#endif /*_MACHDEVICE_H*/