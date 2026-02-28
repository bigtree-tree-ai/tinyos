/**
 * string.c - 字符串操作函数实现
 *
 * 实现基本的字符串操作功能
 * 由于内核环境无法使用标准库，需要自己实现这些函数
 */

#include "string.h"

/**
 * 计算字符串长度
 * 遍历字符串直到遇到 '\0' 为止
 */
size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/**
 * 设置内存区域为指定值
 * 按字节设置，常用于清零或初始化内存
 */
void* memset(void* dest, uint8_t value, size_t count) {
    uint8_t* ptr = (uint8_t*)dest;
    while (count--) {
        *ptr++ = value;
    }
    return dest;
}

/**
 * 复制内存区域
 * 按字节复制，用于内存拷贝
 */
void* memcpy(void* dest, const void* src, size_t count) {
    uint8_t* d = (uint8_t*)dest;
    const uint8_t* s = (const uint8_t*)src;
    while (count--) {
        *d++ = *s++;
    }
    return dest;
}

/**
 * 比较两个字符串
 * 按字典序比较，区分大小写
 */
int strcmp(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(const uint8_t*)str1 - *(const uint8_t*)str2;
}

/**
 * 复制字符串
 * 包括结尾的 '\0'
 */
char* strcpy(char* dest, const char* src) {
    char* ret = dest;
    while ((*dest++ = *src++));
    return ret;
}

/**
 * 连接字符串
 * 将 src 追加到 dest 的末尾
 */
char* strcat(char* dest, const char* src) {
    char* ret = dest;
    /* 找到 dest 的末尾 */
    while (*dest) {
        dest++;
    }
    /* 复制 src */
    while ((*dest++ = *src++));
    return ret;
}

/**
 * 比较字符串前 n 个字符
 */
int strncmp(const char* str1, const char* str2, size_t n) {
    while (n > 0 && *str1 && (*str1 == *str2)) {
        str1++;
        str2++;
        n--;
    }
    if (n == 0) return 0;
    return *(const uint8_t*)str1 - *(const uint8_t*)str2;
}

/**
 * 复制字符串前 n 个字符
 */
char* strncpy(char* dest, const char* src, size_t n) {
    char* ret = dest;
    while (n > 0 && (*dest++ = *src++)) {
        n--;
    }
    /* 如果 src 比 n 短，填充 '\0' */
    while (n > 0) {
        *dest++ = '\0';
        n--;
    }
    return ret;
}
