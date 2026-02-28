/**
 * keyboard.h - 键盘驱动声明
 *
 * 处理 PS/2 键盘输入
 * 使用中断方式接收按键事件
 */

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "types.h"

/* 键盘数据端口 */
#define KB_DATA_PORT    0x60
#define KB_STATUS_PORT  0x64
#define KB_CMD_PORT     0x64

/* 键盘状态 */
#define KB_BUF_FULL     0x01    /* 输出缓冲区满 */

/* 特殊键扫描码 */
#define KB_SCANCODE_RELEASE  0x80  /* 释放键标志 */
#define KB_SCANCODE_EXTENDED 0xE0  /* 扩展键前缀 */

/**
 * 初始化键盘驱动
 * 注册键盘中断处理函数
 */
void keyboard_init(void);

/**
 * 获取键盘缓冲区中的字符
 * @return 字符（如果没有则返回 0）
 */
char keyboard_getchar(void);

/**
 * 检查键盘缓冲区是否有数据
 * @return 有数据返回 1，否则返回 0
 */
int keyboard_has_data(void);

/**
 * 键盘中断处理函数（内部使用）
 */
void keyboard_handler(void);

#endif /* KEYBOARD_H */
