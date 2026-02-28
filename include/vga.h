/**
 * vga.h - VGA 文本模式显示驱动声明
 *
 * VGA 文本模式是 x86 计算机最基础的显示方式
 * 内存地址 0xB8000 开始的 80x25 字符缓冲区
 * 每个字符占 2 字节：低字节是 ASCII 码，高字节是颜色属性
 */

#ifndef VGA_H
#define VGA_H

#include "types.h"

/* VGA 文本模式缓冲区地址 */
#define VGA_MEMORY      0xB8000
#define VGA_WIDTH       80      /* 屏幕宽度：80 列 */
#define VGA_HEIGHT      25      /* 屏幕高度：25 行 */

/* VGA 颜色定义 */
typedef enum {
    VGA_COLOR_BLACK         = 0,    /* 黑色 */
    VGA_COLOR_BLUE          = 1,    /* 蓝色 */
    VGA_COLOR_GREEN         = 2,    /* 绿色 */
    VGA_COLOR_CYAN          = 3,    /* 青色 */
    VGA_COLOR_RED           = 4,    /* 红色 */
    VGA_COLOR_MAGENTA       = 5,    /* 品红 */
    VGA_COLOR_BROWN         = 6,    /* 棕色 */
    VGA_COLOR_LIGHT_GREY    = 7,    /* 浅灰 */
    VGA_COLOR_DARK_GREY     = 8,    /* 深灰 */
    VGA_COLOR_LIGHT_BLUE    = 9,    /* 浅蓝 */
    VGA_COLOR_LIGHT_GREEN   = 10,   /* 浅绿 */
    VGA_COLOR_LIGHT_CYAN    = 11,   /* 浅青 */
    VGA_COLOR_LIGHT_RED     = 12,   /* 浅红 */
    VGA_COLOR_LIGHT_MAGENTA = 13,   /* 浅品红 */
    VGA_COLOR_LIGHT_BROWN   = 14,   /* 黄色 */
    VGA_COLOR_WHITE         = 15    /* 白色 */
} vga_color;

/* VGA 字符属性（颜色组合） */
typedef uint8_t vga_attribute;

/**
 * 创建 VGA 颜色属性
 * @param fg 前景色（文字颜色）
 * @param bg 背景色
 * @return 组合后的颜色属性
 */
vga_attribute vga_make_color(vga_color fg, vga_color bg);

/**
 * 创建 VGA 字符（字符 + 颜色属性）
 * @param c ASCII 字符
 * @param color 颜色属性
 * @return 完整的 VGA 字符（16位）
 */
uint16_t vga_make_entry(char c, vga_attribute color);

/**
 * 初始化 VGA 显示
 * 设置默认颜色，清空屏幕
 */
void vga_init(void);

/**
 * 设置当前颜色
 * @param color 颜色属性
 */
void vga_set_color(vga_attribute color);

/**
 * 清空屏幕
 * 用空格填充整个屏幕
 */
void vga_clear(void);

/**
 * 在指定位置输出字符
 * @param c 字符
 * @param x 列坐标（0-79）
 * @param y 行坐标（0-24）
 */
void vga_put_char_at(char c, uint8_t x, uint8_t y);

/**
 * 输出字符（自动处理光标位置和滚动）
 * @param c 字符
 */
void vga_put_char(char c);

/**
 * 输出字符串
 * @param str 字符串指针
 */
void vga_print(const char* str);

/**
 * 输出带颜色的字符串
 * @param str 字符串指针
 * @param color 颜色属性
 */
void vga_print_color(const char* str, vga_attribute color);

/**
 * 输出整数（十进制）
 * @param num 整数值
 */
void vga_print_int(int num);

/**
 * 输出十六进制数
 * @param num 整数值
 */
void vga_print_hex(uint32_t num);

/**
 * 更新硬件光标位置
 * @param x 列坐标
 * @param y 行坐标
 */
void vga_update_cursor(uint8_t x, uint8_t y);

/**
 * 获取当前光标 X 坐标
 */
uint8_t vga_get_cursor_x(void);

/**
 * 获取当前光标 Y 坐标
 */
uint8_t vga_get_cursor_y(void);

#endif /* VGA_H */
