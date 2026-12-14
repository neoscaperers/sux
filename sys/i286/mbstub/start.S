#define MULTIBOOT_PAGE_ALIGN    0x1
#define MULTIBOOT_MEM_INFO      0x2

#define MULTIBOOT_MAGIC     0x1badb002
#define MULTIBOOT_FLAGS     (MULTIBOOT_PAGE_ALIGN | MULTIBOOT_MEM_INFO)
    .code32
    .section .multiboot, "aw"
    .globl multiboot_header
    .type multiboot_header, @object
    .align 4096
multiboot_header:
    .long MULTIBOOT_MAGIC
    .long MULTIBOOT_FLAGS
    .long -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)
    .long 0
    
    .data
    .skip 512
boot_stack:
    .text
    .globl _start
    .extern load
_start:
    cli
    mov $boot_stack, %esp
    cld
    push %eax
    push %ebx
    call load
    hlt

    .globl panic
panic:
    mov $0x2000, %ax
    mov $0x0604, %dx
    outw %ax, %dx
    mov $0xb004, %dx
    outw %ax, %dx
    cli
    hlt 
    jmp .

    .globl enter
enter:
    mov $_pm16base, %ebx
    movw %bx, _base
    shr $16, %ebx
    movb %bl, _base+2
    lgdt (_gdtr)
    ljmpw $0x8,$0x0

    .code16
_pm16base:
    mov %cr0, %ebx
    xor $1, %ebx
    mov %ebx, %cr0
    mov %dx, %ds
    mov %dx, %ss
    mov %dx, %es
    xor %esp, %esp
    pushw %ax
    pushw %cx
    xor %eax, %eax
    xor %ecx, %ecx
    xor %ebx, %ebx
    xor %edx, %edx
    xor %esi, %esi
    xor %edi, %edi
    xor %ebp, %ebp
    ljmpw *(%esp)
    hlt

    .data
    .globl _gdt
_gdt:
    .quad 0

    .word 0xffff
_base:
    .word 0
    .byte 0
    .byte 2 | (3 << 3) | (1 << 7)
    .word 0

    .globl _gdtr
_gdtr:
    .word 15
    .long _gdt