#include <sys/autoconf.h>

#if CONFIG_COMDEVS == 1
#include <machine/device.h>
#include <machine/io.h>
#include <machine/spl.h>
#include <sys/hwdevice.h>

int com_query(struct hwdevice* dev) {
    int port = dev->devparam->ioport;

    outb(port + 1, 0x00);
    outb(port + 3, 0x80);
    outb(port + 0, 0x03);
    outb(port + 1, 0x00);
    outb(port + 3, 0x03);
    outb(port + 2, 0xc7);
    outb(port + 4, 0x0b);
    outb(port + 4, 0x1e);
    outb(port + 0, 0xae);
    if (inb(port + 0) != 0xae)
        return 1;
    
    outb(port + 4, 0x0f);
    return 0;
}

int com_attach(struct hwdevice* dev) {
    return 0;
}

int com_detach(struct hwdevice* dev) {
    return 0;
}

void com_interrupt(struct intstate* state, int irq) {

}

static struct hwdevops com_devops = {
    &com_query, &com_attach, &com_detach
};

#if CONFIG_COM3 == 1
static struct machdevparam dev_com3_param = {
    CONFIG_COM3_PORT, CONFIG_COM3_IRQ, -1, &com_interrupt, IPL_TTY
};

REGISTER_DEVICE(com3dev, com, 3, &dev_com3_param, &com_devops, isa, 1);
#endif /* CONFIG_COM3 */

#if CONFIG_COM2 == 1
static struct machdevparam dev_com2_param = {
    CONFIG_COM2_PORT, CONFIG_COM2_IRQ, -1, &com_interrupt, IPL_TTY
};

REGISTER_DEVICE(com2dev, com, 2, &dev_com2_param, &com_devops, isa, 1);
#endif /* CONFIG_COM2 */

#if CONFIG_COM1 == 1
static struct machdevparam dev_com1_param = {
    CONFIG_COM1_PORT, CONFIG_COM1_IRQ, -1, &com_interrupt, IPL_TTY
};

REGISTER_DEVICE(com1dev, com, 1, &dev_com1_param, &com_devops, isa, 1);
#endif /* CONFIG_COM1 */

#if CONFIG_COM0 == 1
static struct machdevparam dev_com0_param = {
    CONFIG_COM0_PORT, CONFIG_COM0_IRQ, -1, &com_interrupt, IPL_TTY
};

REGISTER_DEVICE(com0dev, com, 0, &dev_com0_param, &com_devops, isa, 1);
#endif /* CONFIG_COM0 */
#endif /* CONFIG_COMDEVS */