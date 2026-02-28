/**
 * vga.c - VGA 文本模式显示驱动实现
 *
 * 实现 VGA 文本模式的字符输出功能
 * 直接操作显存 0xB8000 进行显示
 */

#include "vga.h"
#include "string.h"
#include "io.h"

/* VGA 控制端口 */
#define VGA_CTRL_REGISTER   0x3D4   /* VGA 控制寄存器端口 */
#define VGA_DATA_REGISTER   0x3D5   /* VGA 数据寄存器端口 */
#define VGA_CURSOR_HIGH     14      /* 光标高字节 */
#define VGA_CURSOR_LOW      15      /* 光标低字节 */

/* 全局变量：当前光标位置和颜色 */
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;
static vga_attribute current_color;

/* VGA 显存指针 */
static volatile uint16_t* const vga_buffer = (volatile uint16_t*)VGA_MEMORY;

/**
 * 创建 VGA 颜色属性
 * 前景色占低 4 位，背景色占高 4 位
 */
vga_attribute vga_make_color(vga_color fg, vga_color bg) {
    return fg | (bg << 4);
}

/**
 * 创建 VGA 字符条目
 * 低字节是字符，高字节是颜色属性
 */
uint16_t vga_make_entry(char c, vga_attribute color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

/**
 * 初始化 VGA 显示
 * 设置默认颜色为白底黑字，清空屏幕
 */
void vga_init(void) {
    current_color = vga_make_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_clear();
}

/**
 * 设置当前颜色
 */
void vga_set_color(vga_attribute color) {
    current_color = color;
}

/**
 * 清空屏幕
 * 用空格填充整个 80x25 的屏幕
 */
void vga_clear(void) {
    /* 用空格填充整个屏幕 */
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_put_char_at(' ', x, y);
        }
    }
    /* 重置光标位置 */
    cursor_x = 0;
    cursor_y = 0;
    vga_update_cursor(0, 0);
}

/**
 * 在指定位置输出字符
 * 直接写入显存的对应位置
 */
void vga_put_char_at(char c, uint8_t x, uint8_t y) {
    /* 计算在显存中的偏移量 */
    const size_t index = y * VGA_WIDTH + x;
    vga_buffer[index] = vga_make_entry(c, current_color);
}

/**
 * 屏幕向上滚动一行
 * 将所有行向上移动一行，最后一行清空
 */
static void vga_scroll(void) {
    /* 将每行的内容复制到上一行 */
    for (int y = 0; y < VGA_HEIGHT - 1; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            const size_t src_index = (y + 1) * VGA_WIDTH + x;
            const size_t dst_index = y * VGA_WIDTH + x;
            vga_buffer[dst_index] = vga_buffer[src_index];
        }
    }
    /* 清空最后一行 */
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_put_char_at(' ', x, VGA_HEIGHT - 1);
    }
    cursor_y = VGA_HEIGHT - 1;
}

/**
 * 输出字符（自动处理光标位置和滚动）
 * 支持换行符 '\n' 和制表符 '\t'
 */
void vga_put_char(char c) {
    /* 处理特殊字符 */
    if (c == '\n') {
        /* 换行 */
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\t') {
        /* 制表符，移动到下一个 8 的倍数位置 */
        cursor_x = (cursor_x + 8) & ~7;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    } else if (c == '\r') {
        /* 回车，光标移到行首 */
        cursor_x = 0;
    } else if (c == '\b') {
        /* 退格 */
        if (cursor_x > 0) {
            cursor_x--;
            vga_put_char_at(' ', cursor_x, cursor_y);
        }
    } else {
        /* 普通字符 */
        vga_put_char_at(c, cursor_x, cursor_y);
        cursor_x++;

        /* 行满，换行 */
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    /* 屏幕满，滚动 */
    if (cursor_y >= VGA_HEIGHT) {
        vga_scroll();
    }
}

/**
 * 输出字符串
 */
void vga_print(const char* str) {
    while (*str) {
        vga_put_char(*str++);
    }
}

/**
 * 输出带颜色的字符串
 */
void vga_print_color(const char* str, vga_attribute color) {
    vga_attribute old_color = current_color;
    current_color = color;
    vga_print(str);
    current_color = old_color;
}

/**
 * 输出整数（十进制）
 * 通过递归方式输出每一位
 */
void vga_print_int(int num) {
    char buffer[32];
    int i = 0;
    int is_negative = 0;

    /* 处理负数 */
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    /* 处理 0 的特殊情况 */
    if (num == 0) {
        vga_put_char('0');
        return;
    }

    /* 将数字转换为字符串（逆序） */
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    /* 输出负号 */
    if (is_negative) {
        vga_put_char('-');
    }

    /* 逆序输出 */
    while (i > 0) {
        vga_put_char(buffer[--i]);
    }
}

/**
 * 输出十六进制数
 * 格式：0x 前缀 + 8位十六进制数
 */
void vga_print_hex(uint32_t num) {
    const char hex_chars[] = "0123456789ABCDEF";

    vga_print("0x");

    /* 从最高位开始输出 */
    for (int i = 28; i >= 0; i -= 4) {
        vga_put_char(hex_chars[(num >> i) & 0xF]);
    }
}

/**
 * 更新硬件光标位置
 * 通过 VGA 端口设置光标位置
 */
void vga_update_cursor(uint8_t x, uint8_t y) {
    uint16_t position = y * VGA_WIDTH + x;

    /* 设置光标低字节 */
    outb(VGA_CTRL_REGISTER, VGA_CURSOR_LOW);
    outb(VGA_DATA_REGISTER, (uint8_t)(position & 0xFF));

    /* 设置光标高字节 */
    outb(VGA_CTRL_REGISTER, VGA_CURSOR_HIGH);
    outb(VGA_DATA_REGISTER, (uint8_t)((position >> 8) & 0xFF));
}

/**
 * 获取当前光标 X 坐标
 */
uint8_t vga_get_cursor_x(void) {
    return cursor_x;
}

/**
 * 获取当前光标 Y 坐标
 */
uint8_t vga_get_cursor_y(void) {
    return cursor_y;
}
