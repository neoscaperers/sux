#include <machine/device.h>
#include <machine/spl.h>
#include <machine/io.h>
#include <sys/cons.h>
#include <sys/autoconf.h>
#include <sys/hwdevice.h>

/*
 * These are linker symbols defined in link.ld.
 */
extern char _devlist_mainbus_begin[];
extern char _devlist_mainbus_end[];
#if CONFIG_MACHINE_PC == 1
const char* busstr = "PC";
const int bustype = 0;
#elif CONFIG_MACHINE_PCXT == 1
const char* busstr = "PC/XT";
const int bustype = 1;
#elif CONFIG_MACHINE_PCAT == 1
const char* busstr = "PC/AT";
const int bustype = 2;
#elif CONFIG_MACHINE_PS2 == 1
const char* busstr = "PS/2";
const int bustype = 3;
#endif /* CONFIG_MACHINE_PC */

int mainbus_query(struct hwbus* bus) {
    struct hwdevice* devices = (void*)_devlist_mainbus_begin;
    int nrdev = ((int)((int)&_devlist_mainbus_end - (int)&_devlist_mainbus_begin) / sizeof(struct hwdevice));
    int i;

    printf("%s: system architecture type %s\n", bus->name, busstr);

    for (i = 0; i < nrdev; i++) {
        if (!devices[i].ops->query(&devices[i])) {
            if (devices[i].ops->attach(&devices[i])) {
                if (devices[i].unit == -1)
                    printf("%s attach failed on %s\n", devices[i].name, bus->name);
                else
                    printf("%s%d attach failed on %s\n", devices[i].name, devices[i].unit, bus->name);
                bus->nattachfailed++;
                continue;
            }
            if (devices[i].devparam->irq != -1) {
                if (installirq(devices[i].devparam->irq - 1, devices[i].devparam->intr)) {
                    printf("%s failed to assign irq %d (conflict?)\n", devices[i].name, devices[i].devparam->irq);
                }
                if (devices[i].devparam->spl != IPL_NOASSIGN) {
                    assignmask(devices[i].devparam->spl, devices[i].devparam->irq);
                }
            }

            if (devices[i].unit == -1)
                printf("%s ", devices[i].name);
            else
                printf("%s%d ", devices[i].name, devices[i].unit);
            if (devices[i].devparam->ioport != -1)
                printf("at 0x%04x ", devices[i].devparam->ioport);
            if (devices[i].devparam->irq != -1) {
                printf("irq %d ", devices[i].devparam->irq);
            }

            if (devices[i].devparam->drq != -1) {
                printf("drq %d ", devices[i].devparam->drq);
            }

            bus->nattached++;
            printf("on %s\n", bus->name);
        } else {
            if (devices[i].unit == -1)
                printf("%s no response on %s\n", devices[i].name, bus->name);
            else
                printf("%s%d no response on %s\n", devices[i].name, devices[i].unit, bus->name);
            bus->nqueryfailed++;
        }
    }

    return 0;
}

int mainbus_init(struct hwbus* bus) {
    return 0;
}

REGISTER_BUS(mainbus, &mainbus_init, &mainbus_query);