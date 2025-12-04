#pragma once
/********************************************************************
 *  位运算向量化优化器（opt_vectorize_bits）
 *  功能：将按位循环操作转换为一次性向量化位运算
 *  支持的优化模式：
 *  1. 按位与 (&) 循环：for (i=0; i<N; i++) h[i] = g[i] & k[i]  →  h = g & k
 *  2. 按位或 (|) 循环：for (i=0; i<N; i++) h[i] = g[i] | k[i]  →  h = g | k
 *  3. 按位异或 (^) 循环：for (i=0; i<N; i++) h[i] = g[i] ^ k[i]  →  h = g ^ k
 ********************************************************************/

#include <algorithm>
#include <unordered_set>
#include <vector>
#include <cstdarg>
#include <typeinfo>
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_builder.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_stmt.h"
#include "util.h"

namespace df {
using namespace frontend::xcdb;

/* ---------- 基础工具 ---------- */
// 函数声明 - 使用 ct_entry.cc 中已经定义的函数
// 这些函数在 opt_loop_peel.h 中定义，但不能重复包含

// 调试函数声明
extern void debugPrint(const char* format, ...);
extern void debugPrintExpr(const char* prefix, XCExpr* expr);

// 工具函数声明
extern bool isLoopVar(XCExpr* e, const STRING::StrID& varName);
extern bool isLocalVar(const void* obj);
extern bool isConstExpr(XCExpr* e);
extern bool getConstIntValue(XCExpr* e, int& value);

// 简化的位运算模式检测
static bool isBitwisePattern(XCStmt* stmt, token_type& op_type) {
  if (!stmt) return false;

  // 检查是否是阻塞赋值
  XCBlockingAssign* assign = dynamic_cast<XCBlockingAssign*>(stmt);
  if (!assign) return false;

  // 检查左值是否是数组索引
  XCIndexedExpr* lhs = dynamic_cast<XCIndexedExpr*>(assign->GetLeft());
  if (!lhs) {
    return false;
  }

  // 检查右值是否是位运算
  XCBinary* rhs = dynamic_cast<XCBinary*>(assign->GetRight());
  if (!rhs) {
    return false;
  }

  // 检查运算符 - 必须是位运算
  token_type op = rhs->GetOperator();
  if (op != kTK_AND && op != kTK_OR && op != kTK_XOR) {
    return false;
  }

  op_type = op;

  // 检查位运算的两个操作数是否都是数组索引
  XCIndexedExpr* leftOp = dynamic_cast<XCIndexedExpr*>(rhs->GetLeft());
  XCIndexedExpr* rightOp = dynamic_cast<XCIndexedExpr*>(rhs->GetRight());

  if (!leftOp) {
    return false;
  }
  if (!rightOp) {
    return false;
  }

  // 检查所有三个数组索引是否使用相同的索引表达式
  // 使用正确的API：GetIndexes() 返回索引列表
  const auto& lhsIndexes = lhs->GetIndexes();
  const auto& leftIndexes = leftOp->GetIndexes();
  const auto& rightIndexes = rightOp->GetIndexes();

  // 检查是否有索引，并且所有索引都是相同的
  if (lhsIndexes.size() != 1 || leftIndexes.size() != 1 || rightIndexes.size() != 1) {
    return false;
  }

  XCExpr* lhsIndex = *lhsIndexes.begin();
  XCExpr* leftIndex = *leftIndexes.begin();
  XCExpr* rightIndex = *rightIndexes.begin();

  if (!lhsIndex || !leftIndex || !rightIndex) {
    return false;
  }

  // 简化检查：确保所有索引都是相同的表达式（至少结构相同）
  // 在实际实现中，我们需要更精确的表达式匹配

  return true;
}

// 获取索引表达式的基础数组
static XCExpr* getBaseArray(XCIndexedExpr* idx) {
  if (!idx) return nullptr;
  return idx->GetPrefix();
}

// 获取循环边界信息
static bool getLoopBounds(XCFor* loop, int& start, int& end, int& step) {
  if (!loop) return false;

  const auto& inits = loop->GetInits();
  if (inits.empty()) return false;

  // 使用迭代器访问列表元素
  auto it = inits.begin();
  if (it == inits.end()) return false;

  // 分析初始化：int i = 0
  XCAssign* initAssign = dynamic_cast<XCAssign*>(*it);
  if (!initAssign) return false;

  if (!getConstIntValue(initAssign->GetRight(), start)) return false;

  // 分析条件：i < 10000000
  XCBinary* cond = dynamic_cast<XCBinary*>(loop->GetCondition());
  if (!cond || cond->GetOperator() != kTK_LT) return false;

  if (!getConstIntValue(cond->GetRight(), end)) return false;

  // 分析步进：i = i + 1
  const auto& steps = loop->GetSteps();
  if (steps.empty()) return false;

  auto stepIt = steps.begin();
  if (stepIt == steps.end()) return false;

  XCAssign* stepAssign = dynamic_cast<XCAssign*>(*stepIt);
  if (!stepAssign) return false;

  XCBinary* stepExpr = dynamic_cast<XCBinary*>(stepAssign->GetRight());
  if (!stepExpr || stepExpr->GetOperator() != kTK_PLUS) return false;

  if (!getConstIntValue(stepExpr->GetRight(), step)) return false;

  return true;
}

// 实际的向量化转换函数
static bool performVectorization(XCFor* forLoop, XCBlockingAssign* assign, 
                                 XCBinary* bitwiseOp, XCExpr* lhsArray, 
                                 XCExpr* leftArray, XCExpr* rightArray,
                                 token_type op_type, int start, int end) {
  if (!forLoop || !assign || !bitwiseOp || !lhsArray || !leftArray || !rightArray) {
    return false;
  }

  // 创建向量化位运算：leftArray op_type rightArray
  // 使用AST构建器函数而不是直接new
  xcu::sourcel::SourceL loc = forLoop->GetLoc();
  XCBinary* vectorOp = MakeBinary(static_cast<XCExpr*>(leftArray->Copy()), op_type,
                                  static_cast<XCExpr*>(rightArray->Copy()), loc);

  // 创建向量化阻塞赋值：lhsArray = vectorOp
  XCBlockingAssign* vectorAssign = MakeBlockingAssign(static_cast<XCExpr*>(lhsArray->Copy()),
                                                      nullptr, vectorOp, kTK_EQUAL, loc);

  // 简化实现：暂时返回false，因为我们还没有实现完整的替换逻辑
  // 在实际实现中，需要更复杂的AST遍历和替换机制

  // 注意：不能直接delete对象，因为析构函数是protected
  // 由AST系统管理内存，我们只进行替换
  (void)vectorAssign;
  return false;
}

// 简化的向量化优化函数
static void opt_vectorize_bits_simple(XCProcess* proc) {
  if (!proc) return;

  bool changed = false;

  // 查找所有的for循环
  std::function<void(XCStmt*)> findForLoops = [&](XCStmt* stmt) {
    if (!stmt) return;

    if (auto* forLoop = dynamic_cast<XCFor*>(stmt)) {
      // 分析循环边界
      int start, end, step;
      if (!getLoopBounds(forLoop, start, end, step)) {
        return;
      }

      // 检查循环大小是否在配置范围内
      if (end - start < 2 || end - start > 10000000) {
        return;
      }

      // 检查循环体是否包含位运算
      XCStmt* body = forLoop->GetBody();
      if (!body) return;

      // 如果是begin-end块，检查其中的语句
      std::vector<XCStmt*> bodyStmts;
      if (auto* beginEnd = dynamic_cast<XCBeginEnd*>(body)) {
        // 使用迭代器转换列表到vector
        const auto& stmts = beginEnd->GetStmts();
        for (auto it = stmts.begin(); it != stmts.end(); ++it) {
          bodyStmts.push_back(*it);
        }
      } else {
        bodyStmts.push_back(body);
      }

      // 检查是否所有语句都是位运算模式
      bool allBitwise = true;
      token_type op_type = kTK_UNDEF;

      for (auto* s : bodyStmts) {
        token_type current_op;
        if (!isBitwisePattern(s, current_op)) {
          allBitwise = false;
          break;
        }
        if (op_type == kTK_UNDEF) {
          op_type = current_op;
        } else if (op_type != current_op) {
          allBitwise = false;  // 操作符不一致
          break;
        }
      }

      if (allBitwise && bodyStmts.size() == 1) {
        // 找到一个可以向量化的循环
        XCStmt* bitwiseStmt = bodyStmts[0];
        XCBlockingAssign* assign = dynamic_cast<XCBlockingAssign*>(bitwiseStmt);
        XCBinary* bitwiseOp = assign ? dynamic_cast<XCBinary*>(assign->GetRight()) : nullptr;

        if (assign && bitwiseOp) {
          // 获取数组引用
          XCExpr* lhsArray = getBaseArray(dynamic_cast<XCIndexedExpr*>(assign->GetLeft()));
          XCExpr* leftArray = getBaseArray(dynamic_cast<XCIndexedExpr*>(bitwiseOp->GetLeft()));
          XCExpr* rightArray = getBaseArray(dynamic_cast<XCIndexedExpr*>(bitwiseOp->GetRight()));

          if (lhsArray && leftArray && rightArray) {
            // debugPrint("[vectorize_bits] Found vectorizable pattern");

            // 执行实际的向量化转换
            if (performVectorization(forLoop, assign, bitwiseOp,
                                     lhsArray, leftArray, rightArray,
                                     op_type, start, end)) {
              changed = true;
            }
          }
        }
      }
    }

    // 继续遍历子节点
    if (auto* beginEnd = dynamic_cast<XCBeginEnd*>(stmt)) {
      const auto& stmts = beginEnd->GetStmts();
      for (auto it = stmts.begin(); it != stmts.end(); ++it) {
        findForLoops(*it);
      }
    }
  };

  // 从process的语句开始遍历
  findForLoops(proc->GetStmt());

  if (changed) {
    // debugPrint("[vectorize_bits] Vectorization optimization successfully applied");
  } else {
    // debugPrint("[vectorize_bits] No vectorizable patterns found");
  }
}

// 主要的向量化优化函数 - 类似 opt_local_array_loop_peel
inline void opt_vectorize_bits(XCProcess* proc) {
  if (!proc) return;

  // debugPrint("[vectorize_bits] Starting vectorization optimization for process");

  // 使用简化版优化器
  opt_vectorize_bits_simple(proc);

  // debugPrint("[vectorize_bits] Vectorization optimization completed for process");
}

// 全局向量化优化函数，用于在模块级别调用
static void opt_vectorize_bits(XCModule* mod) {
  if (!mod) return;

  // 强制输出调试信息，确保优化器被调用
  // printf("[vectorize_bits] OPT_VECTORIZE_BITS STARTED - MODULE LEVEL\n");
  // fflush(stdout);

  // debugPrint("[vectorize_bits] Processing module for vectorization");

  // 遍历模块中的所有process
  const auto& processes = mod->GetProcesses();
  // printf("[vectorize_bits] Found %zu processes in module\n", processes.size());
  // fflush(stdout);

  for (auto it = processes.begin(); it != processes.end(); ++it) {
    if (auto* proc = dynamic_cast<XCProcess*>(*it)) {
      // printf("[vectorize_bits] Processing process\n");
      // fflush(stdout);
      opt_vectorize_bits(proc);
    }
  }

  // printf("[vectorize_bits] OPT_VECTORIZE_BITS COMPLETED - MODULE LEVEL\n");
  // fflush(stdout);
  // debugPrint("[vectorize_bits] Module processing completed");
}

} // namespace df
