/**
 * gdt.asm - GDT 相关汇编函数
 *
 * 实现 GDT 和 TSS 的加载功能
 * 这些操作必须用汇编实现
 */

global gdt_flush
global tss_flush

; void gdt_flush(uint32_t gp)
; 加载 GDT 并刷新段寄存器
gdt_flush:
    push    ebp
    mov     ebp, esp
    mov     eax, [ebp + 8]     ; GDT 指针地址

    ; 加载 GDTR
    lgdt    [eax]

    ; 刷新代码段（使用 far jump）
    ; 跳转到新的代码段选择子
    mov     eax, 0x08          ; 内核代码段选择子
    push    eax
    push    .flush
    retf

.flush:
    ; 刷新数据段寄存器
    mov     ax, 0x10           ; 内核数据段选择子
    mov     ds, ax
    mov     es, ax
    mov     fs, ax
    mov     gs, ax
    mov     ss, ax

    pop     ebp
    ret

; void tss_flush(void)
; 加载任务状态段
tss_flush:
    mov     ax, 0x2B           ; TSS 选择子（0x28 | 0x03 表示 Ring 3）
    ltr     ax
    ret
