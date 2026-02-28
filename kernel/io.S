/**
 * io.S - CPU 端口 I/O 函数实现 (GAS 语法)
 *
 * 使用汇编实现的端口读写函数
 */

.global inb
.global outb
.global inw
.global outw

/**
 * uint8_t inb(uint16_t port)
 * 从端口读取一个字节
 */
inb:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %edx       /* 端口号 */
    xor %eax, %eax          /* 清空返回值 */
    in %dx, %al             /* 从端口读取字节到 al */
    pop %ebp
    ret

/**
 * void outb(uint16_t port, uint8_t data)
 * 向端口写入一个字节
 */
outb:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %edx       /* 端口号 */
    mov 12(%ebp), %al       /* 要写入的数据 */
    out %al, %dx            /* 写入端口 */
    pop %ebp
    ret

/**
 * uint16_t inw(uint16_t port)
 * 从端口读取一个字
 */
inw:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %edx       /* 端口号 */
    xor %eax, %eax          /* 清空返回值 */
    in %dx, %ax             /* 从端口读取字到 ax */
    pop %ebp
    ret

/**
 * void outw(uint16_t port, uint16_t data)
 * 向端口写入一个字
 */
outw:
    push %ebp
    mov %esp, %ebp
    mov 8(%ebp), %edx       /* 端口号 */
    mov 12(%ebp), %ax       /* 要写入的数据 */
    out %ax, %dx            /* 写入端口 */
    pop %ebp
    ret
