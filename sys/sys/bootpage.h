#define BP_VERSION  1
#define BP_CLLEN    256

#ifndef _ASM

#ifdef _KERN
#include "bootpage.h"
#else
#include <sys/bootpage.h>
#endif /*_KERN*/

struct bootpage {
    char bp_magic[8];
    u32_t bp_flags;
    u16_t bp_version;
    u16_t bp_cmdline_len;
    u16_t bp_cmdline_off;

    /* to the bootloader: write to these fields below before passing control */
    u16_t bpin_cmdline_len;
};

#endif /*_ASM*/