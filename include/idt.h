/**
 * idt.h - 中断描述符表 (IDT) 声明
 *
 * IDT 定义了 256 个中断向量，每个向量对应一个中断处理程序
 * 当中断发生时，CPU 根据中断号查找 IDT，跳转到对应的处理程序
 *
 * 中断类型：
 * - 异常（0-31）：除零、页错误、断点等
 * - IRQ（32-47）：硬件中断（定时器、键盘、鼠标等）
 * - 软中断（48-255）：系统调用等
 */

#ifndef IDT_H
#define IDT_H

#include "types.h"

/* IDT 条目数量 */
#define IDT_ENTRIES 256

/* 中断向量号定义 */
/* CPU 异常（0-31） */
#define INT_DIVIDE_ERROR        0   /* 除零错误 */
#define INT_DEBUG               1   /* 调试异常 */
#define INT_NMI                 2   /* 不可屏蔽中断 */
#define INT_BREAKPOINT          3   /* 断点 */
#define INT_OVERFLOW            4   /* 溢出 */
#define INT_BOUNDS              5   /* 越界 */
#define INT_INVALID_OPCODE      6   /* 无效操作码 */
#define INT_DEVICE_NOT_AVAIL    7   /* 设备不可用 */
#define INT_DOUBLE_FAULT        8   /* 双重错误 */
#define INT_COPROCESSOR         9   /* 协处理器段越界 */
#define INT_INVALID_TSS         10  /* 无效 TSS */
#define INT_SEGMENT_NOT_PRESENT 11  /* 段不存在 */
#define INT_STACK_FAULT         12  /* 栈错误 */
#define INT_GENERAL_PROTECTION  13  /* 一般保护错误 */
#define INT_PAGE_FAULT          14  /* 页错误 */
#define INT_RESERVED            15  /* 保留 */
#define INT_FPU_ERROR           16  /* FPU 错误 */
#define INT_ALIGNMENT_CHECK     17  /* 对齐检查 */
#define INT_MACHINE_CHECK       18  /* 机器检查 */
#define INT_SIMD_ERROR          19  /* SIMD 错误 */

/* IRQ 中断向量（32-47） */
#define IRQ_BASE                32  /* IRQ 基向量 */
#define IRQ_TIMER               32  /* 定时器 */
#define IRQ_KEYBOARD            33  /* 键盘 */
#define IRQ_CASCADE             34  /* 级联（用于从 PIC） */
#define IRQ_COM2                35  /* 串口 2 */
#define IRQ_COM1                36  /* 串口 1 */
#define IRQ_LPT2                37  /* 并口 2 */
#define IRQ_FLOPPY              38  /* 软盘 */
#define IRQ_LPT1                39  /* 并口 1 */
#define IRQ_RTC                 40  /* 实时时钟 */
#define IRQ_RESERVED1           41  /* 保留 */
#define IRQ_RESERVED2           42  /* 保留 */
#define IRQ_RESERVED3           43  /* 保留 */
#define IRQ_MOUSE               44  /* 鼠标 */
#define IRQ_FPU                 45  /* FPU */
#define IRQ_PRIMARY_ATA         46  /* 主 ATA 硬盘 */
#define IRQ_SECONDARY_ATA       47  /* 从 ATA 硬盘 */

/**
 * IDT 门描述符结构（每个 8 字节）
 */
typedef struct {
    uint16_t base_low;     /* 处理程序地址低 16 位 */
    uint16_t selector;     /* 代码段选择子 */
    uint8_t  zero;         /* 保留（必须为 0） */
    uint8_t  flags;        /* 类型和属性标志 */
    uint16_t base_high;    /* 处理程序地址高 16 位 */
} __attribute__((packed)) idt_entry;

/**
 * IDT 指针结构
 * 用于 LIDT 指令加载 IDT
 */
typedef struct {
    uint16_t limit;        /* IDT 限长（字节数 - 1） */
    uint32_t base;         /* IDT 基地址 */
} __attribute__((packed)) idt_ptr;

/**
 * 初始化 IDT
 * 设置所有 256 个中断描述符
 */
void idt_init(void);

/**
 * 设置 IDT 门描述符
 * @param index 中断向量号
 * @param base 处理程序地址
 * @param selector 代码段选择子
 * @param flags 门类型和属性
 */
void idt_set_gate(uint8_t index, uint32_t base, uint16_t selector, uint8_t flags);

#endif /* IDT_H */
