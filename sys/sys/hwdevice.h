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
    int type;
    int unit;
    int alive;
    struct machdevparam* devparam;
    struct hwdevops* ops;
};

#define REGISTER_DEVICE(id, n, u, dp, op, bus) \
    static const struct hwdevice dev_##id __attribute__((used, section(".devlist."#bus))) = { \
        .name = #n, \
        .unit = u, \
        .devparam = dp, \
        .ops = op, \
        .alive = 0 \
    }

struct hwbus {
    const char* name;
    int nattached;
    int nattachfailed;
    int nqueryfailed;

    int (*init)(struct hwbus*);
    int (*query)(struct hwbus*);
};

#define REGISTER_BUS(n, i, q) \
    static const struct hwbus bus_##n __attribute__((used, section(".buslist"))) = { \
        .name = #n, \
        .init = i, \
        .query = q \
    }

void probe(void);

#endif /*_HWDEVICE_H*/