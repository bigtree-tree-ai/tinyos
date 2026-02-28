/**
 * string.h - 字符串操作函数声明
 *
 * 提供基本的字符串操作功能
 * 类似于标准 C 库的 string.h
 */

#ifndef STRING_H
#define STRING_H

#include "types.h"

/**
 * 计算字符串长度
 * @param str 字符串指针
 * @return 字符串长度（不包括结尾的 '\0'）
 */
size_t strlen(const char* str);

/**
 * 设置内存区域为指定值
 * @param dest 目标内存地址
 * @param value 要设置的值
 * @param count 字节数
 * @return 目标内存地址
 */
void* memset(void* dest, uint8_t value, size_t count);

/**
 * 复制内存区域
 * @param dest 目标地址
 * @param src 源地址
 * @param count 字节数
 * @return 目标地址
 */
void* memcpy(void* dest, const void* src, size_t count);

/**
 * 比较两个字符串
 * @param str1 第一个字符串
 * @param str2 第二个字符串
 * @return 0 表示相等，<0 表示 str1<str2，>0 表示 str1>str2
 */
int strcmp(const char* str1, const char* str2);

/**
 * 复制字符串
 * @param dest 目标地址
 * @param src 源字符串
 * @return 目标地址
 */
char* strcpy(char* dest, const char* src);

/**
 * 连接字符串
 * @param dest 目标字符串
 * @param src 源字符串
 * @return 目标字符串
 */
char* strcat(char* dest, const char* src);

/**
 * 比较字符串前 n 个字符
 * @param str1 第一个字符串
 * @param str2 第二个字符串
 * @param n 最大比较字符数
 * @return 0 表示相等
 */
int strncmp(const char* str1, const char* str2, size_t n);

/**
 * 复制字符串前 n 个字符
 * @param dest 目标地址
 * @param src 源字符串
 * @param n 最大复制字符数
 * @return 目标地址
 */
char* strncpy(char* dest, const char* src, size_t n);

#endif /* STRING_H */
