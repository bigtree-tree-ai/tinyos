/**
 * keyboard.c - 键盘驱动实现
 *
 * 实现 PS/2 键盘的输入处理
 * 使用环形缓冲区存储按键
 */

#include "keyboard.h"
#include "isr.h"
#include "idt.h"
#include "io.h"
#include "vga.h"

/* 键盘缓冲区大小 */
#define KB_BUFFER_SIZE 256

/* 键盘缓冲区 */
static char kb_buffer[KB_BUFFER_SIZE];
static int kb_buffer_head = 0;
static int kb_buffer_tail = 0;

/* 当前按键状态 */
static int extended_key = 0;      /* 是否是扩展键 */
static int shift_pressed = 0;     /* Shift 键状态 */
static int ctrl_pressed = 0;      /* Ctrl 键状态 */
static int alt_pressed = 0;       /* Alt 键状态 */
static int caps_lock = 0;         /* Caps Lock 状态 */
static int num_lock = 0;          /* Num Lock 状态 */

/**
 * 美式键盘扫描码到 ASCII 映射表
 * 扫描码 0-53 对应的普通字符
 */
static const char scancode_to_ascii[] = {
    0,    0,   '1', '2', '3', '4', '5', '6',    /* 00-07 */
    '7', '8', '9', '0', '-', '=', '\b', '\t',   /* 08-15 */
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',     /* 16-23 */
    'o', 'p', '[', ']', '\n', 0,    'a', 's',   /* 24-31: 0x1E 是左 Ctrl */
    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',     /* 32-39 */
    '\'', '`', 0,    '\\', 'z', 'x', 'c', 'v',  /* 40-47: 0x2A 是左 Shift */
    'b', 'n', 'm', ',', '.', '/', 0,    '*',    /* 48-55: 0x36 是右 Shift */
    0,    ' ', 0,    0,    0,    0,    0,    0,  /* 56-63: 0x38 是左 Alt, 0x39 是空格 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 64-71 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 72-79 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 80-87 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 88-95 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 96-103 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 104-111 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 112-119 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 120-127 */
};

/**
 * Shift 键按下时的映射表
 */
static const char scancode_to_ascii_shift[] = {
    0,    0,   '!', '@', '#', '$', '%', '^',    /* 00-07 */
    '&', '*', '(', ')', '_', '+', '\b', '\t',   /* 08-15 */
    'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I',     /* 16-23 */
    'O', 'P', '{', '}', '\n', 0,    'A', 'S',   /* 24-31 */
    'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',     /* 32-39 */
    '"',  '~', 0,    '|', 'Z', 'X', 'C', 'V',   /* 40-47 */
    'B', 'N', 'M', '<', '>', '?', 0,    '*',    /* 48-55 */
    0,    ' ', 0,    0,    0,    0,    0,    0,  /* 56-63 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 64-71 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 72-79 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 80-87 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 88-95 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 96-103 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 104-111 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 112-119 */
    0,    0,    0,    0,    0,    0,    0,    0,  /* 120-127 */
};

/**
 * 将扫描码转换为 ASCII 字符
 * 考虑 Shift 和 Caps Lock 状态
 */
static char scancode_to_char(uint8_t scancode) {
    char c;

    if (scancode >= sizeof(scancode_to_ascii)) {
        return 0;
    }

    /* 根据状态选择映射表 */
    if (shift_pressed) {
        c = scancode_to_ascii_shift[scancode];
    } else {
        c = scancode_to_ascii[scancode];
    }

    /* 处理 Caps Lock（只影响字母） */
    if (caps_lock && c >= 'a' && c <= 'z') {
        c -= 32;
    } else if (caps_lock && c >= 'A' && c <= 'Z') {
        c += 32;
    }

    return c;
}

/**
 * 键盘中断处理函数
 * 读取扫描码并处理
 */
void keyboard_handler(void) {
    /* 读取扫描码 */
    uint8_t scancode = inb(KB_DATA_PORT);

    /* 处理扩展键前缀 */
    if (scancode == KB_SCANCODE_EXTENDED) {
        extended_key = 1;
        return;
    }

    /* 检查是按下还是释放 */
    int released = (scancode & KB_SCANCODE_RELEASE) != 0;
    scancode &= ~KB_SCANCODE_RELEASE;

    /* 处理特殊键 */
    switch (scancode) {
        case 0x2A:  /* 左 Shift */
        case 0x36:  /* 右 Shift */
            shift_pressed = !released;
            return;

        case 0x1D:  /* Ctrl */
            ctrl_pressed = !released;
            return;

        case 0x38:  /* Alt */
            alt_pressed = !released;
            return;

        case 0x3A:  /* Caps Lock */
            if (!released) {
                caps_lock = !caps_lock;
            }
            return;

        case 0x45:  /* Num Lock */
            if (!released) {
                num_lock = !num_lock;
            }
            return;
    }

    /* 只处理按下事件 */
    if (released) {
        return;
    }

    /* 转换为 ASCII 字符 */
    char c = scancode_to_char(scancode);

    /* 如果是有效字符，加入缓冲区 */
    if (c != 0) {
        int next_head = (kb_buffer_head + 1) % KB_BUFFER_SIZE;
        if (next_head != kb_buffer_tail) {
            kb_buffer[kb_buffer_head] = c;
            kb_buffer_head = next_head;
        }
    }
}

/**
 * 键盘中断处理包装函数
 */
static void keyboard_interrupt_handler(registers* regs) {
    (void)regs;
    keyboard_handler();
}

/**
 * 初始化键盘驱动
 */
void keyboard_init(void) {
    /* 清空缓冲区 */
    kb_buffer_head = 0;
    kb_buffer_tail = 0;

    /* 清空键盘控制器的缓冲区 */
    /* 读取并丢弃所有待处理的数据 */
    uint8_t temp;
    for (int i = 0; i < 10; i++) {
        /* 检查是否有数据可读 */
        if (inb(KB_STATUS_PORT) & KB_BUF_FULL) {
            temp = inb(KB_DATA_PORT);
            (void)temp;  /* 丢弃数据 */
        }
    }

    /* 注册键盘中断处理函数 */
    register_interrupt_handler(IRQ_KEYBOARD, keyboard_interrupt_handler);
}

/**
 * 检查键盘缓冲区是否有数据
 */
int keyboard_has_data(void) {
    return kb_buffer_head != kb_buffer_tail;
}

/**
 * 获取键盘缓冲区中的字符
 */
char keyboard_getchar(void) {
    if (kb_buffer_head == kb_buffer_tail) {
        return 0;
    }

    char c = kb_buffer[kb_buffer_tail];
    kb_buffer_tail = (kb_buffer_tail + 1) % KB_BUFFER_SIZE;
    return c;
}
