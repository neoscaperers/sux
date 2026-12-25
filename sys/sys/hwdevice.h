#ifndef _HWDEVICE_H
#define _HWDEVICE_H
#include <machine/device.h>

struct hwdevice;

struct hwdevops {
    int (*query)(struct hwdevice*);
    int (*attach)(struct hwdevice*);
    int (*detach)(struct hwdevice*);
};

#define HWSTATUS_UNPROBED   0
#define HWSTATUS_ALIVE      1
#define HWSTATUS_UNAVAIL    2

struct hwdevice {
    const char* name;
    int recfg;
    int unit;
    int status;
    struct machdevparam* devparam;
    struct hwdevops* ops;
};

#define REGISTER_DEVICE(id, n, u, dp, op, bus, r) \
    static const struct hwdevice dev_##id __attribute__((used, section(".devlist."#bus))) = { \
        .name = #n, \
        .unit = u, \
        .devparam = dp, \
        .ops = op, \
        .status = HWSTATUS_UNPROBED, \
        .recfg = r \
    }

struct hwbus {
    const char* name;
    int nattached;
    int nattachfailed;
    int nqueryfailed;
    int nreconfig;

    int (*init)(struct hwbus*);
    int (*query)(struct hwbus*);
};

#define REGISTER_BUS(n, i, q) \
    static const struct hwbus bus_##n __attribute__((used, section(".buslist"))) = { \
        .name = #n, \
        .init = i, \
        .query = q, \
        .nattached = 0, \
        .nattachfailed = 0, \
        .nqueryfailed = 0, \
        .nreconfig = 0, \
    }

void probe(void);

#endif /*_HWDEVICE_H*/