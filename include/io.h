/**
 * io.h - CPU 端口 I/O 函数声明
 *
 * 提供 x86 架构下的端口读写功能
 * 用于与硬件设备（如键盘控制器、VGA等）通信
 */

#ifndef IO_H
#define IO_H

#include "types.h"

/**
 * 从指定端口读取一个字节
 * @param port 端口号
 * @return 读取的字节值
 */
uint8_t inb(uint16_t port);

/**
 * 向指定端口写入一个字节
 * @param port 端口号
 * @param data 要写入的字节值
 */
void outb(uint16_t port, uint8_t data);

/**
 * 从指定端口读取一个字（2字节）
 * @param port 端口号
 * @return 读取的字值
 */
uint16_t inw(uint16_t port);

/**
 * 向指定端口写入一个字（2字节）
 * @param port 端口号
 * @param data 要写入的字值
 */
void outw(uint16_t port, uint16_t data);

#endif /* IO_H */
