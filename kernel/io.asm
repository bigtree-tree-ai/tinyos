/**
 * io.asm - CPU 端口 I/O 函数实现
 *
 * 使用汇编实现的端口读写函数
 * 因为 x86 的 in/out 指令只能在汇编中使用
 */

global inb
global outb
global inw
global outw

; uint8_t inb(uint16_t port)
; 从端口读取一个字节
inb:
    push    ebp
    mov     ebp, esp
    mov     edx, [ebp + 8]     ; 端口号
    xor     eax, eax           ; 清空返回值
    in      al, dx             ; 从端口读取字节到 al
    pop     ebp
    ret

; void outb(uint16_t port, uint8_t data)
; 向端口写入一个字节
outb:
    push    ebp
    mov     ebp, esp
    mov     edx, [ebp + 8]     ; 端口号
    mov     al, [ebp + 12]     ; 要写入的数据
    out     dx, al             ; 写入端口
    pop     ebp
    ret

; uint16_t inw(uint16_t port)
; 从端口读取一个字
inw:
    push    ebp
    mov     ebp, esp
    mov     edx, [ebp + 8]     ; 端口号
    xor     eax, eax           ; 清空返回值
    in      ax, dx             ; 从端口读取字到 ax
    pop     ebp
    ret

; void outw(uint16_t port, uint16_t data)
; 向端口写入一个字
outw:
    push    ebp
    mov     ebp, esp
    mov     edx, [ebp + 8]     ; 端口号
    mov     ax, [ebp + 12]     ; 要写入的数据
    out     dx, ax             ; 写入端口
    pop     ebp
    ret
