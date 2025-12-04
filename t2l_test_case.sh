#!/usr/bin/env bash
#
# 交互式测试脚本 - Verilog优化器测试
# 用于测试特定case并显示优化结果

# 项目根目录
ROOT="$(pwd)"

echo "========================================"
echo " Verilog优化器测试脚本"
echo "========================================"

# 扫描当前目录下的所有.v和.sv文件
V_FILES=$(find . -maxdepth 1 -name "*.v" -o -name "*.sv" | sed 's|^./||' | sort)

# 检查是否有.v或.sv文件
if [ -z "$V_FILES" ]; then
    echo "❌ 错误: 当前目录下没有找到任何 .v 或 .sv 文件"
    exit 1
fi

# 显示可用的测试用例
echo ""
echo "📂 当前目录下的Verilog文件:"
echo ""

# 创建文件列表
FILE_LIST=()
INDEX=1

for file in $V_FILES; do
    FILE_LIST[$INDEX]="$file"
    
    # 获取文件大小和行数
    SIZE=$(du -h "$file" | cut -f1)
    LINES=$(wc -l < "$file")
    
    echo "$INDEX) $file (大小: $SIZE, 行数: $LINES)"
    INDEX=$((INDEX + 1))
done

echo ""

# 用户选择测试用例
read -p "🔍 请选择文件编号 (1-$((INDEX-1))): " choice

# 验证选择是否有效
if [ "$choice" -ge 1 ] 2>/dev/null && [ "$choice" -lt "$INDEX" ] 2>/dev/null; then
    TEST_CASE="${FILE_LIST[$choice]}"
    echo "✅ 选择: $TEST_CASE"
else
    echo "⚠️  无效选择，使用默认测试用例: case2.v"
    if [ -f "case2.v" ]; then
        TEST_CASE="case2.v"
    else
        # 如果没有case2.v，使用第一个文件
        TEST_CASE="${FILE_LIST[1]}"
        echo "⚠️  case2.v不存在，使用第一个文件: $TEST_CASE"
    fi
fi

echo ""

# 检查测试用例文件是否存在
if [ ! -f "$TEST_CASE" ]; then
    echo "❌ 错误: 测试用例文件 $TEST_CASE 不存在"
    exit 1
fi

echo "📋 测试用例内容预览:"
echo "========================================"
head -20 "$TEST_CASE"
echo "========================================"
echo ""

# 生成时间戳和输出目录
TIMESTAMP=$(date +"%Y%m%d_%H%M%S")
OUTPUT_DIR="$ROOT/test_output_${TEST_CASE%.*}_${TIMESTAMP}"
OUTPUT_FILE="$OUTPUT_DIR/test_results.log"

# 创建输出目录
mkdir -p "$OUTPUT_DIR"
echo "📁 输出目录已创建: $OUTPUT_DIR"

# 保存测试用例副本到输出目录
cp "$TEST_CASE" "$OUTPUT_DIR/"
echo "📄 测试用例已复制到: $OUTPUT_DIR/$TEST_CASE"

# 检查galaxsim是否可用
if ! command -v galaxsim >/dev/null 2>&1; then
    echo "❌ 错误: galaxsim 未找到"
    echo "请确保galaxsim已正确安装并添加到PATH环境变量"
    exit 1
fi

# 检查是否使用install目录中的库文件
INSTALL_LIB="$ROOT/install/lib/liboptimizations.so"
if [ ! -f "$INSTALL_LIB" ]; then
    echo "❌ 错误: install目录中的库文件不存在: $INSTALL_LIB"
    echo ""
    echo "⚠️  **重要提示**:"
    echo "   1. 请先运行 ./sh_build.sh 构建项目"
    echo "   2. 这样才能确保使用最新的优化器库"
    echo "   3. 否则将使用系统默认库（可能不是最新版本）"
    echo ""
    read -p "是否继续使用系统默认库进行测试? (y/n): " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "❌ 测试取消，请先运行 ./sh_build.sh"
        exit 1
    fi
    echo "⚠️  使用系统默认库路径进行测试"
    echo "   注意: 结果可能不是基于最新优化器的"
else
    echo "✅ 明确使用install目录中的库文件: $INSTALL_LIB"
    # 设置库路径环境变量
    export OPTIMIZATION_HOME="$ROOT/install/lib"
    echo "📋 已设置 OPTIMIZATION_HOME=$OPTIMIZATION_HOME"
    
    # 明确告诉用户使用的是哪个库文件
    echo "🔍 使用的库文件详细信息:"
    ls -la "$INSTALL_LIB"
    echo ""
fi

echo ""
echo "🚀 开始运行优化测试..."
echo "命令: galaxsim $TEST_CASE -dump_design -dump_json -check_design"
echo ""

# 运行测试并保存结果
echo "========================================"
echo " 测试输出 (实时显示)"
echo "========================================"

# 运行测试并同时显示输出和保存到文件
galaxsim "$TEST_CASE" -dump_design -dump_json -check_design 2>&1 | tee "$OUTPUT_FILE"

# 检查执行结果
if [ ${PIPESTATUS[0]} -eq 0 ]; then
    echo ""
    echo "✅ 测试执行成功!"
else
    echo ""
    echo "⚠️  测试执行可能有警告或错误"
fi

echo ""
echo "========================================"
echo " 测试完成总结"
echo "========================================"
echo "📁 输出目录: $OUTPUT_DIR"
echo "📄 完整日志: $OUTPUT_FILE"
echo "📋 测试用例: $TEST_CASE"

# 显示生成的diags文件
if [ -d "diags" ]; then
    echo ""
    echo "📊 生成的diags文件:"
    ls -la "diags/" | grep -E "\.(sv|json)$" | head -10
    
    # 复制diags文件到输出目录
    cp -r "diags/" "$OUTPUT_DIR/" 2>/dev/null && echo "📁 diags目录已复制到输出目录"
fi

# 显示关键信息
echo ""
echo "🔍 查看优化结果的关键位置:"
echo "1. 查看输出日志: cat $OUTPUT_FILE | grep -A5 -B5 '优化\|删除\|传播\|简化'"
echo "2. 查看diags目录: ls -la $OUTPUT_DIR/diags/"
echo "3. 查看优化前后代码: cat $OUTPUT_DIR/diags/design_*.sv | head -50"

# 生成快速查看命令
echo ""
echo "💡 快速查看命令:"
echo "cat $OUTPUT_FILE | grep -E '优化|删除|传播|简化' -A3 -B3"
echo "ls -la $OUTPUT_DIR/diags/"
echo "cat $OUTPUT_DIR/diags/design_CTOptimizations_pre.sv | head -30"
echo "cat $OUTPUT_DIR/diags/design_CTOptimizations_post.sv | head -30"

# 自动对比优化前后的代码
echo ""
echo "========================================"
echo " 🔍 自动对比优化前后代码"
echo "========================================"

# 检查是否存在pre和post文件
if [ -d "$OUTPUT_DIR/diags" ]; then
    PRE_FILE="$OUTPUT_DIR/diags/design_CTOptimizations_pre.sv"
    POST_FILE="$OUTPUT_DIR/diags/design_CTOptimizations_post.sv"
    
    if [ -f "$PRE_FILE" ] && [ -f "$POST_FILE" ]; then
        echo "📊 开始对比优化前后代码..."
        echo ""
        
        # 计算文件大小差异
        PRE_SIZE=$(wc -l < "$PRE_FILE")
        POST_SIZE=$(wc -l < "$POST_FILE")
        SIZE_DIFF=$((PRE_SIZE - POST_SIZE))
        
        echo "📏 代码行数对比:"
        echo "  优化前: $PRE_SIZE 行"
        echo "  优化后: $POST_SIZE 行"
        if [ $SIZE_DIFF -gt 0 ]; then
            echo "  🎯 优化效果: 减少了 $SIZE_DIFF 行代码"
        elif [ $SIZE_DIFF -lt 0 ]; then
            echo "  ⚠️  优化后代码增加了 $((-SIZE_DIFF)) 行"
        else
            echo "  ➡️  代码行数没有变化"
        fi
        
        echo ""
        
        # 使用diff进行详细对比
        if command -v diff >/dev/null 2>&1; then
            echo "📝 代码差异对比:"
            echo "----------------------------------------"
            
            # 只显示有差异的部分，限制显示行数避免过多输出
            DIFF_RESULT=$(diff -u "$PRE_FILE" "$POST_FILE" | grep -E '^[-+][^-+]' | head -30)
            
            if [ -n "$DIFF_RESULT" ]; then
                echo "$DIFF_RESULT" | sed 's/^-/❌ 删除:/; s/^+/✅ 添加:/; s/^ /  /'
                echo ""
                echo "📋 完整差异对比命令: diff -u \"$PRE_FILE\" \"$POST_FILE\""
            else
                echo "  代码没有变化"
            fi
        else
            echo "⚠️  diff命令不可用，无法进行详细对比"
        fi
        
        echo ""
        
        # 生成对比摘要文件
        COMPARE_FILE="$OUTPUT_DIR/optimization_comparison.txt"
        echo "优化对比摘要 - $(date)" > "$COMPARE_FILE"
        echo "测试用例: $TEST_CASE" >> "$COMPARE_FILE"
        echo "输出目录: $OUTPUT_DIR" >> "$COMPARE_FILE"
        echo "" >> "$COMPARE_FILE"
        echo "📊 代码行数统计:" >> "$COMPARE_FILE"
        echo "  优化前文件: $PRE_FILE ($PRE_SIZE 行)" >> "$COMPARE_FILE"
        echo "  优化后文件: $POST_FILE ($POST_SIZE 行)" >> "$COMPARE_FILE"
        echo "  行数变化: $SIZE_DIFF 行" >> "$COMPARE_FILE"
        echo "" >> "$COMPARE_FILE"
        
        if command -v diff >/dev/null 2>&1; then
            echo "📝 差异统计:" >> "$COMPARE_FILE"
            diff -u "$PRE_FILE" "$POST_FILE" | grep -E '^[-+]' | sort | uniq -c | sort -nr >> "$COMPARE_FILE"
        fi
        
        echo "📄 对比摘要已保存到: $COMPARE_FILE"
        
    else
        echo "⚠️  无法找到优化前后的代码文件"
        if [ ! -f "$PRE_FILE" ]; then
            echo "   缺失文件: $PRE_FILE"
        fi
        if [ ! -f "$POST_FILE" ]; then
            echo "   缺失文件: $POST_FILE"
        fi
    fi
else
    echo "⚠️  diags目录不存在，无法进行对比"
fi

echo ""
echo "========================================"
echo " 测试完成!"
echo "========================================"
echo "所有输出文件已保存到: $OUTPUT_DIR"
echo "下次测试时会自动创建新的时间戳目录"
echo ""

# 更新快速查看命令
echo "💡 快速查看命令:"
echo "cat $OUTPUT_DIR/optimization_comparison.txt"
echo "diff -u \"$OUTPUT_DIR/diags/design_CTOptimizations_pre.sv\" \"$OUTPUT_DIR/diags/design_CTOptimizations_post.sv\""
echo "cat $OUTPUT_FILE | grep -E '优化|删除|传播|简化' -A3 -B3"

# 设置执行权限
chmod +x "$ROOT/test_case.sh"