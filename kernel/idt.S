/**
 * idt.S - IDT 加载汇编函数 (GAS 语法)
 */

.global idt_flush

/**
 * void idt_flush(uint32_t idtp)
 * 加载 IDT
 */
idt_flush:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %eax       /* IDT 指针地址 */

    lidt (%eax)             /* 加载 IDTR */

    pop %ebp
    ret
