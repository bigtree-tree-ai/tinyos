/**
 * shell.h - Shell 命令行接口声明
 *
 * 实现一个简单的命令行 Shell
 * 支持基本命令：ls, pwd, cd, cat, echo, mkdir, rm, clear, help
 */

#ifndef SHELL_H
#define SHELL_H

#include "types.h"

/* Shell 命令缓冲区大小 */
#define SHELL_BUFFER_SIZE   256
#define SHELL_MAX_ARGS      16
#define SHELL_MAX_ARG_LEN   64

/**
 * 初始化 Shell
 */
void shell_init(void);

/**
 * 运行 Shell 主循环
 */
void shell_run(void);

/**
 * 处理一行输入
 * @param line 输入行
 */
void shell_process_line(const char* line);

/**
 * 执行命令
 * @param cmd 命令名
 * @param argc 参数数量
 * @param argv 参数数组
 * @return 返回码
 */
int shell_execute(const char* cmd, int argc, char** argv);

/**
 * 显示命令提示符
 */
void shell_show_prompt(void);

/**
 * 读取一行输入
 * @param buffer 输入缓冲区
 * @param size 缓冲区大小
 * @return 读取的字符数
 */
int shell_read_line(char* buffer, int size);

/**
 * 解析命令行
 * @param line 输入行
 * @param argc 输出参数数量
 * @param argv 输出参数数组
 */
void shell_parse_line(const char* line, int* argc, char** argv);

#endif /* SHELL_H */
