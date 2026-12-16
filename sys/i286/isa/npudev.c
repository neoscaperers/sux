#include <machine/device.h>
#include <sys/autoconf.h>
#include <sys/hwdevice.h>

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

static struct machdevparam dev_npx_param = {
    0xf0, 13, -1
};

REGISTER_DEVICE(npxdev, npx, -1, &dev_npx_param, &npx_devops, isa);