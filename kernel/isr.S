/**
 * isr.S - 中断服务程序汇编入口 (GAS 语法)
 *
 * 定义所有 CPU 异常和 IRQ 的入口点
 */

.extern isr_handler
.extern irq_handler

/* 通用中断处理宏 - 无错误码 */
.macro ISR_NOERRCODE num
.global isr\num
isr\num:
    pushl $0                 /* 压入假的错误码 */
    pushl $\num              /* 压入中断号 */
    jmp isr_common_stub
.endm

/* 通用中断处理宏 - 有错误码 */
.macro ISR_ERRCODE num
.global isr\num
isr\num:
    pushl $\num              /* 压入中断号 */
    jmp isr_common_stub
.endm

/* IRQ 处理宏 */
.macro IRQ num irq
.global irq\num
irq\num:
    pushl $0                 /* 压入假错误码 */
    pushl $\irq              /* 压入中断向量号 */
    jmp irq_common_stub
.endm

/* CPU 异常（0-31） */
ISR_NOERRCODE 0
ISR_NOERRCODE 1
ISR_NOERRCODE 2
ISR_NOERRCODE 3
ISR_NOERRCODE 4
ISR_NOERRCODE 5
ISR_NOERRCODE 6
ISR_NOERRCODE 7
ISR_ERRCODE   8
ISR_NOERRCODE 9
ISR_ERRCODE   10
ISR_ERRCODE   11
ISR_ERRCODE   12
ISR_ERRCODE   13
ISR_ERRCODE   14
ISR_NOERRCODE 15
ISR_NOERRCODE 16
ISR_ERRCODE   17
ISR_NOERRCODE 18
ISR_NOERRCODE 19
ISR_NOERRCODE 20
ISR_NOERRCODE 21
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_NOERRCODE 29
ISR_NOERRCODE 30
ISR_NOERRCODE 31

/* IRQ（32-47） */
IRQ 0,  32
IRQ 1,  33
IRQ 2,  34
IRQ 3,  35
IRQ 4,  36
IRQ 5,  37
IRQ 6,  38
IRQ 7,  39
IRQ 8,  40
IRQ 9,  41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44
IRQ 13, 45
IRQ 14, 46
IRQ 15, 47

/* 通用 ISR 处理存根 */
.global isr_common_stub
isr_common_stub:
    push %ds
    push %es
    push %fs
    push %gs

    pusha

    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs

    push %esp
    call isr_handler
    add $4, %esp

    popa

    pop %gs
    pop %fs
    pop %es
    pop %ds

    add $8, %esp

    iret

/* 通用 IRQ 处理存根 */
.global irq_common_stub
irq_common_stub:
    push %ds
    push %es
    push %fs
    push %gs

    pusha

    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs

    push %esp
    call irq_handler
    add $4, %esp

    popa

    pop %gs
    pop %fs
    pop %es
    pop %ds

    add $8, %esp

    iret
