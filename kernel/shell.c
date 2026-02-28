/**
 * shell.c - Shell 命令行接口实现
 *
 * 实现一个简单的命令行 Shell
 * 支持基本命令的解析和执行
 */

#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "string.h"
#include "fs.h"

/* 命令缓冲区 */
static char cmd_buffer[SHELL_BUFFER_SIZE];
static int cmd_pos = 0;

/* 参数数组 */
static char argv_strings[SHELL_MAX_ARGS][SHELL_MAX_ARG_LEN];
static char* argv[SHELL_MAX_ARGS];

/*===========================================
 * 内置命令实现
 *===========================================*/

/**
 * help 命令 - 显示帮助信息
 */
static int cmd_help(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_print("\n");
    vga_print("TinyOS Shell - Available Commands:\n");
    vga_print("==================================\n");
    vga_print("\n");
    vga_print("  help          - Show this help message\n");
    vga_print("  clear         - Clear the screen\n");
    vga_print("  ls [path]     - List directory contents\n");
    vga_print("  pwd           - Print working directory\n");
    vga_print("  cd <dir>      - Change directory\n");
    vga_print("  mkdir <name>  - Create a directory\n");
    vga_print("  cat <file>    - Display file contents\n");
    vga_print("  echo <text>   - Print text to screen\n");
    vga_print("  touch <name>  - Create an empty file\n");
    vga_print("  rm <file>     - Remove a file\n");
    vga_print("  whoami        - Display current user\n");
    vga_print("  date          - Display current date\n");
    vga_print("  uname         - Display system information\n");
    vga_print("  exit          - Exit shell (halt system)\n");
    vga_print("\n");

    return 0;
}

/**
 * clear 命令 - 清屏
 */
static int cmd_clear(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_clear();
    return 0;
}

/**
 * ls 命令 - 列出目录内容
 */
static int cmd_ls(int argc, char** argv) {
    const char* path = NULL;
    if (argc > 1) {
        path = argv[1];
    }

    fs_dirent entries[32];
    int count = fs_listdir(path, entries, 32);

    if (count == 0) {
        vga_print("(empty directory)\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        /* 显示类型标记和名称 - 简化版本 */
        if (entries[i].type == FS_TYPE_DIR) {
            vga_print("d ");
            vga_print(entries[i].name);
            vga_print("/");
        } else {
            vga_print("- ");
            vga_print(entries[i].name);
            vga_print(" (");
            vga_print_int(entries[i].size);
            vga_print(" bytes)");
        }

        vga_print("\n");
    }

    return 0;
}

/**
 * pwd 命令 - 显示当前目录
 */
static int cmd_pwd(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_print(fs_getcwd());
    vga_print("\n");
    return 0;
}

/**
 * cd 命令 - 切换目录
 */
static int cmd_cd(int argc, char** argv) {
    if (argc < 2) {
        vga_print("Usage: cd <directory>\n");
        return 1;
    }

    if (fs_chdir(argv[1]) != 0) {
        vga_print("cd: ");
        vga_print(argv[1]);
        vga_print(": No such directory\n");
        return 1;
    }

    return 0;
}

/**
 * mkdir 命令 - 创建目录
 */
static int cmd_mkdir(int argc, char** argv) {
    if (argc < 2) {
        vga_print("Usage: mkdir <name>\n");
        return 1;
    }

    if (fs_mkdir(argv[1]) != 0) {
        vga_print("mkdir: cannot create directory '");
        vga_print(argv[1]);
        vga_print("'\n");
        return 1;
    }

    return 0;
}

/**
 * cat 命令 - 显示文件内容
 */
static int cmd_cat(int argc, char** argv) {
    if (argc < 2) {
        vga_print("Usage: cat <filename>\n");
        return 1;
    }

    char buffer[FS_MAX_FILE_SIZE];
    int bytes = fs_read(argv[1], buffer, sizeof(buffer) - 1);

    if (bytes < 0) {
        vga_print("cat: ");
        vga_print(argv[1]);
        vga_print(": No such file\n");
        return 1;
    }

    buffer[bytes] = '\0';
    vga_print(buffer);

    /* 如果文件不以换行结尾，添加一个 */
    if (bytes > 0 && buffer[bytes - 1] != '\n') {
        vga_print("\n");
    }

    return 0;
}

/**
 * echo 命令 - 输出文本
 */
static int cmd_echo(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            vga_print(" ");
        }
        vga_print(argv[i]);
    }
    vga_print("\n");
    return 0;
}

/**
 * touch 命令 - 创建空文件
 */
static int cmd_touch(int argc, char** argv) {
    if (argc < 2) {
        vga_print("Usage: touch <filename>\n");
        return 1;
    }

    if (fs_create(argv[1]) < 0) {
        vga_print("touch: cannot create file '");
        vga_print(argv[1]);
        vga_print("'\n");
        return 1;
    }

    return 0;
}

/**
 * rm 命令 - 删除文件
 */
static int cmd_rm(int argc, char** argv) {
    if (argc < 2) {
        vga_print("Usage: rm <filename>\n");
        return 1;
    }

    if (fs_remove(argv[1]) != 0) {
        vga_print("rm: cannot remove '");
        vga_print(argv[1]);
        vga_print("': No such file\n");
        return 1;
    }

    return 0;
}

/**
 * whoami 命令 - 显示当前用户
 */
static int cmd_whoami(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_print("root\n");
    return 0;
}

/**
 * date 命令 - 显示日期
 */
static int cmd_date(int argc, char** argv) {
    (void)argc;
    (void)argv;

    /* 简化版本：显示固定日期 */
    vga_print("Fri Feb 28 2026\n");
    return 0;
}

/**
 * uname 命令 - 显示系统信息
 */
static int cmd_uname(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_print("TinyOS 1.0 x86 TinyShell\n");
    return 0;
}

/**
 * exit 命令 - 退出 shell
 */
static int cmd_exit(int argc, char** argv) {
    (void)argc;
    (void)argv;

    vga_print("\nSystem halted. Goodbye!\n");
    return -1;  /* 特殊返回码表示退出 */
}

/*===========================================
 * Shell 核心实现
 *===========================================*/

/**
 * 初始化 Shell
 */
void shell_init(void) {
    cmd_pos = 0;
    cmd_buffer[0] = '\0';

    /* 初始化参数数组 */
    for (int i = 0; i < SHELL_MAX_ARGS; i++) {
        argv[i] = argv_strings[i];
        argv_strings[i][0] = '\0';
    }
}

/**
 * 显示命令提示符
 */
void shell_show_prompt(void) {
    /* 显示当前目录 - 简化版本，不使用颜色避免闪烁 */
    const char* cwd = fs_getcwd();

    vga_print("[root@tinyos ");
    vga_print(cwd);
    vga_print("]# ");
    vga_update_cursor(vga_get_cursor_x(), vga_get_cursor_y());
}

/**
 * 读取一行输入
 */
int shell_read_line(char* buffer, int size) {
    int pos = 0;

    while (1) {
        /* 等待键盘输入 */
        if (keyboard_has_data()) {
            char c = keyboard_getchar();

            /* 处理回车 */
            if (c == '\n') {
                vga_put_char('\n');
                vga_update_cursor(vga_get_cursor_x(), vga_get_cursor_y());
                buffer[pos] = '\0';
                return pos;
            }

            /* 处理退格 */
            if (c == '\b') {
                if (pos > 0) {
                    pos--;
                    vga_put_char('\b');
                    vga_update_cursor(vga_get_cursor_x(), vga_get_cursor_y());
                }
                continue;
            }

            /* 处理普通字符 */
            if (pos < size - 1 && c >= ' ' && c <= '~') {
                buffer[pos++] = c;
                vga_put_char(c);
                vga_update_cursor(vga_get_cursor_x(), vga_get_cursor_y());
            }
        }

        /* 等待中断 */
        __asm__ volatile("hlt");
    }
}

/**
 * 解析命令行
 */
void shell_parse_line(const char* line, int* argc, char** argv) {
    *argc = 0;
    int arg_pos = 0;
    int in_arg = 0;
    int current_arg = 0;

    for (int i = 0; line[i] != '\0' && current_arg < SHELL_MAX_ARGS; i++) {
        char c = line[i];

        if (c == ' ' || c == '\t') {
            if (in_arg) {
                /* 结束当前参数 */
                argv_strings[current_arg][arg_pos] = '\0';
                current_arg++;
                arg_pos = 0;
                in_arg = 0;
            }
        } else {
            /* 添加字符到当前参数 */
            if (arg_pos < SHELL_MAX_ARG_LEN - 1) {
                argv_strings[current_arg][arg_pos++] = c;
                in_arg = 1;
            }
        }
    }

    /* 处理最后一个参数 */
    if (in_arg && current_arg < SHELL_MAX_ARGS) {
        argv_strings[current_arg][arg_pos] = '\0';
        current_arg++;
    }

    *argc = current_arg;

    /* 设置 argv 指针 */
    for (int i = 0; i < *argc; i++) {
        argv[i] = argv_strings[i];
    }
}

/**
 * 执行命令
 */
int shell_execute(const char* cmd, int argc, char** argv) {
    /* 命令表 */
    struct {
        const char* name;
        int (*func)(int, char**);
    } commands[] = {
        {"help",   cmd_help},
        {"clear",  cmd_clear},
        {"ls",     cmd_ls},
        {"pwd",    cmd_pwd},
        {"cd",     cmd_cd},
        {"mkdir",  cmd_mkdir},
        {"cat",    cmd_cat},
        {"echo",   cmd_echo},
        {"touch",  cmd_touch},
        {"rm",     cmd_rm},
        {"whoami", cmd_whoami},
        {"date",   cmd_date},
        {"uname",  cmd_uname},
        {"exit",   cmd_exit},
        {NULL, NULL}
    };

    /* 查找并执行命令 */
    for (int i = 0; commands[i].name != NULL; i++) {
        if (strcmp(cmd, commands[i].name) == 0) {
            return commands[i].func(argc, argv);
        }
    }

    /* 命令未找到 */
    vga_print("tinysh: ");
    vga_print(cmd);
    vga_print(": command not found\n");
    vga_print("Type 'help' for available commands.\n");

    return 1;
}

/**
 * 处理一行输入
 */
void shell_process_line(const char* line) {
    int argc;
    shell_parse_line(line, &argc, argv);

    if (argc == 0) {
        return;  /* 空行 */
    }

    shell_execute(argv[0], argc, argv);
}

/**
 * 运行 Shell 主循环
 */
void shell_run(void) {
    /* 显示欢迎信息 */
    vga_print("\n");
    vga_print("========================================\n");
    vga_print("     Welcome to TinyOS Shell v1.0      \n");
    vga_print("========================================\n");
    vga_print("\n");
    vga_print("Type 'help' for a list of commands.\n");
    vga_print("\n");

    /* 主循环 */
    while (1) {
        /* 显示提示符 */
        shell_show_prompt();

        /* 读取命令 */
        shell_read_line(cmd_buffer, SHELL_BUFFER_SIZE);

        /* 处理命令 */
        shell_process_line(cmd_buffer);
    }
}
