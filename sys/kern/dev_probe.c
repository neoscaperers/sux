#include <sys/hwdevice.h>
#include <sys/cons.h>

/*
 * These are linker symbols.
 */
extern char _buslist_begin[];
extern char _buslist_end[];

/*
 * Probe hardware devices.
 */
void probe(void) {
    struct hwbus* busses = (void*)_buslist_begin;
    int nrbus = ((int)((int)&_buslist_end - (int)&_buslist_begin) / sizeof(struct hwbus));
    int i;

    for (i = 0; i < nrbus; i++) {
        if (busses[i].init(&busses[i])) {
            printf("bus %s could not initialize\n", busses[i].name);
            continue;
        }

        if (busses[i].query(&busses[i]))
            printf("bus %s query failed\n", busses[i].name);
        else
            printf("bus %s attached %d, reconfigurable %d, no response %d, attach failed %d\n", busses[i].name, busses[i].nattached, busses[i].nreconfig, busses[i].nqueryfailed, busses[i].nattachfailed);
    }
}