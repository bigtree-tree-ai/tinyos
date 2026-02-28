#!/bin/bash
#
# TinyOS 一键安装脚本
#
# 这个脚本会安装编译和运行 TinyOS 所需的所有工具
#
# 用法:
#   chmod +x install_deps.sh
#   ./install_deps.sh

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

print_header() {
    echo -e "${BLUE}============================================${NC}"
    echo -e "${BLUE}  TinyOS 环境安装脚本${NC}"
    echo -e "${BLUE}============================================${NC}"
    echo ""
}

print_step() {
    echo -e "${GREEN}[STEP]${NC} $1"
}

print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 检查命令是否存在
command_exists() {
    command -v "$1" &> /dev/null
}

# 检查 Xcode Command Line Tools
check_xcode() {
    print_step "检查 Xcode Command Line Tools..."

    if [ -d "/Library/Developer/CommandLineTools" ]; then
        print_info "Xcode Command Line Tools 已安装"
    else
        print_info "正在安装 Xcode Command Line Tools..."
        xcode-select --install
        print_warn "请在安装完成后重新运行此脚本"
        exit 0
    fi

    # 检查是否已接受许可
    if ! /Library/Developer/CommandLineTools/usr/bin/clang --version &> /dev/null; then
        print_error "Xcode 许可尚未接受"
        print_info "请运行以下命令并按照提示操作:"
        echo ""
        echo "    sudo xcodebuild -license accept"
        echo ""
        print_warn "接受许可后请重新运行此脚本"
        exit 1
    fi

    print_info "Xcode 环境已就绪"
}

# 安装 Homebrew（如果未安装）
install_homebrew() {
    print_step "检查 Homebrew..."

    if command_exists brew; then
        print_info "Homebrew 已安装: $(brew --version | head -1)"
    else
        print_info "正在安装 Homebrew..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

        # 添加到 PATH（Apple Silicon Mac）
        if [ -d "/opt/homebrew" ]; then
            eval "$(/opt/homebrew/bin/brew shellenv)"
        fi
    fi
}

# 安装 QEMU
install_qemu() {
    print_step "检查 QEMU..."

    if command_exists qemu-system-i386; then
        print_info "QEMU 已安装: $(qemu-system-i386 --version | head -1)"
    else
        print_info "正在安装 QEMU..."
        brew install qemu
        print_info "QEMU 安装完成"
    fi
}

# 验证安装
verify_installation() {
    print_step "验证安装..."

    local errors=0

    # 检查 Clang
    if /Library/Developer/CommandLineTools/usr/bin/clang --version &> /dev/null; then
        print_info "✓ Clang 已就绪"
    else
        print_error "✗ Clang 不可用"
        errors=$((errors + 1))
    fi

    # 检查 QEMU
    if command_exists qemu-system-i386; then
        print_info "✓ QEMU 已就绪"
    else
        print_error "✗ QEMU 不可用"
        errors=$((errors + 1))
    fi

    if [ $errors -eq 0 ]; then
        echo ""
        print_info "${GREEN}所有工具已安装成功！${NC}"
        echo ""
        print_info "现在你可以编译和运行 TinyOS:"
        echo ""
        echo "    cd tinyos"
        echo "    ./run.sh build    # 编译内核"
        echo "    ./run.sh run      # 编译并运行"
        echo ""
    else
        echo ""
        print_error "有 $errors 个错误，请检查上述信息"
        exit 1
    fi
}

# 主函数
main() {
    print_header

    check_xcode
    install_homebrew
    install_qemu
    verify_installation
}

main "$@"
