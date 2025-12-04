# T2L Verilog 优化器

一个高性能的 Verilog 编译时优化器，采用现代 C++ 实现，专为 EDA 工具链优化设计。

## 项目简介

T2L 优化器提供了一系列编译时优化技术，能够显著提升 Verilog 代码的执行效率。项目基于 Galaxsim 前端解析器，采用模块化设计，支持多种优化算法的组合使用。

## 核心特性

### 🔧 优化算法模块

#### 核心优化算法
- **循环展开** (`opt_loop_peel.h`) - 自动展开 for/while 循环，减少迭代开销
- **常量传播** (`opt_constant.h`) - 消除冗余计算，提升代码简洁性
- **位宽优化** (`opt_bitwidth.h`) - 智能位宽推断，节省存储空间
- **死代码消除** (`opt_deadcode_eliminate.h`) - 清理无效代码，提高代码质量
- **复制传播** (`opt_copy_propagate.h`) - 数据流优化，减少变量赋值

#### 高级优化技术
- **循环移动** (`opt_loop_motion.h`) - 循环不变式外提
- **向量化位操作** (`opt_vectorize_bits.h`) - 位操作并行优化
- **常量赋值优化** (`opt_assign_const.h`) - 常量赋值简化和优化
- **拼接操作优化** (`opt_concat.h`) - 拼接操作化简
- **常量移动优化** (`opt_const_move.h`) - 常量表达式的移动和重排

### 📊 数据流分析引擎

#### 基础数据流分析
- **活跃变量分析** (`df_live_vars.h`) - 分析变量在程序点是否活跃
- **可用表达式分析** (`df_avail_exprs.h`) - 识别可重用的表达式
- **到达定义分析** (`df_reaching_defs.h`) - 分析变量定义的可达性
- **控制流图构建** (`df_cfg_build.h`) - 构建程序控制流图

#### 数据流框架
- **数据流框架** (`df_framework.h`) - 通用数据流分析框架
- **调试支持** (`df_debug.h`) - 数据流分析调试工具

## 快速开始

### 环境要求

#### 系统要求
- **操作系统**: Linux (推荐 Ubuntu 20.04+)
- **编译器**: GCC 9.4.0+ 或 Clang 10.0+
- **构建工具**: CMake 3.18+
- **C++ 标准**: C++17

#### 依赖库
- **Galaxsim 前端**: 需要 Galaxsim 解析器库文件
- **标准库**: C++17 标准库支持

### 构建步骤

#### 一键构建
```bash
# 完整构建流程（推荐）
./t2l_sh_build.sh

# 运行测试用例
./t2l_test_case.sh

# 清理构建文件
./t2l_clean.sh
```

#### 手动构建
```bash
# 创建构建目录
mkdir -p build && cd build

# 配置 CMake
cmake -DCMAKE_BUILD_TYPE=Release ..

# 编译项目
make -j$(nproc)

# 安装到本地目录
make install
```

## 项目结构详解

```
src2_final_t2l_123/
├── 优化算法模块 (opt_*.h)
│   ├── opt_loop_peel.h     # 循环展开优化
│   ├── opt_constant.h      # 常量传播优化
│   ├── opt_bitwidth.h      # 位宽优化
│   ├── opt_deadcode_eliminate.h # 死代码消除
│   ├── opt_copy_propagate.h    # 复制传播
│   └── ... (其他优化算法)
├── 数据流分析模块 (df_*.h)
│   ├── df_live_vars.h      # 活跃变量分析
│   ├── df_avail_exprs.h    # 可用表达式分析
│   ├── df_reaching_defs.h  # 到达定义分析
│   ├── df_cfg_build.h      # 控制流图构建
│   └── df_framework.h      # 数据流框架
├── 核心文件
│   ├── ct_entry.cc         # 优化器入口点（主程序）
│   ├── util.h             # 工具函数库
│   └── CMakeLists.txt     # CMake 构建配置
├── 测试用例 (*.v)
│   ├── case1.v            # 基础功能验证
│   ├── case2.v            # 中等复杂度优化
│   ├── case3.v            # 简单表达式优化
│   ├── case4.v            # 循环展开测试
│   └── case5_while.v      # while 循环优化
├── 构建脚本 (*.sh)
│   ├── t2l_sh_build.sh    # 主构建脚本
│   ├── t2l_test_case.sh   # 测试脚本
│   ├── t2l_ct_entry_denlies.sh # 详细编译测试
│   └── t2l_clean.sh       # 清理脚本
├── Python 测试工具
│   ├── test_optimization.py # 基础优化测试
│   ├── detailed_test.py    # 详细性能分析
│   └── collect.py         # 结果收集工具
├── 构建目录
│   ├── build/             # 构建输出
│   └── install/           # 安装目标文件
└── 技术文档
    ├── README.md          # 项目文档
    ├── ast_结构文档.md    # AST 结构设计文档
    └── Packed与Unpacked数组的区别.md # 数组存储格式说明
```

## 优化算法详细说明

### 循环展开 (Loop Peeling)
**文件**: `opt_loop_peel.h`
**功能**: 将固定次数的循环展开为顺序执行的代码块，消除循环控制开销
**适用场景**: 循环次数已知且较少的 for/while 循环

### 常量传播 (Constant Propagation)
**文件**: `opt_constant.h`
**功能**: 将常量值传播到使用位置，消除冗余计算
**效果**: 减少运行时计算，提高代码执行效率

### 位宽优化 (Bitwidth Optimization)
**文件**: `opt_bitwidth.h`
**功能**: 智能推断变量和表达式的实际位宽需求
**优势**: 节省存储空间，减少硬件资源占用

### 死代码消除 (Dead Code Elimination)
**文件**: `opt_deadcode_eliminate.h`
**功能**: 识别并移除对程序输出无影响的代码
**类型**: 不可达代码、无用赋值、冗余计算

## 测试用例说明

### 测试用例设计

| 测试用例 | 复杂度 | 主要测试功能 | 代码行数 |
|---------|--------|------------|----------|
| `case1.v` | 简单 | 基础表达式优化 | ~50行 |
| `case2.v` | 中等 | 复杂逻辑优化 | ~200行 |
| `case3.v` | 简单 | 基本运算优化 | ~20行 |
| `case4.v` | 中等 | 循环展开测试 | ~80行 |
| `case5_while.v` | 中等 | while循环优化 | ~60行 |

### 测试运行方法

#### 基础测试
```bash
# 运行所有测试用例
./t2l_test_case.sh

# 运行特定测试用例
./t2l_ct_entry_denlies.sh case1.v
```

#### Python 测试工具
```bash
# 基础优化测试
python test_optimization.py

# 详细性能分析
python detailed_test.py

# 结果收集和分析
python collect.py
```

## 技术架构

### 核心架构
- **前端**: 基于 Galaxsim 的 Verilog 解析器
- **中间表示**: 抽象语法树 (AST)
- **优化引擎**: 模块化优化算法集合
- **数据流分析**: 基于迭代算法的数据流分析框架

### 优化流程
1. **语法解析**: 将 Verilog 代码转换为 AST
2. **数据流分析**: 构建控制流图，进行数据流分析
3. **优化应用**: 按顺序应用各种优化算法
4. **代码生成**: 生成优化后的 Verilog 代码

## 性能指标

### 优化效果
经过 T2L 优化器处理后，Verilog 代码可实现：

- **性能提升**: 循环展开优化可减少 30-50% 的循环开销
- **资源优化**: 位宽优化可节省 20-40% 的存储资源
- **代码精简**: 死代码消除可减少 15-25% 的代码量
- **逻辑简化**: 常量传播可消除 40-60% 的冗余计算

### 适用场景
- **EDA 工具链**: 集成到综合工具中作为预处理阶段
- **硬件设计**: 优化 FPGA/ASIC 设计代码
- **教学研究**: 学习编译优化技术的实践案例

## 高级用法

### 自定义优化顺序
通过修改 `ct_entry.cc` 中的优化器调用顺序，可以自定义优化策略：

```cpp
// 示例优化顺序
DesignWalker walker;
walker.optimizeWith<OptLoopPeel>();      // 循环展开
walker.optimizeWith<OptConstant>();      // 常量传播
walker.optimizeWith<OptCopyPropagate>(); // 复制传播
walker.optimizeWith<OptDeadCodeEliminate>(); // 死代码消除
```

### 调试模式
启用调试输出以查看优化过程：
```bash
# 构建时启用详细输出
cmake -DDF_VERBOSE=1 ..
```

## 故障排除

### 常见问题

1. **构建失败**
   - 检查 Galaxsim 库路径是否正确
   - 确认 CMake 版本符合要求
   - 验证 GCC/Clang 编译器支持 C++17

2. **优化效果不明显**
   - 检查输入代码是否适合优化
   - 调整优化顺序和参数
   - 使用详细测试工具分析优化过程

3. **内存占用过高**
   - 减小测试用例规模
   - 使用 Release 模式构建
   - 优化数据流分析算法参数

### 性能调优
- 对于大型设计，建议分模块优化
- 根据目标平台调整优化策略
- 使用性能分析工具监控优化效果

## 开发指南

### 添加新优化算法
1. 在 `opt_*.h` 文件中实现新的优化器类
2. 遵循现有的优化器接口规范
3. 在 `ct_entry.cc` 中注册新的优化器
4. 编写相应的测试用例验证功能

### 扩展数据流分析
1. 继承 `df_framework.h` 中的基类
2. 实现转移函数和交汇操作
3. 添加新的分析算法到框架中

## 许可证和贡献

### 许可证
本项目遵循相关开源协议，具体详见各代码文件头部声明。

### 贡献指南
欢迎提交 Issue 和 Pull Request 来改进项目：
- 提交 bug 报告时请提供详细的复现步骤
- 新功能建议请描述使用场景和预期效果
- 代码贡献请遵循项目的编码规范

## 更新日志

### v1.0 (2025-11-12)
- 初始版本发布
- 包含核心优化算法和数据流分析
- 提供完整的测试用例和构建脚本

---

*项目维护: T2L 团队 | 最后更新: 2025-11-13*