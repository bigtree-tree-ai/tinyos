/**
 * idt.asm - IDT 加载汇编函数
 *
 * 实现 IDT 的加载功能
 */

global idt_flush

; void idt_flush(uint32_t idtp)
; 加载 IDT
idt_flush:
    push    ebp
    mov     ebp, esp
    mov     eax, [ebp + 8]     ; IDT 指针地址

    ; 加载 IDTR
    lidt    [eax]

    pop     ebp
    ret
