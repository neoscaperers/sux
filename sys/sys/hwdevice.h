#ifndef _HWDEVICE_H
#define _HWDEVICE_H
#include <machine/device.h>

struct hwdevice;

struct hwdevops {
    int (*query)(struct hwdevice*);
    int (*attach)(struct hwdevice*);
    int (*detach)(struct hwdevice*);
};

struct hwdevice {
    const char* name;
    int unit;
    struct machdevparam* devparam;
    struct hwdevops* ops;
};

#define REGISTER_DEVICE(id, n, u, dp, op, bus) \
    static const struct hwdevice dev_##id __attribute__((used, section(".devlist."#bus))) = { \
        .name = #n, \
        .unit = u, \
        .devparam = dp, \
        .ops = op \
    }

struct hwbus {
    const char* name;
    int nattached;
    int nfailed;

    int (*query)(struct hwbus*);
};

#define REGISTER_BUS(n, q) \
    static const struct hwbus bus_##n __attribute__((used, section(".buslist"))) = { \
        .name = #n, \
        .query = q \
    }

void probe(void);

#endif /*_HWDEVICE_H*/