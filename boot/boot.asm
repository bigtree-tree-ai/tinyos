/**
 * boot.asm - GRUB Multiboot 引导程序
 *
 * 这是操作系统的引导入口点
 * 遵循 Multiboot 标准，使 GRUB 能够加载我们的内核
 *
 * Multiboot 头必须包含以下信息：
 * - 魔数：0x1BADB002
 * - 标志：指定需要的功能
 * - 校验和：确保头部的完整性
 */

; 多引导头常量
MBOOT_PAGE_ALIGN    equ 1 << 0    ; 页对齐加载的模块
MBOOT_MEM_INFO      equ 1 << 1    ; 提供内存信息
MBOOT_MAGIC         equ 0x1BADB002 ; 多引导魔数
MBOOT_FLAGS         equ MBOOT_PAGE_ALIGN | MBOOT_MEM_INFO
MBOOT_CHECKSUM      equ -(MBOOT_MAGIC + MBOOT_FLAGS)

; 内核栈大小（16KB）
KERNEL_STACK_SIZE   equ 0x4000

section .multiboot
align 4
    ; 多引导头
    dd MBOOT_MAGIC         ; 魔数
    dd MBOOT_FLAGS         ; 标志
    dd MBOOT_CHECKSUM      ; 校验和

    ; 以下字段在 flags 中设置了相关位时才需要
    dd 0, 0                ; 头地址和加载地址（使用默认值）
    dd 0, 0                ; 结束地址和 BSS 地址（使用默认值）
    dd 0                   ; 入口地址（使用默认值）
    dd 0, 0                ; 图形模式相关（不使用）

section .bss
align 16
; 内核栈
kernel_stack:
    resb KERNEL_STACK_SIZE
.kernel_stack_end:

section .text
global _start
extern kernel_main

; 外部函数声明
extern gdt_init
extern idt_init
extern isr_init

/**
 * 内核入口点
 * GRUB 加载内核后跳转到这里
 * 此时 CPU 处于 32 位保护模式，但没有设置 GDT 和 IDT
 */
_start:
    ; 禁用中断
    cli

    ; 设置栈指针
    mov esp, kernel_stack.kernel_stack_end

    ; 保存多引导信息指针
    ; EBX 包含多引导信息结构的物理地址
    push ebx

    ; 调用内核主函数
    call kernel_main

    ; 如果 kernel_main 返回，进入无限循环
.hang:
    hlt
    jmp .hang
