#include <sys/machdef.h>
    .text
    .even
    .globl _pdp11_entry
    .extern _startup
    .extern _kernmain
/*
 *  -BOOT STATE-
 *  we start in kernel mode, I/O page mapped to page 7 (0 inclusive), stack mapped to page 6
 *  stack page must be an empty page right after the end of the kernel
 *  the kernel should be loaded contiguously at the start of memory, as we use all the memory after the stack page
 *  -REGISTER STATE-
 *  R0 - size of memory in 8KB increments
 *  SP - 160000/0xE000
 */
_pdp11_entry:
    mov r0, -(sp)
    jsr pc, _startup
    spl $0
    jsr pc, _kernmain
.loop:
    jsr pc, _wait
    br .loop

    .globl _wait
_wait:
    spl $0
    wait
    rts pc

    .globl _halt
_halt:
    halt

    .extern _incritical
    .globl _entercritical
_entercritical:
    mov @$PSW, r0
    mov $1, _incritical
    spl $7
    rts pc

    .globl _exitcritical
_exitcritical:
    mov 2(sp), @$PSW
    clr _incritical
    rts pc

    .data
    .even
    .globl _vecbase
_vecbase:
    .skip 512

/* reserve 8kb space for the window */ 
    .org 0xA000
    .skip 8192