#include "multiboot.h"

#define AOUT_MAGIC      0x0301
#define MINIX_COMBID    0x04100301UL
#define MINIX_SPLITID   0x04200301UL
#define MINIX_SPLITID_AHISTORICAL 0x04300301UL
#define MINIX_S_SPLITID 0x04600301UL
#define MINIX_DLLID     0x04A00301UL

struct minix_exec_hdr {
    uint32_t    type;
    uint8_t     hlen;           // 0x04
    uint8_t     reserved1;
    uint16_t    version;
    uint32_t    tseg;           // 0x08
    uint32_t    dseg;           // 0x0c
    uint32_t    bseg;           // 0x10
    uint32_t    entry;
    uint16_t    chmem;
    uint16_t    minstack;
    uint32_t    syms;
} __attribute__((packed)); 

extern void panic(void);
extern void enter(int cs, int ds, int ip) __attribute__((regparm(3)));

void* memcpy(void* dest, const void* src, uint32_t len) {
    char *d = dest;
    const char *s = src;
    while (len--)
        *d++ = *s++;
    return dest;
}

#define LOADBASE    0x9000

void load(struct mb_header* data, int magic) {
    struct minix_exec_hdr* hdr;
    int cs;
    int ds;
    if (data->num_mods == 0)
        panic();
    hdr = (struct minix_exec_hdr*)data->mods[0].mod_start;

    memcpy((void*)LOADBASE, (void*)((int)hdr + hdr->hlen), hdr->tseg);
    memcpy((void*)(LOADBASE + hdr->tseg), (void*)((int)hdr + hdr->hlen + hdr->tseg), hdr->dseg);
    
    cs = LOADBASE >> 4;
    ds = (LOADBASE + hdr->tseg) >> 4;

    enter(cs, ds, hdr->entry);

    while (1);
}