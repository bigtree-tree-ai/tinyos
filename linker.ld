/**
 * linker.ld - 内核链接脚本
 *
 * 告诉链接器如何组织内核的各个段
 * 设置内核的加载地址为 1MB（0x100000）
 */

/* 入口点 */
ENTRY(_start)

/* 虚拟地址偏移（如果启用高半部内核可以修改） */
VIRTUAL_OFFSET = 0;

SECTIONS
{
    /* 内核加载地址：1MB */
    . = 1M;

    /* 多引导头必须在最前面 */
    .multiboot ALIGN(4K) :
    {
        *(.multiboot)
    }

    /* 代码段 */
    .text ALIGN(4K) :
    {
        *(.text)
        *(.text.*)
    }

    /* 只读数据段 */
    .rodata ALIGN(4K) :
    {
        *(.rodata)
        *(.rodata.*)
    }

    /* 已初始化数据段 */
    .data ALIGN(4K) :
    {
        *(.data)
        *(.data.*)
    }

    /* 未初始化数据段（BSS） */
    .bss ALIGN(4K) :
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)
    }

    /* 丢弃不需要的段 */
    /DISCARD/ :
    {
        *(.comment)
        *(.eh_frame)
        *(.note.*)
    }
}
