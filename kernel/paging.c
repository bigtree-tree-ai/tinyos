/**
 * paging.c - 内存分页管理实现
 *
 * 实现基本的分页功能，包括身份映射
 */

#include "paging.h"
#include "string.h"
#include "vga.h"
#include "io.h"

/* 页目录（必须在页边界对齐） */
static page_directory kernel_page_dir __attribute__((aligned(PAGE_SIZE)));

/* 页表（用于身份映射前 4MB） */
static page_table kernel_page_table __attribute__((aligned(PAGE_SIZE)));

/* 当前页目录 */
static page_directory* current_directory = NULL;

/**
 * 获取当前页目录的物理地址
 */
uint32_t get_current_page_directory(void) {
    uint32_t cr3;
    __asm__ volatile("mov %%cr3, %0" : "=r"(cr3));
    return cr3;
}

/**
 * 切换页目录
 * 更新 CR3 寄存器
 */
void switch_page_directory(page_directory* dir) {
    current_directory = dir;
    __asm__ volatile("mov %0, %%cr3" :: "r"((uint32_t)dir));
}

/**
 * 启用分页
 * 设置 CR0 寄存器的 PG 位
 */
static void enable_paging(void) {
    uint32_t cr0;
    __asm__ volatile("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x80000000;  /* 设置 PG 位 */
    __asm__ volatile("mov %0, %%cr0" :: "r"(cr0));
}

/**
 * 分配一个物理页并映射到指定虚拟地址
 *
 * 注意：这是一个简化实现，假设物理内存从 0 开始
 * 真正的实现需要物理内存管理器
 */
void alloc_page(void* addr, int is_kernel, int is_writable) {
    uint32_t virtual_addr = (uint32_t)addr;

    /* 确保地址页对齐 */
    if (virtual_addr % PAGE_SIZE != 0) {
        return;
    }

    /* 获取页目录索引和页表索引 */
    uint32_t dir_index = virtual_addr >> 22;
    uint32_t table_index = (virtual_addr >> 12) & 0x3FF;

    /* 简化实现：直接使用身份映射的物理地址 */
    uint32_t phys_addr = virtual_addr;

    /* 设置页表条目 */
    page_table_entry* entry = &kernel_page_table.entries[table_index];

    entry->present = 1;
    entry->writable = is_writable ? 1 : 0;
    entry->user = is_kernel ? 0 : 1;
    entry->frame = phys_addr >> 12;
}

/**
 * 释放一个映射页
 */
void free_page(void* addr) {
    uint32_t virtual_addr = (uint32_t)addr;

    if (virtual_addr % PAGE_SIZE != 0) {
        return;
    }

    uint32_t table_index = (virtual_addr >> 12) & 0x3FF;
    kernel_page_table.entries[table_index].present = 0;

    /* 刷新 TLB */
    __asm__ volatile("invlpg (%0)" :: "r"(virtual_addr) : "memory");
}

/**
 * 初始化分页
 *
 * 设置身份映射：
 * - 虚拟地址 0x00000000 - 0x003FFFFF 映射到物理地址 0x00000000 - 0x003FFFFF
 * - 这是前 4MB 的内存空间
 */
void paging_init(void) {
    vga_print("Initializing paging...\n");

    /* 清零页目录 */
    memset(&kernel_page_dir, 0, sizeof(page_directory));

    /* 清零页表 */
    memset(&kernel_page_table, 0, sizeof(page_table));

    /* 设置身份映射：前 4MB */
    /* 每个页表条目对应一个 4KB 页 */
    for (int i = 0; i < PAGE_ENTRIES; i++) {
        page_table_entry* entry = &kernel_page_table.entries[i];

        /* 物理地址 = 页号 * 页大小 */
        uint32_t phys_addr = i * PAGE_SIZE;

        entry->present = 1;             /* 页存在 */
        entry->writable = 1;            /* 可写 */
        entry->user = 0;                /* 内核模式 */
        entry->frame = phys_addr >> 12; /* 物理页帧号 */
    }

    /* 设置页目录的第一个条目指向页表 */
    kernel_page_dir.entries[0].present = 1;
    kernel_page_dir.entries[0].writable = 1;
    kernel_page_dir.entries[0].user = 0;
    kernel_page_dir.entries[0].frame = ((uint32_t)&kernel_page_table) >> 12;

    /* 切换到新页目录 */
    switch_page_directory(&kernel_page_dir);

    /* 启用分页 */
    enable_paging();

    vga_print("Paging enabled successfully!\n");
    vga_print("  - Identity mapped first 4MB of memory\n");
    vga_print("  - Page size: 4KB\n");
}
