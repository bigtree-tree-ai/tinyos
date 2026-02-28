/**
 * boot.S - GRUB Multiboot 引导程序 (GAS 语法)
 *
 * 这是操作系统的引导入口点
 * 遵循 Multiboot 标准，使 GRUB 能够加载我们的内核
 */

/* 多引导头常量 */
.set MBOOT_PAGE_ALIGN,    1 << 0
.set MBOOT_MEM_INFO,      1 << 1
.set MBOOT_MAGIC,         0x1BADB002
.set MBOOT_FLAGS,         MBOOT_PAGE_ALIGN | MBOOT_MEM_INFO
.set MBOOT_CHECKSUM,      -(MBOOT_MAGIC + MBOOT_FLAGS)

/* 内核栈大小（16KB） */
.set KERNEL_STACK_SIZE,   0x4000

.section .multiboot, "a"
.align 4
mboot_header:
    .long MBOOT_MAGIC
    .long MBOOT_FLAGS
    .long MBOOT_CHECKSUM
    .long 0, 0    /* 头地址和加载地址 */
    .long 0, 0    /* 结束地址和 BSS 地址 */
    .long 0       /* 入口地址 */
    .long 0, 0    /* 图形模式相关 */

.section .bss
.align 16
kernel_stack:
    .skip KERNEL_STACK_SIZE
kernel_stack_end:

.section .text
.global _start
.extern kernel_main

/**
 * 内核入口点
 * GRUB 加载内核后跳转到这里
 */
_start:
    cli                     /* 禁用中断 */
    mov $kernel_stack_end, %esp   /* 设置栈指针 */
    push %ebx               /* 保存多引导信息指针 */
    call kernel_main        /* 调用内核主函数 */

.hang:
    hlt
    jmp .hang
