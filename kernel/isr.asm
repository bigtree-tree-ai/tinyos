/**
 * isr.asm - 中断服务程序汇编入口
 *
 * 定义所有 CPU 异常和 IRQ 的入口点
 * 汇编代码负责保存上下文、调用 C 处理函数、恢复上下文
 */

; 外部 C 函数
extern isr_handler
extern irq_handler

; 通用中断处理宏
; 有错误码的中断（CPU 自动压入错误码）
%macro ISR_NOERRCODE 1
    global isr%1
    isr%1:
        push    dword 0            ; 压入假的错误码，保持栈平衡
        push    dword %1           ; 压入中断号
        jmp     isr_common_stub
%endmacro

; 有错误码的中断（不需要压入假错误码）
%macro ISR_ERRCODE 1
    global isr%1
    isr%1:
        push    dword %1           ; 压入中断号
        jmp     isr_common_stub
%endmacro

; IRQ 处理宏
%macro IRQ 2
    global irq%1
    irq%1:
        push    dword 0            ; 压入假错误码
        push    dword %2           ; 压入中断向量号 (32 + IRQ号)
        jmp     irq_common_stub
%endmacro

; CPU 异常（0-31）
ISR_NOERRCODE 0     ; 除零错误
ISR_NOERRCODE 1     ; 调试异常
ISR_NOERRCODE 2     ; 不可屏蔽中断
ISR_NOERRCODE 3     ; 断点
ISR_NOERRCODE 4     ; 溢出
ISR_NOERRCODE 5     ; 越界
ISR_NOERRCODE 6     ; 无效操作码
ISR_NOERRCODE 7     ; 设备不可用
ISR_ERRCODE   8     ; 双重错误（有错误码）
ISR_NOERRCODE 9     ; 协处理器段越界
ISR_ERRCODE   10    ; 无效 TSS（有错误码）
ISR_ERRCODE   11    ; 段不存在（有错误码）
ISR_ERRCODE   12    ; 栈错误（有错误码）
ISR_ERRCODE   13    ; 一般保护错误（有错误码）
ISR_ERRCODE   14    ; 页错误（有错误码）
ISR_NOERRCODE 15    ; 保留
ISR_NOERRCODE 16    ; FPU 错误
ISR_ERRCODE   17    ; 对齐检查（有错误码）
ISR_NOERRCODE 18    ; 机器检查
ISR_NOERRCODE 19    ; SIMD 错误
ISR_NOERRCODE 20    ; 浮点异常
ISR_NOERRCODE 21    ; 控制保护异常
ISR_NOERRCODE 22    ; 保留
ISR_NOERRCODE 23    ; 保留
ISR_NOERRCODE 24    ; 保留
ISR_NOERRCODE 25    ; 保留
ISR_NOERRCODE 26    ; 保留
ISR_NOERRCODE 27    ; 保留
ISR_NOERRCODE 28    ; 安全异常
ISR_NOERRCODE 29    ; VMM 通信异常
ISR_NOERRCODE 30    ; 安全异常
ISR_NOERRCODE 31    ; 保留

; IRQ（32-47）
IRQ 0,  32          ; 定时器
IRQ 1,  33          ; 键盘
IRQ 2,  34          ; 级联
IRQ 3,  35          ; 串口 2
IRQ 4,  36          ; 串口 1
IRQ 5,  37          ; 并口 2
IRQ 6,  38          ; 软盘
IRQ 7,  39          ; 并口 1
IRQ 8,  40          ; RTC
IRQ 9,  41          ; 保留
IRQ 10, 42          ; 保留
IRQ 11, 43          ; 保留
IRQ 12, 44          ; 鼠标
IRQ 13, 45          ; FPU
IRQ 14, 46          ; 主 ATA
IRQ 15, 47          ; 从 ATA

; 通用 ISR 处理存根
; 保存所有寄存器，调用 C 处理函数，恢复寄存器
global isr_common_stub
isr_common_stub:
    ; 保存段寄存器
    push    ds
    push    es
    push    fs
    push    gs

    ; 保存通用寄存器
    pusha

    ; 加载内核数据段
    mov     ax, 0x10
    mov     ds, ax
    mov     es, ax
    mov     fs, ax
    mov     gs, ax

    ; 调用 C 处理函数
    push    esp                ; 传递栈指针（指向 registers 结构）
    call    isr_handler
    add     esp, 4

    ; 恢复通用寄存器
    popa

    ; 恢复段寄存器
    pop     gs
    pop     fs
    pop     es
    pop     ds

    ; 清除错误码和中断号
    add     esp, 8

    ; 中断返回
    iret

; 通用 IRQ 处理存根
global irq_common_stub
irq_common_stub:
    ; 保存段寄存器
    push    ds
    push    es
    push    fs
    push    gs

    ; 保存通用寄存器
    pusha

    ; 加载内核数据段
    mov     ax, 0x10
    mov     ds, ax
    mov     es, ax
    mov     fs, ax
    mov     gs, ax

    ; 调用 C 处理函数
    push    esp
    call    irq_handler
    add     esp, 4

    ; 恢复通用寄存器
    popa

    ; 恢复段寄存器
    pop     gs
    pop     fs
    pop     es
    pop     ds

    ; 清除错误码和中断号
    add     esp, 8

    ; 中断返回
    iret
