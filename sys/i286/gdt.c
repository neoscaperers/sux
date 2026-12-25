#include <machine/machdef.h>
#include <sys/autoconf.h>

extern struct descriptor _gdt[];

int allocgdt(void) {
    int i;

    for (i = 4; i < CONFIG_NGDT; i++) {
        if (_gdt[i].flags & GDT_PRESENT)
            continue;
        return i;
    }
}

int newseg(long base, int limit, int prot) {
    int seg = allocgdt();

    if (!seg)
        return 0;

    _gdt[seg].limit = limit;
    _gdt[seg].base0 = (u16_t)(base & 0xffff);
    _gdt[seg].base1 = (u8_t)(base >> 16);
    _gdt[seg].flags = prot;
    
    return seg;
}

