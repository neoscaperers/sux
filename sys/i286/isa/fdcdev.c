#include <sys/autoconf.h>
#include <machine/device.h>
#include <machine/io.h>
#include <machine/spl.h>
#include <machine/fd.h>
#include <sys/hwdevice.h>

int fdc_query(struct hwdevice* dev) {
    return 0;
}

int fdc_attach(struct hwdevice* dev) {
    return 0;
}

int fdc_detach(struct hwdevice* dev) {
    return 0;
}

void fdc_interrupt(struct intstate* state, int irq) {

}

static struct hwdevops fdc_devops = {
    &fdc_query, &fdc_attach, &fdc_detach
};


static struct machdevparam dev_fdc_param = {
    FD_BASE, FD_IRQ, FD_DRQ, &fdc_interrupt, IPL_BIO
};


REGISTER_DEVICE(fdcdev, fdc, -1, &dev_fdc_param, &fdc_devops, isa);