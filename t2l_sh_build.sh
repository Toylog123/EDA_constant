#!/usr/bin/env bash
#
# 本地构建脚本 - Verilog优化器库构建和测试
# 适用于本地开发环境测试

# 项目根目录和构建配置
ROOT="$(pwd)"
BUILD_DIR="$ROOT/build"
INSTALL_PREFIX="$ROOT/install"

echo "[INFO] 项目根目录: $ROOT"

# 1) 清理并创建构建目录
if [ -d "$BUILD_DIR" ]; then
  echo "[INFO] 删除现有构建目录: $BUILD_DIR"
  rm -rf "$BUILD_DIR"
fi
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# 2) 检查构建工具
if ! command -v cmake >/dev/null 2>&1; then
  echo "[ERROR] cmake未找到。请安装: sudo apt update && sudo apt install -y cmake"
  exit 1
fi

# 3) CMake配置（Debug模式，不启用调试输出）
echo "[INFO] 配置CMake项目..."
cmake -DCMAKE_BUILD_TYPE=Debug -DDF_VERBOSE=1 ..

# 4) 构建和安装
echo "[INFO] 构建项目..."
make -j$(nproc)

# 5) 安装到本地目录
echo "[INFO] 安装到本地目录..."
make install

# 6) 返回项目根目录
cd "$ROOT"

# 7) 设置环境变量（仅用于当前会话）
export OPTIMIZATION_HOME="$INSTALL_PREFIX/lib"
echo "[INFO] OPTIMIZATION_HOME 设置为: $OPTIMIZATION_HOME"

# 8) 显示构建结果
echo "========================================"
echo "[SUCCESS] 构建完成！"
echo "- 构建目录: $BUILD_DIR"
echo "- 安装目录: $INSTALL_PREFIX"
echo "- 库文件位置: $INSTALL_PREFIX/lib"
echo "========================================"

# 9) 可选：复制到竞赛目录（如果存在）
if [ -d "/root/edacomp_contestant/optLibs" ]; then
    echo ""
    echo "🏆 检测到竞赛目录: /root/edacomp_contestant/optLibs"
    
    # 生成带时间戳的竞赛目录名
    TIMESTAMP=$(date +"%Y%m%d_%H%M%S")
    TEAM_DIR="team_t2l_${TIMESTAMP}"
    COMPETITION_DIR="/root/edacomp_contestant/optLibs/${TEAM_DIR}"
    
    echo "📁 将创建目录: $COMPETITION_DIR"
    
    read -p "🔍 是否复制到竞赛目录? (y/n): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        # 创建竞赛目录
        if [ ! -d "$COMPETITION_DIR" ]; then
            mkdir -p "$COMPETITION_DIR"
            echo "[INFO] 创建竞赛目录: $COMPETITION_DIR"
        fi
        
        echo "[INFO] 复制库文件到: $COMPETITION_DIR"
        cp "$INSTALL_PREFIX/lib/liboptimizations.so" "$COMPETITION_DIR/"
        echo "[INFO] 库文件已复制到竞赛目录 (${TEAM_DIR})"
        
        # 可选：运行竞赛测试并保存结果
        if [ -f "/root/edacomp_contestant/main.py" ]; then
            read -p "🔍 是否运行竞赛测试? (y/n): " -n 1 -r
            echo
            if [[ $REPLY =~ ^[Yy]$ ]]; then
                echo "[INFO] 运行竞赛测试..."
                # 保存竞赛测试结果到竞赛目录
                python3 /root/edacomp_contestant/main.py -run -team "$TEAM_DIR" > "$COMPETITION_DIR/competition_test_output.log" 2>&1
                echo "[INFO] 竞赛测试结果已保存到: $COMPETITION_DIR/competition_test_output.log"
                
                # 复制竞赛的output.log到竞赛目录
                if [ -f "/root/edacomp_contestant/output.log" ]; then
                    cp "/root/edacomp_contestant/output.log" "$COMPETITION_DIR/"
                    echo "[INFO] 竞赛output.log已复制到: $COMPETITION_DIR/output.log"
                fi
            else
                echo "[INFO] 跳过竞赛测试"
            fi
        fi
    else
        echo "[INFO] 跳过复制到竞赛目录"
    fi
else
    echo "[INFO] 竞赛目录未找到，仅进行本地构建"
fi

# 使用说明
echo ""
echo "使用说明："
echo "- 构建完成后，使用 ./test_case.sh 进行详细测试"
echo "- 如需保存环境变量，请使用: source $0"
echo "- 构建的库文件位置: $INSTALL_PREFIX/lib/liboptimizations.so"