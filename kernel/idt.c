/**
 * idt.c - 中断描述符表 (IDT) 实现
 *
 * 初始化 IDT 并设置中断门
 */

#include "idt.h"
#include "string.h"

/* IDT 表 */
static idt_entry idt[IDT_ENTRIES];

/* IDT 指针 */
static idt_ptr idtp;

/* 外部汇编函数：加载 IDT */
extern void idt_flush(uint32_t idtp);

/**
 * 设置 IDT 门描述符
 *
 * 参数说明：
 * - index: 中断向量号 (0-255)
 * - base: 中断处理程序地址
 * - selector: 代码段选择子（通常是内核代码段 0x08）
 * - flags: 门属性
 *   - 位 7:   存在位 (P)
 *   - 位 6-5: 描述符特权级 (DPL)
 *   - 位 4:   存储段标志 (0)
 *   - 位 3-0: 门类型 (0xE = 32位中断门, 0xF = 32位陷阱门)
 */
void idt_set_gate(uint8_t index, uint32_t base, uint16_t selector, uint8_t flags) {
    idt[index].base_low  = base & 0xFFFF;
    idt[index].base_high = (base >> 16) & 0xFFFF;
    idt[index].selector  = selector;
    idt[index].zero      = 0;
    idt[index].flags     = flags;
}

/**
 * 初始化 IDT
 * 设置 256 个中断描述符
 */
void idt_init(void) {
    /* 设置 IDT 指针 */
    idtp.limit = (sizeof(idt_entry) * IDT_ENTRIES) - 1;
    idtp.base = (uint32_t)&idt;

    /* 清零 IDT */
    memset(&idt, 0, sizeof(idt_entry) * IDT_ENTRIES);

    /* 加载 IDT（具体的中断处理程序在 isr.c 中设置） */
    idt_flush((uint32_t)&idtp);
}
