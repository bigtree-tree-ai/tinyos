# TinyOS Makefile (Clang 版本)
#
# 用于编译内核并生成可启动的 ISO 镜像

# 编译器设置 (使用 Clang)
CC = /Library/Developer/CommandLineTools/usr/bin/clang
PYTHON = python3

# 32位 x86 交叉编译标志
CFLAGS = -target i386-unknown-none -ffreestanding -fno-stack-protector -fno-pic \
         -fno-builtin -m32 -Wall -Wextra -std=c99 -O2 -I./include \
         -march=i386 -fno-asynchronous-unwind-tables

ASFLAGS = -target i386-unknown-none -m32 -c

# 目录
SRCDIR = kernel
BOOTDIR = boot
OBJDIR = obj
ISODIR = iso

# 源文件
C_SOURCES = $(wildcard $(SRCDIR)/*.c)
S_SOURCES = $(wildcard $(SRCDIR)/*.S) $(BOOTDIR)/boot.S

# 目标文件
C_OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(C_SOURCES))
S_OBJECTS = $(OBJDIR)/io.o $(OBJDIR)/gdt_asm.o $(OBJDIR)/idt_asm.o $(OBJDIR)/isr_asm.o $(OBJDIR)/boot.o

# 最终目标
KERNEL = kernel.elf
ISO = tinyos.iso

# 默认目标
all: $(KERNEL)

# 创建目标文件目录
$(OBJDIR):
	mkdir -p $(OBJDIR)

# 编译 C 文件
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 汇编 S 文件
$(OBJDIR)/%.o: $(SRCDIR)/%.S | $(OBJDIR)
	$(CC) $(ASFLAGS) $< -o $@

# 汇编引导文件
$(OBJDIR)/boot.o: $(BOOTDIR)/boot.S | $(OBJDIR)
	$(CC) $(ASFLAGS) $< -o $@

# 使用 Python 链接器链接内核
$(KERNEL): $(C_OBJECTS) $(S_OBJECTS)
	$(PYTHON) link_kernel.py $@ $(C_OBJECTS) $(S_OBJECTS)

# 在 QEMU 中运行
run: $(KERNEL)
	@which qemu-system-i386 >/dev/null 2>&1 || \
		(echo "Error: qemu-system-i386 not found"; echo "Please install: brew install qemu"; exit 1)
	qemu-system-i386 -kernel $(KERNEL) -m 128M

# 在 QEMU 中运行（无图形界面）
run-console: $(KERNEL)
	@which qemu-system-i386 >/dev/null 2>&1 || \
		(echo "Error: qemu-system-i386 not found"; echo "Please install: brew install qemu"; exit 1)
	qemu-system-i386 -kernel $(KERNEL) -m 128M -nographic -serial mon:stdio

# 清理
clean:
	rm -rf $(OBJDIR) $(KERNEL) $(ISO)

# 清理所有
distclean: clean
	rm -rf $(OBJDIR)

# 帮助
help:
	@echo "TinyOS Makefile (Clang + Python 链接器版本)"
	@echo ""
	@echo "Targets:"
	@echo "  all        - Build the kernel ELF (default)"
	@echo "  run        - Run the kernel in QEMU with graphics"
	@echo "  run-console- Run in QEMU without graphics"
	@echo "  clean      - Remove build artifacts"
	@echo "  distclean  - Remove all generated files"
	@echo "  help       - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - Xcode Command Line Tools (clang)"
	@echo "  - QEMU (for testing): brew install qemu"

.PHONY: all run run-console clean distclean help
