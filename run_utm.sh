#!/bin/bash
#
# TinyOS UTM 运行脚本
#
# 使用 UTM 运行 TinyOS 内核
#
# 用法:
#   ./run_utm.sh    # 创建 UTM 虚拟机并运行

set -e

KERNEL="kernel.elf"
VM_NAME="TinyOS"
UTM_APP="/Applications/UTM.app"

# 颜色定义
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m'

print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[OK]${NC} $1"
}

print_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

# 检查内核文件
check_kernel() {
    if [ ! -f "$KERNEL" ]; then
        print_info "内核文件不存在，正在编译..."
        ./run.sh build
    fi
    print_success "内核文件就绪: $KERNEL ($(stat -f%z $KERNEL 2>/dev/null || stat -c%s $KERNEL) bytes)"
}

# 检查 UTM
check_utm() {
    if [ ! -d "$UTM_APP" ]; then
        print_warn "UTM 未安装"
        print_info "正在下载 UTM..."
        cd ~/tinyos-tools
        curl -L -o UTM.dmg "https://github.com/utmapp/UTM/releases/download/v4.5.4/UTM.dmg"
        hdiutil attach UTM.dmg -nobrowse -mountpoint /tmp/utm-dmg
        cp -R /tmp/utm-dmg/UTM.app /Applications/
        hdiutil detach /tmp/utm-dmg
        print_success "UTM 安装完成"
    fi
    print_success "UTM 已安装"
}

# 创建 UTM 配置文件
create_utm_config() {
    local config_dir="$HOME/Desktop/TinyOS-VM.utm"

    print_info "创建 UTM 虚拟机配置..."

    # 创建虚拟机目录
    mkdir -p "$config_dir/Images"

    # 复制内核文件
    cp "$KERNEL" "$config_dir/Images/kernel.elf"

    # 创建配置文件
    cat > "$config_dir/config.plist" << 'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>Backend</key>
    <string>QEMU</string>
    <key>Architecture</key>
    <string>x86_64</string>
    <key>Configuration</key>
    <dict>
        <key>boot</key>
        <dict>
            <key>kernel</key>
            <string>kernel.elf</string>
        </dict>
        <key>drives</key>
        <array/>
        <key>display</key>
        <string>vga</string>
        <key>memory</key>
        <string>128</string>
        <key>cpuCount</key>
        <string>1</string>
        <key>name</key>
        <string>TinyOS</string>
    </dict>
</dict>
</plist>
EOF

    print_success "配置文件创建完成: $config_dir"
    echo "$config_dir"
}

# 使用 UTM 运行
run_utm() {
    local config_path="$1"

    print_info "正在启动 UTM..."

    # 打开 UTM
    open -a UTM "$config_path"
}

# 主函数
main() {
    echo ""
    echo "============================================"
    echo "  TinyOS UTM 运行脚本"
    echo "============================================"
    echo ""

    check_kernel
    check_utm

    config_path=$(create_utm_config)

    echo ""
    print_info "虚拟机配置已创建: $config_path"
    echo ""
    echo "============================================"
    echo "  手动运行步骤"
    echo "============================================"
    echo ""
    echo "1. 打开 UTM 应用"
    echo "2. 点击 'Create a New Virtual Machine'"
    echo "3. 选择 'Emulate'"
    echo "4. 选择 'Other'"
    echo "5. 设置:"
    echo "   - 内存: 128 MB"
    echo "   - CPU: 1 核"
    echo "6. 在 'Drives' 中添加 'Removable' 驱动器"
    echo "7. 选择内核文件: $(pwd)/kernel.elf"
    echo "8. 启动虚拟机"
    echo ""
    echo "或者，你可以直接打开 UTM 并导入配置:"
    echo "  open -a UTM \"$config_path\""
    echo ""

    # 询问是否自动启动
    read -p "是否现在打开 UTM? (y/n) " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        open -a UTM
    fi
}

main "$@"
