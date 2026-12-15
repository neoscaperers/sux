#include <sys/bootpage.h>
    .arch i286
    .code16
    .text
    .globl _i286_entry
    .extern _startup
    .extern _kernmain

    .extern _text_size
    .extern _data_size
/*
 *  -BOOT STATE-
 *  we start in real mode (use a processor reset to get here on an i286), we initialize protected mode ourselves
 *  before we do though, we find out a little about our machine
 *  the kernel will relocate itself to the start of memory when it is finished initializing
 */
_i286_entry:
    push %cs
    push %ds
    push $0
    pop %es

    movw $_ud_handler, %es:(0x0018)
    movw %cs, %es:(0x001A)

    /* are we on a 32-bit cpu? */
    mov $1f, %dx
    clc
    .arch i386
    xor %eax, %eax
    .arch i286
1:  jc 2f
    orw $1, _cpuinfo
    .arch i386
    mov $0, %ax
    mov %ax, %fs
    mov %ax, %gs
    .arch i286
2:  mov %cs, %ax
    mov %ax, %ds
    xor %si, %si
    xor %di, %di
    movw $_text_size, %cx
    rep movsb

    mov $0x1000, %ax
    mov %ax, %es
    mov %ss, %ax
    mov %ax, %ds
    xor %si, %si
    xor %di, %di
    mov $_data_size, %cx
    rep movsb
    mov %es, %ax
    mov %ax, %ds
    mov %ax, %ss

    ljmpw $0x0,$1f
1:  hlt


_ud_handler:
    add $6, %sp
    stc
    jmp *%dx

    .section .bootpage, "aw"
    .globl bootpage
bootpage:
    .ascii "bootpage"
    .long 0
    .word BP_VERSION
    .word BP_CLLEN
    .word 0
    .skip BP_CLLEN
    
    .data
    .globl _cpuinfo
_cpuinfo:
    .word 0