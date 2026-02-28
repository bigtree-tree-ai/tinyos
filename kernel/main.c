/**
 * main.c - 操作系统内核入口
 *
 * 这是内核的 C 语言入口点
 * 由 boot.S 跳转到这里
 */

#include "vga.h"
#include "gdt.h"
#include "idt.h"
#include "isr.h"
#include "keyboard.h"
#include "paging.h"
#include "string.h"
#include "fs.h"
#include "shell.h"

/**
 * 内核入口函数
 * 由汇编引导代码调用
 */
void kernel_main(void) {
    /* 初始化 VGA 显示 */
    vga_init();

    /* 显示启动横幅 */
    vga_print("\n");
    vga_print("========================================\n");
    vga_print("          TinyOS v1.0                   \n");
    vga_print("      A Simple x86 Operating System     \n");
    vga_print("========================================\n");
    vga_print("\n");

    vga_print("Initializing system...\n\n");

    /* 初始化 GDT（全局描述符表） */
    vga_print("[1/6] Setting up GDT...");
    gdt_init();
    vga_print(" Done!\n");

    /* 初始化 IDT（中断描述符表） */
    vga_print("[2/6] Setting up IDT...");
    idt_init();
    vga_print(" Done!\n");

    /* 初始化 ISR（中断服务程序） */
    vga_print("[3/6] Setting up interrupt handlers...");
    isr_init();
    vga_print(" Done!\n");

    /* 初始化分页 */
    vga_print("[4/6] Setting up paging...\n");
    paging_init();
    vga_print("[4/6] Paging initialized!\n");

    /* 初始化键盘 */
    vga_print("[5/6] Initializing keyboard...");
    keyboard_init();
    vga_print(" Done!\n");

    /* 初始化文件系统 */
    vga_print("[6/6] Initializing file system...");
    fs_init();
    vga_print(" Done!\n");

    /* 启用中断 */
    vga_print("\nEnabling interrupts...");
    enable_interrupts();
    vga_print(" Done!\n");

    /* 系统初始化完成 */
    vga_print("\n");
    vga_print("========================================\n");
    vga_print("    System initialized successfully!    \n");
    vga_print("========================================\n");
    vga_print("\n");

    /* 初始化并启动 Shell */
    shell_init();
    shell_run();

    /* 不应该到达这里 */
    vga_print("\nShell exited. System halted.\n");
    while (1) {
        __asm__ volatile("hlt");
    }
}
