#ifndef _MULTIBOOT_H
#define _MULTIBOOT_H
#include <stdint.h>

typedef uint8_t     mb_u8_t;
typedef uint16_t    mb_u16_t;
typedef uint32_t    mb_u32_t;
typedef uint64_t    mb_u64_t;

struct mb_module_entry {
    mb_u32_t mod_start;
    mb_u32_t mod_end;
    const char* cmdline;
    mb_u32_t pad;
};

struct mb_header {
    mb_u32_t flags;
    mb_u32_t mem_lower;
    mb_u32_t mem_upper;
    mb_u32_t boot_dev;
    const char* cmdline;
    mb_u32_t num_mods;
    struct mb_module_entry* mods;
    mb_u32_t reserved[4];
    /* We care not for anything else beyond this. */
};

#endif /*_MULTIBOOT_H*/