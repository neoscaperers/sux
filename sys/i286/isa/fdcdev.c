#include <sys/autoconf.h>
#include <machine/device.h>
#include <machine/io.h>
#include <machine/spl.h>
#include <machine/fd.h>
#include <sys/types.h>
#include <sys/hwdevice.h>
#include <sys/cons.h>

const char* sizenames[16] = {
    "<none>",
    "360 KB 5.25\"",
    "1.2 MB 5.25\"",
    "720 KB 3.5\"",
    "1.44 MB 3.5\"",
    "2.88 MB 3.5\"",
    "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>", "<invalid>"
};

const u32_t sizes[6] = {368640L, 1228800L, 737280L, 1474560L, 2949120L}; 

static struct {
    int avail;
    int sizeindx;
    u32_t size;
    int datarate;
    int cyl;
    int heads;
    int sects;
    char cmdbuf[16];
    int cmdindx;
} fddev[2];

static int selected = 0;
static int waitingforcmd = 0;

static int fdinit(int unit, int type) {
    if (type == 0)
        return 1;

    selected = unit + 1;
    printf("fdc: fd%d: %s\n", unit, sizenames[type]);


    return 0;
}

static char sendcmd(char cmd) {
    while ((inb(FD_BASE + FD_MSR) & 0xc0) != 0x80);
    waitingforcmd = 1;
    outb(FD_BASE + FD_FIFO, cmd);
    while (((inb(FD_BASE + FD_MSR) & 0x80) != 0x80) || !waitingforcmd);
    waitingforcmd = 0; /* just incase */
    iowait();
    return inb(FD_BASE + FD_FIFO);
}

int fdc_query(struct hwdevice* dev) {
    /*char fdsizes;
    int version;
    
    outb(0x70, 0x10);
    iowait();
    fdsizes = inb(0x71);

    outb(FD_BASE + FD_DOR, 8);
    iowait();
    version = (unsigned char)sendcmd(CMD_VERSION);
    iowait();
    printf("fdc: version 0x%02x\n", version);

    if ((fddev[0].avail = fdinit(0, fdsizes >> 4)))
        printf("fdc: fd0: failed to attach\n");
    if ((fddev[1].avail = fdinit(1, fdsizes & 15)))
        printf("fdc: fd1: failed to attach\n");
    */
    return 0;
}

int fdc_attach(struct hwdevice* dev) {
    return 0;
}

int fdc_detach(struct hwdevice* dev) {
    return 0;
}

void fdc_interrupt(struct intstate* state, int irq) {
    if (waitingforcmd == 1) {
        waitingforcmd = 0;
        return;
    }
}

static struct hwdevops fdc_devops = {
    &fdc_query, &fdc_attach, &fdc_detach
};


static struct machdevparam dev_fdc_param = {
    FD_BASE, FD_IRQ, FD_DRQ, &fdc_interrupt, IPL_BIO
};


REGISTER_DEVICE(fdcdev, fdc, -1, &dev_fdc_param, &fdc_devops, isa, 0);