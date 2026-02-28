/**
 * types.h - 基本类型定义
 *
 * 定义操作系统内核中使用的基本数据类型
 * 这些类型确保在不同编译器下的一致性
 */

#ifndef TYPES_H
#define TYPES_H

/* 无符号整数类型 */
typedef unsigned char      uint8_t;   /* 8位无符号整数 */
typedef unsigned short     uint16_t;  /* 16位无符号整数 */
typedef unsigned int       uint32_t;  /* 32位无符号整数 */
typedef unsigned long long uint64_t;  /* 64位无符号整数 */

/* 有符号整数类型 */
typedef signed char        int8_t;    /* 8位有符号整数 */
typedef signed short       int16_t;   /* 16位有符号整数 */
typedef signed int         int32_t;   /* 32位有符号整数 */
typedef signed long long   int64_t;   /* 64位有符号整数 */

/* 大小类型 */
typedef uint32_t size_t;              /* 用于表示大小 */
typedef int32_t  ssize_t;             /* 有符号大小 */

/* 布尔类型 */
typedef enum { false = 0, true = 1 } bool;

/* NULL 指针定义 */
#define NULL ((void*)0)

#endif /* TYPES_H */
