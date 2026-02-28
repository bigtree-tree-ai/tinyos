/**
 * gdt.c - 全局描述符表 (GDT) 实现
 *
 * GDT 是 x86 保护模式的核心组件
 * 定义了内存段的各种属性
 */

#include "gdt.h"
#include "string.h"

/* GDT 表（5 个描述符 + 1 个 TSS） */
static gdt_entry gdt[GDT_ENTRIES];

/* GDT 指针 */
static gdt_ptr gp;

/* TSS 结构 */
static tss_entry tss;

/* 外部汇编函数：加载 GDT */
extern void gdt_flush(uint32_t gp);

/* 外部汇编函数：加载 TSS */
extern void tss_flush(void);

/**
 * 设置 GDT 描述符
 *
 * 参数说明：
 * - base: 段的基地址（32 位线性地址）
 * - limit: 段的限长（取决于粒度）
 * - access: 访问权限字节
 *   - 位 7:   存在位 (P)
 *   - 位 6-5: 描述符特权级 (DPL)
 *   - 位 4:   系统段标志 (S)
 *   - 位 3:   可执行 (E)
 *   - 位 2:   扩展方向/读写 (DC/RW)
 *   - 位 1:   访问位 (A)
 * - granularity: 粒度字节
 *   - 位 7:   粒度 (G): 0=字节, 1=4KB
 *   - 位 6:   操作数大小 (D): 0=16位, 1=32位
 *   - 位 5:   64位代码段 (L)
 *   - 位 4:   可用位 (AVL)
 *   - 位 3-0: 限长高 4 位
 */
void gdt_set_gate(int index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity) {
    /* 设置基地址 */
    gdt[index].base_low    = (base & 0xFFFF);
    gdt[index].base_middle = (base >> 16) & 0xFF;
    gdt[index].base_high   = (base >> 24) & 0xFF;

    /* 设置限长 */
    gdt[index].limit_low   = (limit & 0xFFFF);
    gdt[index].granularity = (limit >> 16) & 0x0F;

    /* 设置粒度标志 */
    gdt[index].granularity |= granularity & 0xF0;

    /* 设置访问权限 */
    gdt[index].access = access;
}

/**
 * 初始化 TSS
 * 设置 Ring 0 的栈信息
 */
static void tss_init(void) {
    /* 清零 TSS */
    memset(&tss, 0, sizeof(tss_entry));

    /* 设置 Ring 0 栈（需要在启用分页后更新） */
    tss.ss0 = GDT_KERNEL_DATA;
    tss.esp0 = 0;  /* 稍后设置 */

    /* 设置 I/O 位图基址（设置为超出 TSS 限长，表示没有 I/O 位图） */
    tss.iomap_base = sizeof(tss_entry);
}

/**
 * 初始化 GDT
 *
 * 设置以下描述符：
 * 0. 空描述符（必须为 0）
 * 1. 内核代码段：基地址 0，限长 4GB，可执行可读，Ring 0
 * 2. 内核数据段：基地址 0，限长 4GB，可读写，Ring 0
 * 3. 用户代码段：基地址 0，限长 4GB，可执行可读，Ring 3
 * 4. 用户数据段：基地址 0，限长 4GB，可读写，Ring 3
 * 5. TSS：任务状态段
 */
void gdt_init(void) {
    /* 初始化 TSS */
    tss_init();

    /* 设置 GDT 指针 */
    gp.limit = (sizeof(gdt_entry) * GDT_ENTRIES) - 1;
    gp.base = (uint32_t)&gdt;

    /* 0: 空描述符（必须为 0） */
    gdt_set_gate(0, 0, 0, 0, 0);

    /* 1: 内核代码段
     * - 基地址: 0
     * - 限长: 0xFFFFF (4GB，粒度为 4KB)
     * - 访问: 0x9A (存在、Ring 0、代码段、可执行、可读)
     * - 粒度: 0xC0 (4KB 粒度、32 位)
     */
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    /* 2: 内核数据段
     * - 访问: 0x92 (存在、Ring 0、数据段、可读写)
     */
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    /* 3: 用户代码段
     * - 访问: 0xFA (存在、Ring 3、代码段、可执行、可读)
     */
    gdt_set_gate(3, 0, 0xFFFFFFFF, 0xFA, 0xCF);

    /* 4: 用户数据段
     * - 访问: 0xF2 (存在、Ring 3、数据段、可读写)
     */
    gdt_set_gate(4, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    /* 5: TSS
     * - 限长: sizeof(tss) - 1
     * - 访问: 0xE9 (存在、Ring 3、32位可用 TSS）
     */
    gdt_set_gate(5, (uint32_t)&tss, sizeof(tss_entry) - 1, 0xE9, 0x00);

    /* 加载 GDT */
    gdt_flush((uint32_t)&gp);

    /* 加载 TSS */
    tss_flush();
}
