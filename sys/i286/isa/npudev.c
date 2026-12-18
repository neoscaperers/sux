#include <sys/autoconf.h>

#if CONFIG_FPU == 1
#include <machine/device.h>
#include <sys/hwdevice.h>
#include <machine/spl.h>
#include <machine/io.h>

extern int _detectfpu();

int npx_query(struct hwdevice* dev) {
    return _detectfpu();
}

int npx_attach(struct hwdevice* dev) {
    return 0;
}

int npx_detach(struct hwdevice* dev) {
    return 0;
}

static struct hwdevops npx_devops = {
    &npx_query, &npx_attach, &npx_detach
};

void npx_intr(struct intstate* state, int irq) {
    outb(0xf0, 0);
}

static struct machdevparam dev_npx_param = {
    0xf0, 13, -1, &npx_intr, IPL_NOASSIGN 
};

REGISTER_DEVICE(npxdev, npx, -1, &dev_npx_param, &npx_devops, mainbus);
#endif /* CONFIG_FPU */