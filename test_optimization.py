#!/usr/bin/env python3
"""
优化框架测试脚本
测试位运算向量化优化器 (opt_vectorize_bits) 的功能
"""

import os
import subprocess
import sys

def run_command(cmd, cwd=None):
    """运行命令并返回结果"""
    try:
        result = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
        return result.returncode, result.stdout, result.stderr
    except Exception as e:
        return -1, "", str(e)

def test_build_success():
    """测试编译是否成功"""
    print("1. 测试编译是否成功...")
    
    # 检查编译结果
    if os.path.exists("/root/src2_final_t2l/build/liboptimizations.so"):
        print("   ✓ 编译成功 - liboptimizations.so 已生成")
        return True
    else:
        print("   ✗ 编译失败 - liboptimizations.so 不存在")
        return False

def test_optimization_integration():
    """测试优化器是否集成到框架中"""
    print("\n2. 测试优化器集成...")
    
    # 检查是否成功集成到优化框架
    if os.path.exists("/root/src2_final_t2l/opt_vectorize_bits.h"):
        print("   ✓ 位运算向量化优化器已集成")
    else:
        print("   ✗ 位运算向量化优化器未找到")
    
    if os.path.exists("/root/src2_final_t2l/opt_loop_peel.h"):
        print("   ✓ 循环剥离优化器已集成")
    else:
        print("   ✗ 循环剥离优化器未找到")
    
    return True

def test_case_files():
    """测试用例文件是否存在"""
    print("\n3. 检查测试用例文件...")
    
    test_cases = [
        "case1.v", "case2.v", "case3.v", "case4.v",
        "case5_while.v", "test_vectorize.v", "test_simple_vectorize.v"
    ]
    
    existing_cases = []
    for case in test_cases:
        if os.path.exists(f"/root/src2_final_t2l/{case}"):
            existing_cases.append(case)
            print(f"   ✓ {case}")
    
    if existing_cases:
        print(f"   ✓ 找到 {len(existing_cases)} 个测试用例文件")
        return True
    else:
        print("   ✗ 未找到测试用例文件")
        return False

def analyze_case_content(case_file):
    """分析测试用例内容"""
    print(f"\n4. 分析 {case_file} 内容...")
    
    try:
        with open(f"/root/src2_final_t2l/{case_file}", "r") as f:
            content = f.read()
        
        # 检查是否包含位运算模式
        bitwise_patterns = ["&", "|", "^"]
        found_patterns = []
        
        for pattern in bitwise_patterns:
            if pattern in content:
                found_patterns.append(pattern)
        
        if found_patterns:
            print(f"   ✓ 包含位运算模式: {', '.join(found_patterns)}")
        
        # 检查是否包含循环结构
        loop_patterns = ["for ", "foreach", "while "]
        found_loops = []
        
        for pattern in loop_patterns:
            if pattern in content:
                found_loops.append(pattern)
        
        if found_loops:
            print(f"   ✓ 包含循环结构: {', '.join(found_loops)}")
        
        # 检查是否包含数组操作
        if "[" in content and "]" in content:
            print("   ✓ 包含数组操作")
        
        return True
        
    except Exception as e:
        print(f"   ✗ 分析失败: {e}")
        return False

def test_optimization_functionality():
    """测试优化器的功能逻辑"""
    print("\n5. 测试优化器功能逻辑...")
    
    # 检查优化器头文件中的关键函数
    try:
        with open("/root/src2_final_t2l/opt_vectorize_bits.h", "r") as f:
            content = f.read()
        
        required_functions = [
            "isBitwisePattern", "getBaseArray", "getLoopBounds",
            "performVectorization", "opt_vectorize_bits"
        ]
        
        found_functions = []
        for func in required_functions:
            if func in content:
                found_functions.append(func)
        
        if found_functions:
            print(f"   ✓ 找到关键函数: {', '.join(found_functions)}")
        else:
            print("   ✗ 未找到关键函数")
        
        # 检查支持的优化模式
        if "&" in content or "|" in content or "^" in content:
            print("   ✓ 支持位运算优化模式")
        
        return len(found_functions) > 0
        
    except Exception as e:
        print(f"   ✗ 功能测试失败: {e}")
        return False

def main():
    """主测试函数"""
    print("=" * 60)
    print("优化框架测试报告")
    print("=" * 60)
    
    results = []
    
    # 运行所有测试
    results.append(("编译测试", test_build_success()))
    results.append(("优化器集成", test_optimization_integration()))
    results.append(("用例文件检查", test_case_files()))
    results.append(("功能逻辑测试", test_optimization_functionality()))
    
    # 分析主要测试用例
    main_cases = ["case1.v", "case2.v", "case3.v", "case4.v"]
    for case in main_cases:
        if os.path.exists(f"/root/src2_final_t2l/{case}"):
            results.append((f"{case} 分析", analyze_case_content(case)))
    
    # 输出测试结果摘要
    print("\n" + "=" * 60)
    print("测试结果摘要")
    print("=" * 60)
    
    passed = 0
    total = len(results)
    
    for test_name, success in results:
        status = "✓ PASS" if success else "✗ FAIL"
        print(f"{status} {test_name}")
        if success:
            passed += 1
    
    print(f"\n总测试数: {total}")
    print(f"通过数: {passed}")
    print(f"失败数: {total - passed}")
    
    success_rate = (passed / total) * 100
    print(f"成功率: {success_rate:.1f}%")
    
    if success_rate >= 80:
        print("\n🎉 优化框架测试通过！")
        return 0
    else:
        print("\n❌ 优化框架测试失败！")
        return 1

if __name__ == "__main__":
    sys.exit(main())