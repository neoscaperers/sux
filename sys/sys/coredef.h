/* do not include directly -- include machdef.h to use these */

#define ENDIAN_LITTLE   1234
#define ENDIAN_BIG      4321
#define ENDIAN_PDP      3412

/*
 * No MMU for this port.
 * Unimplemented.
 */
#define MMU_NONE        0

/*
 * Bank-switching techniques in place of an MMU.
 * Unimplemented.
 */
#define MMU_BANKED      1

/*
 * MMU supports a physically contiguous resizable segmented address space. e.g. i286.
 */
#define MMU_SEGMENTED   2

/*
 * MMU supports a paged virtual address space. e.g. x86
 */
#define MMU_PAGED       3

/*
 * MMU supports PDP-11 like memory management. e.g. pdp11
 * Although the PDP-11 uses a segmented memory management scheme, it divides the address space up into relocatable regions in a fashion akin to paging.
 */
#define MMU_PDP         4

/*
 * No MMU for this port, although it contains a MPU. (memory protection unit)
 */
#define MMU_MPU         5