# 🖥️ TinyOS - 一个简单的 x86 操作系统

[![OS](https://img.shields.io/badge/OS-x86_32bit-blue)](https://github.com)
[![Language](https://img.shields.io/badge/Language-C%20%7C%20Assembly-orange)](https://github.com)
[![License](https://img.shields.io/badge/License-MIT-green)](LICENSE)

> 一个从零开始编写的简单 x86 操作系统，包含完整的 Shell 命令行界面。

## 🎯 项目简介

TinyOS 是一个用于学习操作系统原理的教育性项目。它实现了操作系统的核心功能，包括：

- **引导加载** - GRUB Multiboot 兼容
- **内存管理** - GDT、分页
- **中断处理** - IDT、ISR
- **设备驱动** - VGA 显示、PS/2 键盘
- **文件系统** - 内存文件系统 (RAMFS)
- **Shell** - 命令行界面

## ✨ 功能特性

### 核心功能

| 模块 | 状态 | 描述 |
|------|:----:|------|
| Multiboot 引导 | ✅ | GRUB 兼容的 Multiboot 标准 |
| VGA 文本模式 | ✅ | 80×25 字符显示 |
| GDT | ✅ | 全局描述符表 |
| IDT | ✅ | 中断描述符表 |
| 中断处理 | ✅ | CPU 异常和硬件中断 |
| 键盘驱动 | ✅ | PS/2 键盘输入 |
| 内存分页 | ✅ | 4KB 页面 |
| 文件系统 | ✅ | RAMFS 内存文件系统 |
| Shell | ✅ | 命令行界面 |

### Shell 命令

```
help     - 显示帮助信息
clear    - 清屏
ls       - 列出目录内容
pwd      - 显示当前目录
cd       - 切换目录
mkdir    - 创建目录
cat      - 显示文件内容
echo     - 输出文本
touch    - 创建空文件
rm       - 删除文件
whoami   - 显示当前用户
date     - 显示日期
uname    - 显示系统信息
exit     - 退出 Shell
```

## 📁 项目结构

```
tinyos/
├── boot/
│   └── boot.S            # Multiboot 引导程序
│
├── kernel/
│   ├── main.c            # 内核入口
│   ├── vga.c             # VGA 显示驱动
│   ├── gdt.c             # 全局描述符表
│   ├── idt.c             # 中断描述符表
│   ├── isr.c             # 中断服务程序
│   ├── keyboard.c        # 键盘驱动
│   ├── paging.c          # 内存分页
│   ├── string.c          # 字符串函数
│   ├── fs.c              # 虚拟文件系统
│   └── shell.c           # Shell 命令行
│
├── include/              # 头文件
│   ├── types.h           # 基本类型定义
│   ├── io.h              # I/O 声明
│   ├── string.h          # 字符串函数
│   ├── vga.h             # VGA 驱动
│   ├── gdt.h             # GDT 声明
│   ├── idt.h             # IDT 声明
│   ├── isr.h             # ISR 声明
│   ├── keyboard.h        # 键盘驱动
│   ├── paging.h          # 分页声明
│   ├── fs.h              # 文件系统声明
│   └── shell.h           # Shell 声明
│
├── Makefile              # 编译脚本
├── linker.ld             # 链接脚本
├── link_kernel.py        # Python ELF 链接器
├── run.sh                # 编译运行脚本
└── README.md             # 说明文档
```

## 🚀 快速开始

### 环境要求

- **macOS**: Xcode Command Line Tools
- **QEMU**: 用于运行和测试

### 安装依赖

```bash
# 安装 Xcode Command Line Tools
xcode-select --install
sudo xcodebuild -license accept

# 安装 QEMU (macOS)
brew install qemu
```

### 编译和运行

```bash
# 克隆仓库
git clone https://github.com/你的用户名/tinyos.git
cd tinyos

# 编译
./run.sh build

# 运行
./run.sh run
```

### 手动编译

```bash
# 创建输出目录
mkdir -p obj

# 编译汇编文件
clang -target i386-unknown-none -m32 -c boot/boot.S -o obj/boot.o
clang -target i386-unknown-none -m32 -c kernel/io.S -o obj/io.o
# ... 其他汇编文件

# 编译 C 文件
clang -target i386-unknown-none -ffreestanding -fno-stack-protector \
      -fno-pic -fno-builtin -m32 -Wall -Wextra -std=c99 -O2 \
      -I./include -march=i386 -fno-asynchronous-unwind-tables \
      -c kernel/main.c -o obj/main.o
# ... 其他 C 文件

# 链接
python3 link_kernel.py kernel.elf obj/*.o

# 运行
qemu-system-i386 -kernel kernel.elf -m 128M
```

## 📸 运行截图

启动界面：

```
========================================
          TinyOS v1.0
      A Simple x86 Operating System
========================================

Initializing system...

[1/6] Setting up GDT... Done!
[2/6] Setting up IDT... Done!
[3/6] Setting up interrupt handlers... Done!
[4/6] Setting up paging...
Initializing paging...
Paging enabled successfully!
[4/6] Paging initialized!
[5/6] Initializing keyboard... Done!
[6/6] Initializing file system... Done!

========================================
     Welcome to TinyOS Shell v1.0
========================================

Type 'help' for a list of commands.

[root@tinyos /]# _
```

Shell 使用示例：

```
[root@tinyos /]# ls
d bin/
d home/
d etc/
d tmp/
- readme.txt (142 bytes)

[root@tinyos /]# cat readme.txt
TinyOS - A Simple x86 Operating System

Features:
- VGA text mode display
- Keyboard input
- Virtual file system
- Basic shell commands

Enjoy!

[root@tinyos /]# cd home
[root@tinyos /home]# mkdir mydir
[root@tinyos /home]# ls
d mydir/

[root@tinyos /home]# echo "Hello TinyOS!"
Hello TinyOS!

[root@tinyos /home]# pwd
/home

[root@tinyos /home]# help
TinyOS Shell - Available commands:
==================================
  help          - Show this help message
  clear         - Clear the screen
  ls [path]     - List directory contents
  pwd           - Print working directory
  cd <dir>      - Change directory
  ...
```

## 🏗️ 技术架构

### 启动流程

```
BIOS → GRUB → boot.S → kernel_main → 初始化各子系统 → shell_run
```

### 内存布局

```
0x00000000 - 0x000FFFFF  低内存 (1MB)
0x00100000 - 0x003FFFFF  内核代码和数据
0x00400000+              可用内存
```

### 中断向量

| 向量范围 | 类型 | 描述 |
|----------|------|------|
| 0-19 | 异常 | CPU 异常 (除零、页错误等) |
| 32-47 | IRQ | 硬件中断 (定时器、键盘等) |

### 文件系统

- **类型**: RAMFS (内存文件系统)
- **最大文件数**: 64
- **最大目录数**: 16
- **最大文件大小**: 4KB

## 🔧 开发计划

- [ ] 定时器中断和时钟
- [ ] 多任务和进程管理
- [ ] 系统调用接口
- [ ] 更多 Shell 命令 (cp, mv, grep)
- [ ] 简单的文本编辑器
- [ ] 磁盘驱动和持久化存储
- [ ] 网络支持

## 📚 参考资料

- [OSDev Wiki](https://wiki.osdev.org/) - 操作系统开发百科
- [Multiboot Specification](https://www.gnu.org/software/grub/manual/multiboot/) - Multiboot 标准
- [Intel 80386 Programmer's Reference Manual](http://www.posix.nl/linuxassembly/nasmdocd/) - Intel 386 手册

## 📄 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件

## 👤 作者

田大树

---

⭐ 如果这个项目对你有帮助，请给一个 Star！
