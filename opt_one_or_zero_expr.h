#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_builder.h"
#include "ast/token/xc_token.h"
#include <iostream>

using namespace frontend::xcdb;

// 表达式简化优化器
class ExprSimplifier : public XCVisitor {
private:
    bool changed = false;
    bool single_replace = false;
    XCExpr* single_replace_expr = nullptr;

    XCNode* parent_node = nullptr;  // 当前表达式的父节点，用于替换
    
    // 检查表达式是否为常量值
    bool isConstExpr(XCExpr* expr) {
        if (!expr) return false;
        return expr->IsConstExpr(nullptr);
    }
    
    // 获取表达式的常量整数值（如果可能）
    // 返回：true 表示是常量，value 存储值
    bool getConstIntValue(XCExpr* expr, int& value) {
        if (!expr || !isConstExpr(expr)) return false;
        
        // std::cout<<expr->GetXCClassName()<<"(with expr)::"<<expr->GetPrettyPrintedString()<<std::endl;

        if (auto* lit = expr->ConstVal(0, nullptr)) {
            if (auto* intVal = dynamic_cast<XCIntVal*>(lit)) {
                value = intVal->GetIntValue();
                return true;
            }
            if (auto* realVal = dynamic_cast<XCRadixVal*>(lit)) {
                value = realVal->GetIntValue();
                return true;
            }
        }
        return false;
    }
    
    // 检查表达式是否为常量非零值（真值）- 用于逻辑运算符
    bool isTruthy(XCExpr* expr) {
        int value;
        if (getConstIntValue(expr, value)) {
            return value != 0;
        }
        return false;
    }
    
    // 检查表达式是否为常量零值（假值）- 用于逻辑运算符
    bool isFalsy(XCExpr* expr) {
        if (!expr) return true;
        int value;
        if (getConstIntValue(expr, value)) {
            return value == 0;
        }
        return false;
    }
    
    // 检查表达式是否为常量0 - 用于按位运算符
    bool isConstZero(XCExpr* expr) {
        int value;
        if (getConstIntValue(expr, value)) {
            return value == 0;
        }
        return false;
    }
    
    // 检查表达式是否为常量全1（所有位都是1）- 用于按位运算符
    // 对于32位整数，全1是 -1（二进制补码）
    bool isConstAllOnes(XCExpr* expr) {
        int value;
        if (getConstIntValue(expr, value)) {
            // 对于32位，全1是 -1（但这里简化处理，检查是否为 -1）
            // 更准确的做法是检查所有位是否为1，但这里先简化
            return value == -1;
        }
        return false;
    }
    
    // 创建常量整数节点
    XCIntVal* makeIntVal(int value, const xcu::sourcel::SourceL& loc) {
        return MakeIntVal(value, loc);
    }
    
    // 替换表达式
    bool replaceExpr(XCExpr* oldExpr, XCExpr* newExpr) {
        if (!oldExpr || !newExpr || !parent_node) return false;
        
        // 尝试在父节点中替换表达式
        std::cout<<"parent_node: "<<parent_node->GetXCClassName()<<"(with parent_node)::"<<parent_node->GetPrettyPrintedString()<<std::endl;

        std::cout<<"oldExpr: "<<oldExpr->GetXCClassName()<<"(with oldExpr)::"<<oldExpr->GetPrettyPrintedString()<<" to "<<newExpr->GetXCClassName()<<"(with newExpr)::"<<newExpr->GetPrettyPrintedString()<<std::endl;
        
        if (parent_node->ReplaceExpr(oldExpr, newExpr, false)) {
            changed = true;
            return true;
        }
        return false;
    }

public:
    bool getChanged() const { return changed; }
    void resetChanged() { changed = false; }
    
    // 处理过程块入口 - 只遍历表达式，不处理语句
    void VisitXCProcess(XCProcess* proc) override {
        if (!proc) return;
        // 从 process 的语句开始，让系统自动遍历所有表达式
        if (auto* stmt = proc->GetStmt()) {
            TraverseNode(stmt);
        }
    }
    
    // 处理所有表达式 - 这是核心方法，自动遍历所有子表达式
    // void VisitXCExpr(XCExpr* expr) override {
    //     if (!expr) return;
        
    //     // 保存父节点并设置当前节点为父节点（用于子节点替换）
    //     XCNode* saved_parent = parent_node;
    //     parent_node = expr;
        
    //     // 继续遍历子表达式（TraverseXCExpr 会自动处理所有子节点）
    //     TraverseXCExpr(expr);
    //     std::cout<<expr->GetXCClassName()<<"(with expr)::"<<expr->GetPrettyPrintedString()<<std::endl;
    //     // 恢复父节点
    //     parent_node = saved_parent;
    // }
    
    // 处理二元表达式
    void VisitXCBinary(XCBinary* bin) override {
        if (!bin) return;
        
        XCExpr* left = bin->GetLeft();
        XCExpr* right = bin->GetRight();
        if (!left || !right) return;
        
        // 先递归遍历子表达式
        // 保存父节点（bin 的父节点），用于后续替换 bin 本身
        XCNode* bin_parent = parent_node;
        
        // 设置 parent_node = bin，用于遍历 bin 的子节点
        parent_node = bin;
        
        // 检查是否可以简化（使用更新后的左右操作数）
        left = bin->GetLeft();
        right = bin->GetRight();
        if (!left || !right) return;
        
        token_type op = bin->GetOperator();
        const xcu::sourcel::SourceL& loc = bin->GetLoc();
        
        // ========== 逻辑运算符优化 ==========
        // 逻辑或 (||): 短路求值
        // 1 || expr -> 1（左操作数为真，整个表达式为真，不需要计算右操作数）
        // 注意：对于变量，我们无法确定其值，所以不进行优化
        if (op == kTK_LOGOR) {
            if (isTruthy(left) || isTruthy(right)) {
                // 左操作数为真，整个表达式替换为1
                XCIntVal* newExpr = makeIntVal(1, loc);
                single_replace = true;
                single_replace_expr = newExpr;
                return;
                // if (replaceExpr(bin, newExpr)) {
                //     return;  // 已替换，不再继续
                // }
            }
            
        }
        
        // 逻辑与 (&&): 短路求值
        // 0 && expr -> 0（左操作数为假，整个表达式为假，不需要计算右操作数）
        // 注意：对于变量，我们无法确定其值，所以不进行优化
        if (op == kTK_LOGAND) {
            if (isFalsy(left) || isFalsy(right)) {
                // 左操作数为假，整个表达式替换为0
                XCIntVal* newExpr = makeIntVal(0, loc);
                single_replace = true;
                single_replace_expr = newExpr;
                return;
            }
            // 注意：对于逻辑与，如果右操作数为假，我们无法简化，因为左操作数可能已经计算
        }
        
        // ========== 按位运算符优化 ==========
        // 按位与 (&): 逐位运算
        // 0 & expr -> 0（任何数与0按位与都是0）
        // expr & 0 -> 0
        // 全1 & expr -> expr（任何数与全1按位与等于自身）
        // expr & 全1 -> expr
        // 注意：kTK_AND (263) 是关键字token，用于门级原语声明，不是表达式运算符
        // 这里只处理 kTK_REDAND (523)，它是按位与运算符 &
        if (op == kTK_REDAND) {
            if (isConstZero(left) || isConstZero(right)) {
                // 左操作数为0，整个表达式替换为0
                XCIntVal* newExpr = makeIntVal(0, loc);
                single_replace = true;
                single_replace_expr = newExpr;
                return;
            }
            if (isConstAllOnes(left) || isConstAllOnes(right)) {
                // 左操作数为全1，整个表达式替换为右操作数
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                single_replace = true;
                single_replace_expr = newExpr;
                return;
            }
            
        }
        
        // 按位或 (|): 逐位运算
        // 全1 | expr -> 全1（任何数与全1按位或都是全1）
        // 0 | expr -> expr（任何数与0按位或等于自身）
        // expr | 0 -> expr
        if (op == kTK_REDOR) {
            if (isConstAllOnes(left) || isConstAllOnes(right)) {
                // 左操作数为全1，整个表达式替换为-1（全1）
                XCIntVal* newExpr = makeIntVal(-1, loc);
                single_replace = true;
                single_replace_expr = newExpr;
                return;
            }
            
            if (isConstZero(left) || isConstZero(right)) {
                // 左操作数为0，整个表达式替换为右操作数
                // 注意：这里需要复制右操作数，而不是直接使用
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                single_replace = true;
                single_replace_expr = newExpr;
                return;
            }
            
        }



        // 遍历左右子表达式
        if (left) TraverseNode(left);
        if (single_replace) {
            bin->ReplaceExpr(left, single_replace_expr,true);
            single_replace = false;
            single_replace_expr = nullptr;
        }

        if (right) TraverseNode(right);
        if (single_replace) {
            bin->ReplaceExpr(right, single_replace_expr, true);
            single_replace = false;
            single_replace_expr = nullptr;
        }
        // std::cout<<bin->GetXCClassName()<<"(with bin)::"<<bin->GetPrettyPrintedString()<<std::endl;
        
        // 恢复父节点（bin 的父节点），用于替换 bin 本身
        parent_node = bin_parent;
        
        
    }
    
    // 处理一元表达式 - 继续遍历
    // void VisitXCUnary(XCUnary* unary) override {
    //     if (!unary) return;
        
    //     XCNode* saved_parent = parent_node;
    //     parent_node = unary;
        
    //     if (auto* arg = unary->GetArg()) {
    //         TraverseNode(arg);
    //     }
        
    //     parent_node = saved_parent;
    // }
    
    // // 处理三元表达式 - 继续遍历
    // void VisitXCTernary(XCTernary* ternary) override {
    //     if (!ternary) return;
        
    //     XCNode* saved_parent = parent_node;
    //     parent_node = ternary;
        
    //     if (auto* cond = ternary->GetIfExpr()) {
    //         TraverseNode(cond);
    //     }
    //     if (auto* thenExpr = ternary->GetThenExpr()) {
    //         TraverseNode(thenExpr);
    //     }
    //     if (auto* elseExpr = ternary->GetElseExpr()) {
    //         TraverseNode(elseExpr);
    //     }
        
    //     parent_node = saved_parent;
    // }
};

inline void opt_one_or_zero_expr(XCProcess* p) {
    if (!p) return;
    
    // 创建表达式简化器
    ExprSimplifier simplifier;
    
    // 遍历所有表达式，只要AST有变化就继续优化，直到没有变化为止
    // 设置安全上限防止无限循环（虽然理论上不应该发生）
    const int MAX_PASSES = 100;
    int pass = 0;
    
    do {
        simplifier.resetChanged();
        // 正确传递 process，使用 Accept 方法
        p->Accept(simplifier);
        
        pass++;
        // 如果本次遍历没有变化，停止优化
        // 或者达到安全上限，强制停止
    } while (simplifier.getChanged() && pass < MAX_PASSES);
    // std::cout<<"pass number: "<<pass<<std::endl;
}
