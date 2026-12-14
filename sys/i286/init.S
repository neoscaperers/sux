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
 *  -REGISTER STATE-
 *  sp - set to 0, unless the bootloader wants to pass information, in that case each parameter should be pushed to the top of the data segment with the stack pointer adjusted accordingly
 */
_i286_entry:
    push %cs
    push %ds
    push $0
    pop %es

    mov %cs, %ax
    mov %ax, %ds
    xor %si, %si
    xor %di, %di
    hlt

    /*
     * wtf is going on?
     * executing this produces an invalid opcode exception, and when using KVM, throws an internal error???
     * this is the most innocuous instruction ever, and yet it manages to bring QEMU and KVM to its damn knees
     */
    mov $_text_size, %cx

    hlt
    rep movsb


    push $0x1000
    pop %es
    mov %ss, %ax
    mov %ax, %ds
    xor %si, %si
    xor %di, %di
    mov $_data_size, %cx
    rep movsb
    mov %es, %ax
    mov %ax, %ds
    mov %ax, %ss

    cli
    hlt
    ljmpw $0x0,$1f
1:  hlt


_ud_handler:
    add $6, %sp
    stc
    jmp *%dx

    .data
    .globl _cpuinfo
_cpuinfo:
    .word 0