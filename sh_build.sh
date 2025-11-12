#!/usr/bin/env bash

ROOT="$(pwd)"
BUILD_DIR="$ROOT/build"
INSTALL_PREFIX="$ROOT/install"

echo "[INFO] Project root: $ROOT"

# 1) 清理并创建 build 目录
if [ -d "$BUILD_DIR" ]; then
  echo "[INFO] Removing existing build directory: $BUILD_DIR"
  rm -rf "$BUILD_DIR"
fi
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# 2) 检查 cmake
if ! command -v cmake >/dev/null 2>&1; then
  echo "[ERROR] cmake not found. Install it via: sudo apt update && sudo apt install -y cmake"
  exit 1
fi

# 3) 配置（Release），并将安装前缀指向当前目录的 install
cmake -DCMAKE_BUILD_TYPE=Release ..

# 4) 构建与安装
make install

# 5) 返回项目根目录
cd "$ROOT"

# 6) 导出环境变量
export OPTIMIZATION_HOME="$INSTALL_PREFIX/lib"
echo "[INFO] OPTIMIZATION_HOME set to: $OPTIMIZATION_HOME"

galaxsim case4.v -dump_design  -dump_json -check_design 
# galaxsim case1.v -dump_design  -dump_json -check_design 


./xsim

cp install/lib/liboptimizations.so /root/edacomp_contestant/optLibs/team_chl/

python3 /root/edacomp_contestant/main.py -run -team team_chl
# python3 /root/edacomp_contestant/main.py -run -team team_chl -case openc910_xuantie

# case1 case2 case3 case4 Cores_VeeR_EL2 openc910_xuantie

#
# 如果是 source 执行，变量会保留在当前 shell；否则提醒用户 -dump_design
# if [[ "${BASH_SOURCE[0]-$0}" != "$0" ]]; then
#   echo "[INFO] Script sourced; OPTIMIZATION_HOME is available in this shell."
# else
#   echo "[WARN] To keep OPTIMIZATION_HOME in your current shell, run this script via:"
#   echo "       source ./build_install.sh"
#   echo "Or add this line to your shell profile (e.g., ~/.bashrc):"
#   echo "       export OPTIMIZATION_HOME=\"$INSTALL_PREFIX/lib\""
# fi