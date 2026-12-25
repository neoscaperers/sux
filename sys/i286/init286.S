#include <sys/bootpage.h>
#include <sys/autoconf.h>
    .arch i286
    .code16
    .text
    .globl _i286_entry
    .extern startup
    .extern main

    .extern _text_size
    .extern _data_size
/*
 *  -BOOT STATE-
 *  we start in real mode (use a processor reset to get here on an i286), we initialize protected mode ourselves
 *  before we do though, we find out a little about our machine
 *  the kernel will relocate itself to the start of memory when it is finished initializing
 */
_i286_entry:
    cli
    push $0
    pop %es
    push %ds
    pop %ss /* just being cautious */

    int $0x12
    push %ax
    mov $0x8800, %ax
    int $0x15
    push %ax

    movw $_ud_handler, %es:(0x0018)
    movw %cs, %es:(0x001A)

    movw $0, _cpuinfo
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

    pop %bx
    pop %dx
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
1:  movw $_text_size, _gdt+8
    movw $0, _gdt+10
    movw $(1 << 9) | (1 << 11) | (1 << 12) | (1 << 15), _gdt+12
    movw $0, _gdt+14
    movw $0xFFFF, _gdt+16
    movw $0, _gdt+18
    movw $(1 << 9) | (1 << 12) | (1 << 15) | 1, _gdt+20
    movw $0, _gdt+22
    movw $(CONFIG_KSTKSZ - 1), _gdt+24
    movw $0, _gdt+26
    movw $(1 << 9) | (1 << 10) | (1 << 12) | (1 << 15) | 1, _gdt+28
    movw $0, _gdt+30
    lgdt (_gdtr)
    smsw %ax
    or $1, %ax
    lmsw %ax
    mov $0x10, %ax
    mov %ax, %es
    mov %ax, %ds
    mov $0x18, %ax
    mov %ax, %ss
    ljmpw $0x08,$1f
1:
    push %bx
    push %dx
    call startup
    sti
    call main
    hlt

    .globl wait
wait:
    sti
    hlt
    ret

    .globl halt
halt:
    cli
    hlt
    jmp halt

_ud_handler:
    add $6, %sp
    stc
    jmp *%dx

#if CONFIG_FPU == 1
    .globl _detectfpu
_detectfpu:
    xor %ax, %ax
    smsw %ax
    and $~12, %ax
    lmsw %ax
.word 0xe3db // fninit
.word 0xe0df // fnstsw %ax
    or %al, %al
    jz .detected287
.no287:
    smsw %ax
    or $4, %ax
    lmsw %ax
    mov $1, %ax
    ret
.detected287:
    smsw %ax
    or $2, %ax
    lmsw %ax
    xor %ax, %ax
    ret
#endif

    .section .bootpage, "aw"
    .globl bootpage
bootpage:
    .ascii "bootpage"
    .long 0
    .word BP_VERSION
    .word BP_CLLEN
    .word 0
    .skip BP_CLLEN
    
    .bss
    .globl _cpuinfo
_cpuinfo:
    .word 0

    .globl _gdt
_gdt:
    .skip CONFIG_NGDT * 8

    .data
    .globl _gdtr
    .align 8
_gdtr:
    .word (CONFIG_NGDT * 8) - 1
    .word _gdt
    .word 1
    