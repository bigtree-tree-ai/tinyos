/**
 * isr.h - 中断服务程序 (ISR) 声明
 *
 * ISR 是处理中断和异常的函数
 * 分为两类：
 * 1. 异常处理程序：处理 CPU 异常（除零、页错误等）
 * 2. IRQ 处理程序：处理硬件中断（定时器、键盘等）
 */

#ifndef ISR_H
#define ISR_H

#include "types.h"

/**
 * 中断上下文结构
 * 保存中断发生时的寄存器状态
 * 由汇编代码压栈，传递给 C 处理函数
 */
typedef struct {
    uint32_t gs, fs, es, ds;      /* 段寄存器 */
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;  /* 通用寄存器 */
    uint32_t int_no, err_code;    /* 中断号和错误码 */
    uint32_t eip, cs, eflags, useresp, ss;  /* CPU 自动压栈的内容 */
} registers;

/**
 * 中断处理函数指针类型
 */
typedef void (*isr_handler_t)(registers*);

/**
 * 初始化中断服务程序
 * 注册所有异常和 IRQ 处理程序
 */
void isr_init(void);

/**
 * 注册中断处理函数
 * @param n 中断向量号
 * @param handler 处理函数
 */
void register_interrupt_handler(uint8_t n, isr_handler_t handler);

/**
 * 初始化可编程中断控制器 (PIC)
 * 重新映射 IRQ 到向量 32-47
 */
void pic_remap(void);

/**
 * 发送中断结束信号 (EOI)
 * @param irq IRQ 号
 */
void pic_send_eoi(uint8_t irq);

/**
 * 启用中断
 */
void enable_interrupts(void);

/**
 * 禁用中断
 */
void disable_interrupts(void);

/* 异常处理函数（由汇编调用） */
void isr_handler(registers regs);
void irq_handler(registers regs);

#endif /* ISR_H */
