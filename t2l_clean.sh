#!/usr/bin/env bash

# 清理脚本 - 支持选择性清理

echo "=== 项目清理工具 ==="
echo "请选择要清理的内容："
echo "1) 编译过程产生的文件 (build*, install*, xsim*)"
echo "2) 测试过程产生的文件 (diags*, test_output*, cfg*)"
echo "3) 清理所有生成的文件"
echo "4) 退出"

read -p "请输入选择 [1-4]: " choice

case $choice in
    1)
        echo "正在清理编译过程文件..."
        rm -rf build* install* xsim*
        echo "编译文件清理完成"
        ;;
    2)
        echo "正在清理测试过程文件..."
        rm -rf diags* test_output* cfg*
        rm -f xsim
        echo "测试文件清理完成"
        ;;
    3)
        echo "正在清理所有生成的文件..."
        rm -rf build* install* xsim* diags* test_output* cfg*
        rm -f xsim
        echo "所有文件清理完成"
        ;;
    4)
        echo "退出清理工具"
        ;;
    *)
        echo "无效选择，退出"
        ;;
esac
