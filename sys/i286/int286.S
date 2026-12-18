#include <machine/machdef.h>
    .arch i286
    .code16
    .altmacro
.macro trap trapid
    .globl _trap_\trapid
_trap_\trapid:
.if !(trapid == 8 || trapid == 10 || trapid == 11 || trapid == 12 || trapid == 13 || trapid == 14 || trapid == 17)
    push $0
.endif
    push $\trapid
    jmp _trapentry
.endm

.macro intr irq
.globl _irq_\irq
_irq_\irq:
    push %ax
    push %cx
    push %dx
    push %bx
    push %si
    push %di
    push %bp
    push %ds
    push %es
    mov $\irq, %bp
    jmp _intentry
.endm

#define ISRTRAP         0x700
#define ISRINT          0x600
#define ISRDPL(dpl)     ((dpl & 3) << 13)
#define ISRPRESENT      (1 << 15)

.macro trapentry indx
    .word _trap_\indx
    .word 0x08
.if (indx == 3 || indx == SYSCALLISR)
    .word (ISRTRAP | ISRDPL(3) | ISRPRESENT)
.else
    .word (ISRTRAP | ISRDPL(0) | ISRPRESENT)
.endif
    .word 0
.endm

.macro intentry indx
    .word _irq_\indx
    .word 0x08
    .word (ISRINT | ISRDPL(0) | ISRPRESENT)
    .word 0
.endm

    .text
    .globl inittrap
inittrap:
    lidt (_idtr)
    ret

    .extern x86_exception
    .globl _trapentry
_trapentry:
    push %ax
    push %cx
    push %dx
    push %bx
    push %si
    push %di
    push %bp
    push %ds
    push %es
    mov %ds, %ax
    cmpw $0x10, %ax
    je .skipds
    mov $0x10, %ax
    mov %ax, %ds
.skipds:
    cld
    push %sp
    call x86_exception
    add $2, %sp
    pop %es
    mov %sp, %di
    mov %ds, %ax
    cmpw 2(%di), %ax
    jne .reloadds
    add $2, %sp
    jmp .afterds
.reloadds:
    pop %ds
.afterds:
    pop %bp
    pop %di
    pop %si
    pop %bx
    pop %dx
    pop %cx
    pop %ax
    add $4, %sp
    iret

    .extern x86_irq_handlers
    .extern cpl
    .extern ipending
    .extern imaskptr
    .globl _intentry
_intentry:
    mov %ds, %ax
    cmpw $0x10, %ax
    je .skipds2
    mov $0x10, %ax
    mov %ax, %ds
.skipds2:
    push %bp
    push %sp
    cld
    /* are we masked? */
    movw cpl, %dx
    mov %bp, %cx
    mov $1, %ax
    shl %cl, %ax
    test %ax, %dx
    jz 2f
    orw %ax, ipending
    cmp $8, %bp
    jg 1f
    /* mask master pic */
    mov %ax, %dx
    in $0x21, %al
    or %dl, %al
    outb %al, $0x21
    jmp .skipirq
1:  /* mask slave pic */
    shr $8, %ax
    mov %ax, %dx
    in $0x21, %al
    or %dl, %al
    outb %al, $0xA1
    jmp .skipirq
2:  movw cpl, %dx
    push %dx
    mov %bp, %ax
    shl $1, %bp
    mov $imaskptr, %di
    lea (%bp, %di), %si
    mov (%si), %ax
    mov %ax, cpl
    mov $x86_irq_handlers, %di /* we aren't masked */
    lea (%bp, %di), %si
    call *(%si)
    pop %dx
    movw %dx, cpl
.skipirq: /* send EOI */
    add $2, %sp
    pop %bp
    mov $0x20, %al
    cmp $8, %bp
    jl 1f
    outb %al, $0xA0
1:  outb %al, $0x20
2:  pop %es
    mov %sp, %di
    mov %ds, %ax
    cmpw 2(%di), %ax
    jne .reloadds2
    add $2, %sp
    jmp .afterds2
.reloadds2:
    pop %ds
.afterds2:
    pop %bp
    pop %di
    pop %si
    pop %bx
    pop %dx
    pop %cx
    pop %ax
    iret

    .globl iowait
iowait:
    outb %al, $0xED
    ret

    .globl callisr
callisr:
    pop %ax
    pop %dx
    pushf
    push $0x08
    push %ax
    call *%dx

.set i, 0
.rept 32
    trap %i
.set i, i + 1
.endr
.set i, 0
.rept 16
    intr %i
.set i, i + 1
.endr

    .data 
    .globl _idt 
    .align 8
    _idt:
.set i, 0
.rept 32
    trapentry %i
.set i, i + 1
.endr
.set i, 0
.rept 16
    intentry %i
.set i, i + 1
.endr

    .globl _idtr
    .align 8
_idtr:
    .word (48 * 8) - 1
    .word _idt
    .word 1