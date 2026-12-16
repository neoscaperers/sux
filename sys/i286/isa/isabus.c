#include <machine/device.h>
#include <sys/cons.h>
#include <sys/autoconf.h>
#include <sys/hwdevice.h>

/*
 * These are linker symbols defined in link.ld.
 */
extern char _devlist_isa_begin[];
extern char _devlist_isa_end[];

int isa_query(struct hwbus* bus) {
    struct hwdevice* devices = (void*)_devlist_isa_begin;
    int nrdev = ((int)((int)&_devlist_isa_end - (int)&_devlist_isa_begin) / sizeof(struct hwdevice));
    int i;

    for (i = 0; i < nrdev; i++) {
        if (!devices[i].ops->query(&devices[i])) {
            if (devices[i].ops->attach(&devices[i])) {
                if (devices[i].unit == -1)
                    printf("%s attach failed on bus %s\n", devices[i].name, bus->name);
                else
                    printf("%s%d attach failed on bus %s\n", devices[i].name, devices[i].unit, bus->name);
                bus->nfailed++;
                continue;
            }
            if (devices[i].unit == -1)
                printf("%s", devices[i].name);
            else
                printf("%s%d", devices[i].name, devices[i].unit);
            printf(" at 0x%04x ", devices[i].devparam->ioport);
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
                printf("%s query failed on bus %s\n", devices[i].name, bus->name);
            else
                printf("%s%d query failed on bus %s\n", devices[i].name, devices[i].unit, bus->name);
            bus->nfailed++;
        }
    }

    return 0;
}

REGISTER_BUS(isa, &isa_query);