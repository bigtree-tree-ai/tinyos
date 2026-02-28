#!/bin/bash
#
# TinyOS 编译和运行脚本
#
# 用法:
#   ./run.sh build    # 编译内核
#   ./run.sh run      # 编译并运行
#   ./run.sh clean    # 清理编译文件

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 编译器
CC="/Library/Developer/CommandLineTools/usr/bin/clang"
CFLAGS="-target i386-unknown-none -ffreestanding -fno-stack-protector -fno-pic -fno-builtin -m32 -Wall -Wextra -std=c99 -O2 -I./include -march=i386 -fno-asynchronous-unwind-tables"
ASFLAGS="-target i386-unknown-none -m32 -c"

# 目录
OBJDIR="obj"
KERNEL="kernel.elf"

# 打印带颜色的消息
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[OK]${NC} $1"
}

print_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 检查编译器
check_compiler() {
    if [ ! -f "$CC" ]; then
        print_error "Clang not found at $CC"
        print_info "Please install Xcode Command Line Tools:"
        echo "  xcode-select --install"
        echo "  sudo xcodebuild -license accept"
        exit 1
    fi
}

# 检查 QEMU
check_qemu() {
    if ! command -v qemu-system-i386 &> /dev/null; then
        print_error "QEMU not found"
        print_info "Please install QEMU:"
        echo "  brew install qemu"
        exit 1
    fi
}

# 编译汇编文件
compile_asm() {
    print_info "Compiling assembly files..."

    $CC $ASFLAGS boot/boot.S -o $OBJDIR/boot.o
    $CC $ASFLAGS kernel/io.S -o $OBJDIR/io.o
    $CC $ASFLAGS kernel/gdt.S -o $OBJDIR/gdt_asm.o
    $CC $ASFLAGS kernel/idt.S -o $OBJDIR/idt_asm.o
    $CC $ASFLAGS kernel/isr.S -o $OBJDIR/isr_asm.o

    print_success "Assembly files compiled"
}

# 编译 C 文件
compile_c() {
    print_info "Compiling C files..."

    # 基础模块
    $CC $CFLAGS -c kernel/string.c -o $OBJDIR/string.o
    $CC $CFLAGS -c kernel/vga.c -o $OBJDIR/vga.o
    $CC $CFLAGS -c kernel/gdt.c -o $OBJDIR/gdt.o
    $CC $CFLAGS -c kernel/idt.c -o $OBJDIR/idt.o
    $CC $CFLAGS -c kernel/isr.c -o $OBJDIR/isr.o
    $CC $CFLAGS -c kernel/keyboard.c -o $OBJDIR/keyboard.o
    $CC $CFLAGS -c kernel/paging.c -o $OBJDIR/paging.o

    # 文件系统和 Shell
    $CC $CFLAGS -c kernel/fs.c -o $OBJDIR/fs.o
    $CC $CFLAGS -c kernel/shell.c -o $OBJDIR/shell.o

    # 主程序
    $CC $CFLAGS -c kernel/main.c -o $OBJDIR/main.o

    print_success "C files compiled"
}

# 链接内核
link_kernel() {
    print_info "Linking kernel..."

    python3 link_kernel.py $KERNEL \
        $OBJDIR/boot.o \
        $OBJDIR/io.o \
        $OBJDIR/gdt_asm.o \
        $OBJDIR/gdt.o \
        $OBJDIR/idt_asm.o \
        $OBJDIR/idt.o \
        $OBJDIR/isr_asm.o \
        $OBJDIR/isr.o \
        $OBJDIR/keyboard.o \
        $OBJDIR/main.o \
        $OBJDIR/paging.o \
        $OBJDIR/string.o \
        $OBJDIR/vga.o \
        $OBJDIR/fs.o \
        $OBJDIR/shell.o

    print_success "Kernel created: $KERNEL ($(stat -f%z $KERNEL 2>/dev/null || stat -c%s $KERNEL) bytes)"
}

# 构建内核
build() {
    print_info "Building TinyOS..."

    check_compiler

    # 创建输出目录
    mkdir -p $OBJDIR

    # 编译
    compile_asm
    compile_c
    link_kernel

    echo ""
    print_success "Build completed successfully!"
    echo ""
    echo "============================================"
    echo "  TinyOS v1.0 with Shell"
    echo "============================================"
    echo ""
    echo "Kernel: $KERNEL"
    echo "Size:   $(stat -f%z $KERNEL 2>/dev/null || stat -c%s $KERNEL) bytes"
    echo ""
    echo "To run: ./run.sh run"
    echo ""
}

# 运行内核
run() {
    build
    check_qemu

    print_info "Starting QEMU..."
    echo ""
    echo "============================================"
    echo "  Starting TinyOS in QEMU"
    echo "============================================"
    echo ""
    echo "Shell commands: help, ls, cd, pwd, cat, echo, mkdir, touch, rm"
    echo ""
    echo "Press Ctrl+A then X to exit QEMU"
    echo ""

    qemu-system-i386 -kernel $KERNEL -m 128M
}

# 清理
clean() {
    print_info "Cleaning build artifacts..."
    rm -rf $OBJDIR $KERNEL
    print_success "Clean completed"
}

# 主入口
case "${1:-build}" in
    build)
        build
        ;;
    run)
        run
        ;;
    clean)
        clean
        ;;
    *)
        echo "Usage: $0 {build|run|clean}"
        exit 1
        ;;
esac
