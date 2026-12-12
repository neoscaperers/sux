#include <sys/machdef.h>
    .macro vector name, handler
    .globl \name
\name:
    mov r5, -(sp)
    mov r4, -(sp)
    mov r3, -(sp)
    mov r2, -(sp)
    mov r1, -(sp)
    mov r0, -(sp)
    mov @$(172360 + (5 * 2)), -(sp)
    mov sp, -(sp)
    jsr pc, \handler
    add $2, sp
    mov (sp)+, @$(172360 + (5 * 2))
    mov (sp)+, r0
    mov (sp)+, r1
    mov (sp)+, r2
    mov (sp)+, r3
    mov (sp)+, r4
    mov (sp)+, r5
    rti
    .endm

    .text
    .even

    .extern _trap_bus
    .extern _trap_ill
    .extern _trap_bpt
    .extern _trap_iot
    .extern _trap_pwr
    .extern _trap_emt
    .extern _trap_sys
    .extern _trap_mmu
    
    .extern _tx_interrupt
    .extern _rx_interrupt
    .extern _clk_interrupt

    vector _vector_bus, _trap_bus
    vector _vector_ill, _trap_ill
    vector _vector_bpt, _trap_bpt
    vector _vector_iot, _trap_iot
    vector _vector_pwr, _trap_pwr
    vector _vector_emt, _trap_emt
    vector _vector_sys, _trap_sys
    vector _vector_mmu, _trap_mmu
    
    vector _vector_tx, _tx_interrupt
    vector _vector_rx, _rx_interrupt
    vector _vector_clk, _clk_interrupt

    .data
    .even
    .globl _tempstkbottom
    .globl _tempstktop
_tempstackswtch:
    .skip 32*2
_tempstktop:
