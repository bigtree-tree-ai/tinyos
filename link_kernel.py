#!/usr/bin/env python3
"""
简单的 ELF 链接器
将 ELF 目标文件链接成可启动的内核

这个脚本用于在没有 GNU ld 的情况下生成 ELF 格式的内核
"""

import struct
import sys
import os

# ELF 常量
ELF_MAGIC = b'\x7fELF'
ELFCLASS32 = 1
ELFDATA2LSB = 1  # 小端
EV_CURRENT = 1
ET_EXEC = 2
EM_386 = 3

# 段类型
PT_NULL = 0
PT_LOAD = 1

# 段标志
PF_X = 1  # 可执行
PF_W = 2  # 可写
PF_R = 4  # 可读

def read_elf32_file(filepath):
    """读取 32 位 ELF 目标文件"""
    with open(filepath, 'rb') as f:
        data = f.read()

    # 检查 ELF 魔数
    if data[:4] != ELF_MAGIC:
        raise ValueError(f"Not an ELF file: {filepath}")

    # 检查是否是 32 位
    if data[4] != ELFCLASS32:
        raise ValueError(f"Not a 32-bit ELF file: {filepath}")

    # 检查是否是小端
    if data[5] != ELFDATA2LSB:
        raise ValueError(f"Not a little-endian ELF file: {filepath}")

    # 解析 ELF 头
    e_type, e_machine = struct.unpack_from('<HH', data, 16)
    e_entry, e_phoff, e_shoff = struct.unpack_from('<III', data, 24)
    e_flags, e_ehsize, e_phentsize, e_phnum = struct.unpack_from('<HHHH', data, 36)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', data, 42)

    return {
        'data': data,
        'type': e_type,
        'machine': e_machine,
        'entry': e_entry,
        'phoff': e_phoff,
        'shoff': e_shoff,
        'phentsize': e_phentsize,
        'phnum': e_phnum,
        'shentsize': e_shentsize,
        'shnum': e_shnum,
    }

def create_simple_kernel(obj_files, output_file, load_address=0x100000):
    """
    创建一个简单的内核二进制文件

    由于我们没有完整的链接器，这里使用简化的方法：
    1. 找到 multiboot 头
    2. 合并所有段
    3. 生成原始二进制文件
    """

    all_data = bytearray()
    multiboot_found = False
    entry_point = load_address

    # 简单的内存布局
    current_addr = load_address

    # 首先处理 boot.o（包含 multiboot 头）
    for obj_file in obj_files:
        if 'boot.o' in obj_file:
            try:
                obj = read_elf32_file(obj_file)
                data = obj['data']

                # 查找 multiboot 魔数
                mb_magic = struct.pack('<I', 0x1BADB002)
                mb_offset = data.find(mb_magic)
                if mb_offset >= 0:
                    multiboot_found = True
                    print(f"Found multiboot header at offset {mb_offset} in {obj_file}")

                # 提取代码段（简化：使用整个文件内容）
                # 在真实情况下需要解析段表
                all_data.extend(data)
                current_addr += len(data)
            except Exception as e:
                print(f"Warning: Could not process {obj_file}: {e}")
            break

    # 处理其他目标文件
    for obj_file in obj_files:
        if 'boot.o' in obj_file:
            continue
        try:
            obj = read_elf32_file(obj_file)
            data = obj['data']
            all_data.extend(data)
            current_addr += len(data)
        except Exception as e:
            print(f"Warning: Could not process {obj_file}: {e}")

    if not multiboot_found:
        print("Warning: Multiboot header not found!")

    # 写入输出文件
    with open(output_file, 'wb') as f:
        f.write(all_data)

    print(f"Created kernel binary: {output_file}")
    print(f"Size: {len(all_data)} bytes")
    print(f"Load address: 0x{load_address:08X}")

    return True

def create_elf_kernel(obj_files, output_file, load_address=0x100000):
    """创建 ELF 格式的内核"""

    all_data = bytearray()
    multiboot_offset = 0
    multiboot_found = False

    # 收集所有目标文件的数据
    for obj_file in obj_files:
        try:
            with open(obj_file, 'rb') as f:
                data = f.read()

            # 检查 multiboot 头
            mb_magic = struct.pack('<I', 0x1BADB002)
            mb_offset = data.find(mb_magic)
            if mb_offset >= 0:
                multiboot_found = True
                multiboot_offset = len(all_data) + mb_offset
                print(f"Found multiboot header in {obj_file}")

            all_data.extend(data)
        except Exception as e:
            print(f"Warning: Could not read {obj_file}: {e}")

    # 创建 ELF 头
    elf_header = bytearray(52)

    # ELF 魔数
    elf_header[0:4] = ELF_MAGIC
    elf_header[4] = ELFCLASS32
    elf_header[5] = ELFDATA2LSB
    elf_header[6] = EV_CURRENT
    elf_header[7] = 0  # ELFOSABI_NONE

    # e_type = ET_EXEC
    struct.pack_into('<H', elf_header, 16, ET_EXEC)
    # e_machine = EM_386
    struct.pack_into('<H', elf_header, 18, EM_386)
    # e_version
    struct.pack_into('<I', elf_header, 20, EV_CURRENT)
    # e_entry
    struct.pack_into('<I', elf_header, 24, load_address)
    # e_phoff (程序头表偏移 = 52)
    struct.pack_into('<I', elf_header, 28, 52)
    # e_shoff (段头表偏移 = 0，不需要)
    struct.pack_into('<I', elf_header, 32, 0)
    # e_flags
    struct.pack_into('<I', elf_header, 36, 0)
    # e_ehsize
    struct.pack_into('<H', elf_header, 40, 52)
    # e_phentsize
    struct.pack_into('<H', elf_header, 42, 32)
    # e_phnum
    struct.pack_into('<H', elf_header, 44, 1)
    # e_shentsize
    struct.pack_into('<H', elf_header, 46, 40)
    # e_shnum
    struct.pack_into('<H', elf_header, 48, 0)
    # e_shstrndx
    struct.pack_into('<H', elf_header, 50, 0)

    # 创建程序头
    phdr = bytearray(32)
    # p_type = PT_LOAD
    struct.pack_into('<I', phdr, 0, PT_LOAD)
    # p_offset
    struct.pack_into('<I', phdr, 4, 0)
    # p_vaddr
    struct.pack_into('<I', phdr, 8, load_address)
    # p_paddr
    struct.pack_into('<I', phdr, 12, load_address)
    # p_filesz
    file_size = 52 + 32 + len(all_data)
    struct.pack_into('<I', phdr, 16, file_size)
    # p_memsz
    struct.pack_into('<I', phdr, 20, file_size + 0x10000)  # 额外空间给 BSS
    # p_flags
    struct.pack_into('<I', phdr, 24, PF_R | PF_W | PF_X)
    # p_align
    struct.pack_into('<I', phdr, 28, 0x1000)

    # 写入输出文件
    with open(output_file, 'wb') as f:
        f.write(elf_header)
        f.write(phdr)
        f.write(all_data)

    print(f"Created ELF kernel: {output_file}")
    print(f"Size: {file_size} bytes")
    print(f"Entry point: 0x{load_address:08X}")

    return True

def main():
    if len(sys.argv) < 3:
        print("Usage: python3 link_kernel.py output.elf input1.o input2.o ...")
        sys.exit(1)

    output_file = sys.argv[1]
    obj_files = sys.argv[2:]

    print(f"Linking {len(obj_files)} object files...")

    # 创建 ELF 内核
    create_elf_kernel(obj_files, output_file)

if __name__ == '__main__':
    main()
