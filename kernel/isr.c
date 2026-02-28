/**
 * isr.c - 中断服务程序实现
 *
 * 处理 CPU 异常和硬件中断
 */

#include "isr.h"
#include "idt.h"
#include "vga.h"
#include "io.h"
#include "string.h"

/* PIC 端口定义 */
#define PIC1_CMD    0x20    /* 主 PIC 命令端口 */
#define PIC1_DATA   0x21    /* 主 PIC 数据端口 */
#define PIC2_CMD    0xA0    /* 从 PIC 命令端口 */
#define PIC2_DATA   0xA1    /* 从 PIC 数据端口 */

/* PIC 命令 */
#define PIC_EOI     0x20    /* 中断结束命令 */

/* 中断处理函数数组 */
static isr_handler_t interrupt_handlers[IDT_ENTRIES] = { NULL };

/* 异常名称字符串 */
static const char* exception_messages[] = {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "Bounds",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack Fault",
    "General Protection Fault",
    "Page Fault",
    "Reserved",
    "x87 FPU Error",
    "Alignment Check",
    "Machine Check",
    "SIMD Exception",
    "Virtualization Exception",
    "Control Protection Exception",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Hypervisor Injection Exception",
    "VMM Communication Exception",
    "Security Exception",
    "Reserved"
};

/**
 * 重新映射 PIC
 * 将 IRQ 0-15 映射到中断向量 32-47
 * 避免与 CPU 异常（0-31）冲突
 */
void pic_remap(void) {
    /* 初始化主从 PIC */
    outb(PIC1_CMD, 0x11);   /* ICW1: 初始化 + 需要 ICW4 */
    outb(PIC2_CMD, 0x11);

    outb(PIC1_DATA, 32);    /* ICW2: 主 PIC 起始向量号 32 */
    outb(PIC2_DATA, 40);    /* ICW2: 从 PIC 起始向量号 40 */

    outb(PIC1_DATA, 0x04);  /* ICW3: 主 PIC IR2 连接从 PIC */
    outb(PIC2_DATA, 0x02);  /* ICW3: 从 PIC 连接到主 PIC IR2 */

    outb(PIC1_DATA, 0x01);  /* ICW4: 8086 模式 */
    outb(PIC2_DATA, 0x01);

    /* 屏蔽所有 IRQ（除了键盘） */
    outb(PIC1_DATA, 0xFD);  /* 11111101 - 只启用键盘 (IRQ1) */
    outb(PIC2_DATA, 0xFF);  /* 11111111 - 屏蔽所有 */
}

/**
 * 发送中断结束信号
 * 通知 PIC 中断处理完成
 */
void pic_send_eoi(uint8_t irq) {
    outb(PIC1_CMD, PIC_EOI);
    if (irq >= 8) {
        outb(PIC2_CMD, PIC_EOI);
    }
}

/**
 * 启用中断
 */
void enable_interrupts(void) {
    __asm__ volatile("sti");
}

/**
 * 禁用中断
 */
void disable_interrupts(void) {
    __asm__ volatile("cli");
}

/**
 * 注册中断处理函数
 */
void register_interrupt_handler(uint8_t n, isr_handler_t handler) {
    interrupt_handlers[n] = handler;
}

/* 外部汇编定义的 ISR 入口点 */
extern void isr0(void);  extern void isr1(void);  extern void isr2(void);
extern void isr3(void);  extern void isr4(void);  extern void isr5(void);
extern void isr6(void);  extern void isr7(void);  extern void isr8(void);
extern void isr9(void);  extern void isr10(void); extern void isr11(void);
extern void isr12(void); extern void isr13(void); extern void isr14(void);
extern void isr15(void); extern void isr16(void); extern void isr17(void);
extern void isr18(void); extern void isr19(void); extern void isr20(void);
extern void isr21(void); extern void isr22(void); extern void isr23(void);
extern void isr24(void); extern void isr25(void); extern void isr26(void);
extern void isr27(void); extern void isr28(void); extern void isr29(void);
extern void isr30(void); extern void isr31(void);

/* 外部汇编定义的 IRQ 入口点 */
extern void irq0(void);  extern void irq1(void);  extern void irq2(void);
extern void irq3(void);  extern void irq4(void);  extern void irq5(void);
extern void irq6(void);  extern void irq7(void);  extern void irq8(void);
extern void irq9(void);  extern void irq10(void); extern void irq11(void);
extern void irq12(void); extern void irq13(void); extern void irq14(void);
extern void irq15(void);

/**
 * 初始化中断服务程序
 * 设置所有 IDT 门并重新映射 PIC
 */
void isr_init(void) {
    /* 重新映射 PIC */
    pic_remap();

    /* 设置异常处理门（0-31） */
    /* 0x8E = P=1, DPL=0, Type=Interrupt Gate (32-bit) */
    idt_set_gate(0,  (uint32_t)isr0,  0x08, 0x8E);
    idt_set_gate(1,  (uint32_t)isr1,  0x08, 0x8E);
    idt_set_gate(2,  (uint32_t)isr2,  0x08, 0x8E);
    idt_set_gate(3,  (uint32_t)isr3,  0x08, 0x8E);
    idt_set_gate(4,  (uint32_t)isr4,  0x08, 0x8E);
    idt_set_gate(5,  (uint32_t)isr5,  0x08, 0x8E);
    idt_set_gate(6,  (uint32_t)isr6,  0x08, 0x8E);
    idt_set_gate(7,  (uint32_t)isr7,  0x08, 0x8E);
    idt_set_gate(8,  (uint32_t)isr8,  0x08, 0x8E);
    idt_set_gate(9,  (uint32_t)isr9,  0x08, 0x8E);
    idt_set_gate(10, (uint32_t)isr10, 0x08, 0x8E);
    idt_set_gate(11, (uint32_t)isr11, 0x08, 0x8E);
    idt_set_gate(12, (uint32_t)isr12, 0x08, 0x8E);
    idt_set_gate(13, (uint32_t)isr13, 0x08, 0x8E);
    idt_set_gate(14, (uint32_t)isr14, 0x08, 0x8E);
    idt_set_gate(15, (uint32_t)isr15, 0x08, 0x8E);
    idt_set_gate(16, (uint32_t)isr16, 0x08, 0x8E);
    idt_set_gate(17, (uint32_t)isr17, 0x08, 0x8E);
    idt_set_gate(18, (uint32_t)isr18, 0x08, 0x8E);
    idt_set_gate(19, (uint32_t)isr19, 0x08, 0x8E);
    idt_set_gate(20, (uint32_t)isr20, 0x08, 0x8E);
    idt_set_gate(21, (uint32_t)isr21, 0x08, 0x8E);
    idt_set_gate(22, (uint32_t)isr22, 0x08, 0x8E);
    idt_set_gate(23, (uint32_t)isr23, 0x08, 0x8E);
    idt_set_gate(24, (uint32_t)isr24, 0x08, 0x8E);
    idt_set_gate(25, (uint32_t)isr25, 0x08, 0x8E);
    idt_set_gate(26, (uint32_t)isr26, 0x08, 0x8E);
    idt_set_gate(27, (uint32_t)isr27, 0x08, 0x8E);
    idt_set_gate(28, (uint32_t)isr28, 0x08, 0x8E);
    idt_set_gate(29, (uint32_t)isr29, 0x08, 0x8E);
    idt_set_gate(30, (uint32_t)isr30, 0x08, 0x8E);
    idt_set_gate(31, (uint32_t)isr31, 0x08, 0x8E);

    /* 设置 IRQ 处理门（32-47） */
    idt_set_gate(32, (uint32_t)irq0,  0x08, 0x8E);
    idt_set_gate(33, (uint32_t)irq1,  0x08, 0x8E);
    idt_set_gate(34, (uint32_t)irq2,  0x08, 0x8E);
    idt_set_gate(35, (uint32_t)irq3,  0x08, 0x8E);
    idt_set_gate(36, (uint32_t)irq4,  0x08, 0x8E);
    idt_set_gate(37, (uint32_t)irq5,  0x08, 0x8E);
    idt_set_gate(38, (uint32_t)irq6,  0x08, 0x8E);
    idt_set_gate(39, (uint32_t)irq7,  0x08, 0x8E);
    idt_set_gate(40, (uint32_t)irq8,  0x08, 0x8E);
    idt_set_gate(41, (uint32_t)irq9,  0x08, 0x8E);
    idt_set_gate(42, (uint32_t)irq10, 0x08, 0x8E);
    idt_set_gate(43, (uint32_t)irq11, 0x08, 0x8E);
    idt_set_gate(44, (uint32_t)irq12, 0x08, 0x8E);
    idt_set_gate(45, (uint32_t)irq13, 0x08, 0x8E);
    idt_set_gate(46, (uint32_t)irq14, 0x08, 0x8E);
    idt_set_gate(47, (uint32_t)irq15, 0x08, 0x8E);
}

/**
 * 异常处理函数（由汇编调用）
 * 处理 CPU 异常（中断号 0-31）
 */
void isr_handler(registers regs) {
    /* 检查是否有注册的处理函数 */
    if (interrupt_handlers[regs.int_no] != NULL) {
        interrupt_handlers[regs.int_no](&regs);
    } else {
        /* 没有注册处理函数，显示错误信息并停止 */
        vga_print("\n!!! EXCEPTION: ");
        vga_print(exception_messages[regs.int_no]);
        vga_print(" !!!\n");
        vga_print("Interrupt: ");
        vga_print_int(regs.int_no);
        vga_print(", Error Code: ");
        vga_print_hex(regs.err_code);
        vga_print("\nSystem Halted.\n");

        /* 停止系统 */
        disable_interrupts();
        while (1) {
            __asm__ volatile("hlt");
        }
    }
}

/**
 * IRQ 处理函数（由汇编调用）
 * 处理硬件中断（中断号 32-47）
 */
void irq_handler(registers regs) {
    /* 计算原始 IRQ 号 */
    uint32_t irq = regs.int_no - 32;

    /* 检查是否有注册的处理函数 */
    if (interrupt_handlers[regs.int_no] != NULL) {
        interrupt_handlers[regs.int_no](&regs);
    }

    /* 发送 EOI 信号 */
    pic_send_eoi(irq);
}
