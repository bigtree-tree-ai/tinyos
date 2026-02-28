/**
 * gdt.h - 全局描述符表 (GDT) 声明
 *
 * GDT 是 x86 保护模式下的内存管理机制
 * 定义了内存段的基地址、限长和访问权限
 *
 * 我们需要设置以下段：
 * - 空描述符（必须为 0）
 * - 内核代码段（可执行、可读）
 * - 内核数据段（可读写）
 * - 用户代码段（Ring 3）
 * - 用户数据段（Ring 3）
 * - TSS（任务状态段，用于任务切换）
 */

#ifndef GDT_H
#define GDT_H

#include "types.h"

/* GDT 描述符数量 */
#define GDT_ENTRIES 6

/* GDT 选择子（段选择器） */
#define GDT_NULL_SELECTOR     0x00    /* 空选择子 */
#define GDT_KERNEL_CODE       0x08    /* 内核代码段选择子 */
#define GDT_KERNEL_DATA       0x10    /* 内核数据段选择子 */
#define GDT_USER_CODE         0x18    /* 用户代码段选择子 */
#define GDT_USER_DATA         0x20    /* 用户数据段选择子 */
#define GDT_TSS               0x28    /* TSS 选择子 */

/**
 * GDT 描述符结构（每个描述符 8 字节）
 * 低 32 位和高 32 位分别存储不同的字段
 */
typedef struct {
    uint16_t limit_low;     /* 段限长低 16 位 */
    uint16_t base_low;      /* 基地址低 16 位 */
    uint8_t  base_middle;   /* 基地址中间 8 位 */
    uint8_t  access;        /* 访问权限 */
    uint8_t  granularity;   /* 粒度和限长高 4 位 */
    uint8_t  base_high;     /* 基地址高 8 位 */
} __attribute__((packed)) gdt_entry;

/**
 * GDT 指针结构
 * 用于 LGDT 指令加载 GDT
 */
typedef struct {
    uint16_t limit;         /* GDT 限长（字节数 - 1） */
    uint32_t base;          /* GDT 基地址 */
} __attribute__((packed)) gdt_ptr;

/**
 * 任务状态段 (TSS) 结构
 * 用于任务切换和特权级转换
 */
typedef struct {
    uint32_t prev_tss;      /* 前一个 TSS */
    uint32_t esp0;          /* Ring 0 栈指针 */
    uint32_t ss0;           /* Ring 0 栈段选择子 */
    uint32_t esp1;          /* Ring 1 栈指针 */
    uint32_t ss1;           /* Ring 1 栈段选择子 */
    uint32_t esp2;          /* Ring 2 栈指针 */
    uint32_t ss2;           /* Ring 2 栈段选择子 */
    uint32_t cr3;           /* 页目录基址 */
    uint32_t eip;           /* 指令指针 */
    uint32_t eflags;        /* 标志寄存器 */
    uint32_t eax, ecx, edx, ebx, esp, ebp, esi, edi;  /* 通用寄存器 */
    uint32_t es, cs, ss, ds, fs, gs;  /* 段寄存器 */
    uint32_t ldt;           /* 局部描述符表 */
    uint16_t trap;          /* 陷阱标志 */
    uint16_t iomap_base;    /* I/O 位图基址 */
} __attribute__((packed)) tss_entry;

/**
 * 初始化 GDT
 * 设置 GDT 表并加载到 GDTR
 */
void gdt_init(void);

/**
 * 设置 GDT 描述符
 * @param index 描述符索引
 * @param base 段基地址
 * @param limit 段限长
 * @param access 访问权限
 * @param granularity 粒度标志
 */
void gdt_set_gate(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity);

#endif /* GDT_H */
