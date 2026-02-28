/**
 * gdt.S - GDT 相关汇编函数 (GAS 语法)
 */

.global gdt_flush
.global tss_flush

/**
 * void gdt_flush(uint32_t gp)
 * 加载 GDT 并刷新段寄存器
 */
gdt_flush:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %eax       /* GDT 指针地址 */

    lgdt (%eax)             /* 加载 GDTR */

    /* 刷新代码段 */
    mov $0x08, %eax         /* 内核代码段选择子 */
    push %eax
    push $.flush
    lret

.flush:
    /* 刷新数据段寄存器 */
    mov $0x10, %ax          /* 内核数据段选择子 */
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss

    pop %ebp
    ret

/**
 * void tss_flush(void)
 * 加载任务状态段
 */
tss_flush:
    mov $0x2B, %ax          /* TSS 选择子 */
    ltr %ax
    ret
