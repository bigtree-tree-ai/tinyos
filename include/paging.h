/**
 * paging.h - 内存分页管理声明
 *
 * 分页是 x86 内存管理的核心机制
 * 将线性地址转换为物理地址，提供内存保护和虚拟内存支持
 *
 * 32 位架构下：
 * - 页大小：4KB
 * - 页表项：1024 个
 * - 页目录项：1024 个
 * - 可寻址空间：4GB
 */

#ifndef PAGING_H
#define PAGING_H

#include "types.h"

/* 页大小 */
#define PAGE_SIZE       4096    /* 4KB */

/* 页表/页目录条目数 */
#define PAGE_ENTRIES    1024

/* 页目录和页表标志 */
#define PAGE_PRESENT    0x01    /* 存在位 */
#define PAGE_WRITABLE   0x02    /* 可写 */
#define PAGE_USER       0x04    /* 用户可访问 */
#define PAGE_WRITETHRU  0x08    /* 写穿透 */
#define PAGE_NOCACHE    0x10    /* 禁用缓存 */
#define PAGE_ACCESSED   0x20    /* 已访问 */
#define PAGE_DIRTY      0x40    /* 已修改（仅页表） */
#define PAGE_4MB        0x80    /* 4MB 页（仅页目录） */
#define PAGE_GLOBAL     0x100   /* 全局页 */

/**
 * 页目录条目结构（4 字节）
 */
typedef struct {
    uint32_t present    : 1;    /* 存在位 */
    uint32_t writable   : 1;    /* 可写位 */
    uint32_t user       : 1;    /* 用户/内核位 */
    uint32_t writethru  : 1;    /* 写穿透 */
    uint32_t nocache    : 1;    /* 禁用缓存 */
    uint32_t accessed   : 1;    /* 已访问 */
    uint32_t reserved   : 1;    /* 保留 */
    uint32_t size       : 1;    /* 页大小（0=4KB, 1=4MB） */
    uint32_t global     : 1;    /* 全局页 */
    uint32_t available  : 3;    /* 可用位 */
    uint32_t frame      : 20;   /* 页表物理地址（4KB 对齐） */
} __attribute__((packed)) page_dir_entry;

/**
 * 页表条目结构（4 字节）
 */
typedef struct {
    uint32_t present    : 1;    /* 存在位 */
    uint32_t writable   : 1;    /* 可写位 */
    uint32_t user       : 1;    /* 用户/内核位 */
    uint32_t writethru  : 1;    /* 写穿透 */
    uint32_t nocache    : 1;    /* 禁用缓存 */
    uint32_t accessed   : 1;    /* 已访问 */
    uint32_t dirty      : 1;    /* 已修改 */
    uint32_t pat        : 1;    /* 页属性表索引 */
    uint32_t global     : 1;    /* 全局页 */
    uint32_t available  : 3;    /* 可用位 */
    uint32_t frame      : 20;   /* 物理页帧地址（4KB 对齐） */
} __attribute__((packed)) page_table_entry;

/**
 * 页目录结构（4KB，1024 条目）
 */
typedef struct {
    page_dir_entry entries[PAGE_ENTRIES];
} __attribute__((packed, aligned(PAGE_SIZE))) page_directory;

/**
 * 页表结构（4KB，1024 条目）
 */
typedef struct {
    page_table_entry entries[PAGE_ENTRIES];
} __attribute__((packed, aligned(PAGE_SIZE))) page_table;

/**
 * 初始化分页
 * 设置页目录和身份映射
 */
void paging_init(void);

/**
 * 获取当前页目录
 * @return 页目录物理地址
 */
uint32_t get_current_page_directory(void);

/**
 * 切换页目录
 * @param dir 页目录物理地址
 */
void switch_page_directory(page_directory* dir);

/**
 * 分配一个物理页并映射到指定虚拟地址
 * @param addr 虚拟地址（必须页对齐）
 * @param is_kernel 是否为内核页
 * @param is_writable 是否可写
 */
void alloc_page(void* addr, int is_kernel, int is_writable);

/**
 * 释放一个映射页
 * @param addr 虚拟地址
 */
void free_page(void* addr);

#endif /* PAGING_H */
