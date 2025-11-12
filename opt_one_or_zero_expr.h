#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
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
    
    // 检查表达式是否为常量1 - 用于算术运算符
    bool isConstOne(XCExpr* expr) {
        int value;
        if (getConstIntValue(expr, value)) {
            return value == 1;
        }
        return false;
    }
    
    // 检查两个表达式是否引用同一个变量（用于 a-a, a/a, a%a 等优化）
    bool isSameExpr(XCExpr* left, XCExpr* right) {
        if (!left || !right) return false;
        
        // 如果都是变量引用，比较目标
        if (auto* leftRef = dynamic_cast<XCRefExpr*>(left)) {
            if (auto* rightRef = dynamic_cast<XCRefExpr*>(right)) {
                return leftRef->GetTarget() == rightRef->GetTarget();
            }
        }
        
        // 如果都是常量，比较值
        int leftVal, rightVal;
        if (getConstIntValue(left, leftVal) && getConstIntValue(right, rightVal)) {
            return leftVal == rightVal;
        }
        
        // 其他情况，暂时认为不相同（可以后续扩展）
        return false;
    }
    
    // 获取表达式的位宽（用于移位运算优化）
    long getExprWidth(XCExpr* expr) {
        if (!expr) return 0;
        long widthSign = expr->WidthSign(nullptr);
        return widthSign < 0 ? -widthSign : widthSign;  // 取绝对值
    }
    
    // 创建常量整数节点
    XCIntVal* makeIntVal(int value, const xcu::sourcel::SourceL& loc) {
        return MakeIntVal(value, loc);
    }
    
    // 替换表达式
    bool replaceExpr(XCExpr* oldExpr, XCExpr* newExpr) {
        if (!oldExpr || !newExpr || !parent_node) return false;
        
        // 尝试在父节点中替换表达式
        // std::cout<<"parent_node: "<<parent_node->GetXCClassName()<<"(with parent_node)::"<<parent_node->GetPrettyPrintedString()<<std::endl;

        // std::cout<<"oldExpr: "<<oldExpr->GetXCClassName()<<"(with oldExpr)::"<<oldExpr->GetPrettyPrintedString()<<" to "<<newExpr->GetXCClassName()<<"(with newExpr)::"<<newExpr->GetPrettyPrintedString()<<std::endl;
        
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
    
    // 处理语句 - 设置parent_node为语句，然后遍历语句中的表达式
    // void VisitXCStmt(XCStmt* stmt) override {
    //     if (!stmt) return;
    //     // 保存父节点并设置当前语句为父节点
    //     XCNode* saved_parent = parent_node;
    //     parent_node = stmt;
        
    //     // 继续遍历语句（TraverseNode会自动处理所有子节点，包括表达式）
    //     TraverseNode(stmt);
        
    //     // 恢复父节点
    //     parent_node = saved_parent;
    // }
    
    // 处理阻塞赋值语句
    void VisitXCBlockingAssign(XCBlockingAssign* assign) override {
        if (!assign) return;

        // std::cout<<"assign: "<<assign->GetXCClassName()<<"(with assign)::"<<assign->GetPrettyPrintedString()<<std::endl;
        XCNode* saved_parent = parent_node;
        parent_node = assign;
        
        // 遍历左值表达式
        if (auto* left = assign->GetLeft()) {
            TraverseNode(left);
        }
        // 遍历右值表达式
        if (auto* right = assign->GetRight()) {
            TraverseNode(right);
        }
        
        parent_node = saved_parent;
    }
    
    // // 处理非阻塞赋值语句
    // void VisitXCNonBlockingAssign(XCNonBlockingAssign* assign) override {
    //     if (!assign) return;
    //     XCNode* saved_parent = parent_node;
    //     parent_node = assign;
        
    //     // 遍历左值表达式
    //     if (auto* left = assign->GetLeft()) {
    //         TraverseNode(left);
    //     }
    //     // 遍历右值表达式
    //     if (auto* right = assign->GetRight()) {
    //         TraverseNode(right);
    //     }
        
    //     parent_node = saved_parent;
    // }
    

    // // 处理连续赋值语句
    // void VisitXCAssign(XCAssign* assign) override {
    //     if (!assign) return;
    //     XCNode* saved_parent = parent_node;
    //     parent_node = assign;
        
    //     // 遍历左值表达式
    //     if (auto* left = assign->GetLeft()) {
    //         TraverseNode(left);
    //     }
    //     // 遍历右值表达式
    //     if (auto* right = assign->GetRight()) {
    //         TraverseNode(right);
    //     }
        
    //     parent_node = saved_parent;
    // }
    
    // // 处理if-else语句
    // void VisitXCIfElse(XCIfElse* ifStmt) override {
    //     if (!ifStmt) return;
    //     XCNode* saved_parent = parent_node;
    //     parent_node = ifStmt;
        
    //     // 遍历条件表达式
    //     if (auto* cond = ifStmt->GetIfExpr()) {
    //         TraverseNode(cond);
    //     }
    //     // 遍历then语句
    //     if (auto* thenStmt = ifStmt->GetThenStmt()) {
    //         TraverseNode(thenStmt);
    //     }
    //     // 遍历else语句
    //     if (auto* elseStmt = ifStmt->GetElseStmt()) {
    //         TraverseNode(elseStmt);
    //     }
        
    //     parent_node = saved_parent;
    // }
    
    // 处理所有表达式 - 这是核心方法，自动遍历所有子表达式
    void VisitXCExpr(XCExpr* expr) override {
        if (!expr) return;
        // std::cout<<expr->GetXCClassName()<<"(with expr)::"<<expr->GetPrettyPrintedString()<<std::endl;
        // 保存父节点并设置当前节点为父节点（用于子节点替换）
        XCNode* saved_parent = parent_node;
        parent_node = expr;
        
        // 继续遍历子表达式（TraverseXCExpr 会自动处理所有子节点）
        TraverseXCExpr(expr);
        
        // 恢复父节点
        parent_node = saved_parent;
    }
    
    // 处理二元表达式
    void VisitXCBinary(XCBinary* bin) override {
        // std::cout<<"ExprSimplifier: VisitXCBinary: "<<bin->GetPrettyPrintedString()<<std::endl;
        // return;
        // std::cout<<"VisitXCBinary::::"<<bin->GetPrettyPrintedString()<<std::endl;
        if (!bin) return;
        
        XCExpr* left = bin->GetLeft();
        XCExpr* right = bin->GetRight();
        if (!left || !right) return;
        
        
        
        token_type op = bin->GetOperator();
        const xcu::sourcel::SourceL& loc = bin->GetLoc();
        
        // 先检查当前表达式是否可以优化（避免无用的遍历）
        // 如果可以优化，直接替换并返回，不需要遍历子表达式
        
        // ========== 逻辑运算符优化 ==========
        // 逻辑或 (||): 短路求值
        // 1 || expr -> 1（左操作数为真，整个表达式为真，不需要计算右操作数）
        // 注意：对于变量，我们无法确定其值，所以不进行优化
        if (op == kTK_LOGOR) {
            if (isTruthy(left) || isTruthy(right)) {
                // 左操作数为真，整个表达式替换为1
                XCIntVal* newExpr = makeIntVal(1, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 逻辑与 (&&): 短路求值
        // 0 && expr -> 0（左操作数为假，整个表达式为假，不需要计算右操作数）
        // 注意：对于变量，我们无法确定其值，所以不进行优化
        if (op == kTK_LOGAND) {
            if (isFalsy(left) || isFalsy(right)) {
                // 左操作数为假，整个表达式替换为0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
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
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstAllOnes(left)) {
                // 左操作数为全1，整个表达式替换为右操作数
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstAllOnes(right)) {
                // 右操作数为全1，整个表达式替换为左操作数
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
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
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 按位异或 (^): 逐位运算
        // a ^ a -> 0（任何数与自己异或都是0）
        // a ^ 0 -> a（任何数与0异或等于自身）
        // 0 ^ a -> a
        if (op == kTK_REDXOR) {
            if (isSameExpr(left, right)) {
                // 两个操作数相同，整个表达式替换为0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstZero(left)) {
                // 左操作数为0，整个表达式替换为右操作数
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstZero(right)) {
                // 右操作数为0，整个表达式替换为左操作数
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // ========== 移位运算符优化 ==========
        // 左移 (<<): a << 0 -> a
        // 如果 a 是 n 位，那么 a << (n的整数倍) -> 0
        if (op == kTK_LSHIFT || op == kTK_ARITLSHIFT) {
            int shiftVal;
            if (getConstIntValue(right, shiftVal)) {
                if (shiftVal == 0) {
                    // a << 0 -> a
                    XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                    if (replaceExpr(bin, newExpr)) {
                        // parent_node = bin_parent;
                        return;
                    }
                }
                // 检查是否是位宽的整数倍
                long width = getExprWidth(left);
                if (width > 0 && shiftVal >= width && (shiftVal % width == 0)) {
                    // a << (n的整数倍) -> 0
                    XCIntVal* newExpr = makeIntVal(0, loc);
                    if (replaceExpr(bin, newExpr)) {
                        // parent_node = bin_parent;
                        return;
                    }
                }
            }
        }
        
        // 右移 (>>): a >> 0 -> a
        // 如果 a 是 n 位，那么 a >> (n的整数倍) -> 0
        if (op == kTK_RSHIFT || op == kTK_ARITRSHIFT) {
            int shiftVal;
            if (getConstIntValue(right, shiftVal)) {
                if (shiftVal == 0) {
                    // a >> 0 -> a
                    XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                    if (replaceExpr(bin, newExpr)) {
                        // parent_node = bin_parent;
                        return;
                    }
                }
                // 检查是否是位宽的整数倍
                long width = getExprWidth(left);
                if (width > 0 && shiftVal >= width && (shiftVal % width == 0)) {
                    // a >> (n的整数倍) -> 0
                    XCIntVal* newExpr = makeIntVal(0, loc);
                    if (replaceExpr(bin, newExpr)) {
                        // parent_node = bin_parent;
                        return;
                    }
                }
            }
        }
        
        // ========== 算术运算符优化 ==========
        // 加法 (+): a + 0 -> a, 0 + a -> a
        if (op == kTK_PLUS) {
            if (isConstZero(left)) {
                // 0 + a -> a
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstZero(right)) {
                // a + 0 -> a
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 减法 (-): a - 0 -> a, a - a -> 0
        if (op == kTK_MIN) {
            if (isConstZero(right)) {
                // a - 0 -> a
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isSameExpr(left, right)) {
                // a - a -> 0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 乘法 (*): a * 0 -> 0, 0 * a -> 0, a * 1 -> a, 1 * a -> a
        if (op == kTK_MUL) {
            if (isConstZero(left) || isConstZero(right)) {
                // a * 0 -> 0, 0 * a -> 0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstOne(left)) {
                // 1 * a -> a
                XCExpr* newExpr = static_cast<XCExpr*>(right->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isConstOne(right)) {
                // a * 1 -> a
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 除法 (/): a / 1 -> a, a / a -> 1 (如果 a != 0)
        if (op == kTK_DIV) {
            if (isConstOne(right)) {
                // a / 1 -> a
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isSameExpr(left, right)) {
                // a / a -> 1 (假设 a != 0)
                XCIntVal* newExpr = makeIntVal(1, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 取模 (%): a % 1 -> a, a % a -> 0 (如果 a != 0)
        if (op == kTK_MODULUS) {
            if (isConstOne(right)) {
                // a % 1 -> a
                XCExpr* newExpr = static_cast<XCExpr*>(left->Copy());
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
            if (isSameExpr(left, right)) {
                // a % a -> 0 (假设 a != 0)
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // ========== 比较运算符优化 ==========
        // 等于 (==): a == a -> 1
        if (op == kTK_LOGEQ) {
            if (isSameExpr(left, right)) {
                // a == a -> 1
                XCIntVal* newExpr = makeIntVal(1, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }
        
        // 不等于 (!=): a != a -> 0
        if (op == kTK_LOGNEQ) {
            if (isSameExpr(left, right)) {
                // a != a -> 0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(bin, newExpr)) {
                    // parent_node = bin_parent;
                    return;
                }
            }
        }


        // 保存父节点（bin 的父节点），用于后续替换 bin 本身
        XCNode* bin_parent = parent_node;
        
        // 设置 parent_node = bin，用于遍历 bin 的子节点
        parent_node = bin;
        // 如果当前表达式无法直接优化，再遍历子表达式进行进一步优化
        // 先遍历左子表达式
        if (left) TraverseNode(left);
        
        // 更新左右操作数（可能在子表达式遍历后被修改）
        // left = bin->GetLeft();
        // right = bin->GetRight();
        // if (!left || !right) {
        //     parent_node = bin_parent;
        //     return;
        // }
        
        // 再次检查是否可以优化（子表达式可能已经被优化）
        // 这里可以再次应用优化规则，但为了简化，我们只检查一些简单的优化
        
        // 遍历右子表达式
        if (right) TraverseNode(right);
        
        // 恢复父节点（bin 的父节点），用于替换 bin 本身
        parent_node = bin_parent;
    }
    
    // 处理一元表达式 - 添加优化规则
    void VisitXCUnary(XCUnary* unary) override {
        if (!unary) return;
        
       
        
        XCExpr* arg = unary->GetArg();
        if (!arg) {
            // parent_node = saved_parent;
            return;
        }
        
        token_type op = unary->GetOperator();
        const xcu::sourcel::SourceL& loc = unary->GetLoc();
        
        // 先检查当前表达式是否可以优化（避免无用的遍历）
        // 如果可以优化，直接替换并返回，不需要遍历子表达式
        
        // ========== 逻辑非 (!) 优化 ==========
        // 逻辑非：!0 -> 1, !非零值 -> 0
        // 注意：逻辑非只对常量值进行优化，结果总是0或1
        if (op == kTK_LOGNOT) {
            // !0 -> 1（零值取逻辑非为真）
            if (isFalsy(arg)) {
                XCIntVal* newExpr = makeIntVal(1, loc);
                if (replaceExpr(unary, newExpr)) {
                    return;
                }
            }
            // !非零值 -> 0（任何非零值取逻辑非为假）
            // 注意：这里只对常量值进行优化，对于变量我们无法确定其值
            if (isTruthy(arg)) {
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(unary, newExpr)) {
                    return;
                }
            }
        }
        
        // ========== 按位取反 (~) 优化 ==========
        // 按位取反：~0 -> -1 (全1), ~(-1) -> 0
        // 注意：按位取反是对每一位进行取反操作，与逻辑非不同
        if (op == kTK_REDNOT) {
            // ~0 -> -1（全1，在二进制补码中-1表示全1）
            if (isConstZero(arg)) {
                XCIntVal* newExpr = makeIntVal(-1, loc);
                if (replaceExpr(unary, newExpr)) {
                    return;
                }
            }
            // ~(-1) -> 0（如果-1是全1，取反后为0）
            if (isConstAllOnes(arg)) {
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(unary, newExpr)) {
                    return;
                }
            }
        }
        
        // ========== 负号 (-) 优化 ==========
        // -0 -> 0
        if (op == kTK_MIN) {
            if (isConstZero(arg)) {
                // -0 -> 0
                XCIntVal* newExpr = makeIntVal(0, loc);
                if (replaceExpr(unary, newExpr)) {
                    // parent_node = saved_parent;
                    return;
                }
            }
        }
        
        // ========== 正号 (+) 优化 ==========
        // +a -> a (正号可以去掉)
        if (op == kTK_PLUS) {
            // +a -> a
            XCExpr* newExpr = static_cast<XCExpr*>(arg->Copy());
            if (replaceExpr(unary, newExpr)) {
                // parent_node = saved_parent;
                return;
            }
        }
        
        XCNode* saved_parent = parent_node;
        parent_node = unary;

        // 如果当前表达式无法直接优化，再遍历子表达式进行进一步优化
        if (arg) TraverseNode(arg);
        
        parent_node = saved_parent;
    }
    
    // 处理三元表达式 - 添加优化规则
    void VisitXCTernary(XCTernary* ternary) override {
        if (!ternary) return;
        
        
        
        XCExpr* cond = ternary->GetIfExpr();
        XCExpr* thenExpr = ternary->GetThenExpr();
        XCExpr* elseExpr = ternary->GetElseExpr();
        
        if (!cond || !thenExpr || !elseExpr) {
            // parent_node = saved_parent;
            return;
        }
        
        const xcu::sourcel::SourceL& loc = ternary->GetLoc();
        
        // 先检查当前表达式是否可以优化（避免无用的遍历）
        // 如果可以优化，直接替换并返回，不需要遍历子表达式
        
        // ========== 三目运算优化 ==========
        // 1 ? a : b -> a
        if (isTruthy(cond)) {
            // 条件为真，整个表达式替换为 thenExpr
            XCExpr* newExpr = static_cast<XCExpr*>(thenExpr->Copy());
            if (replaceExpr(ternary, newExpr)) {
                // parent_node = saved_parent;
                return;
            }
        }
        
        // 0 ? a : b -> b
        if (isFalsy(cond)) {
            // 条件为假，整个表达式替换为 elseExpr
            XCExpr* newExpr = static_cast<XCExpr*>(elseExpr->Copy());
            if (replaceExpr(ternary, newExpr)) {
                // parent_node = saved_parent;
                return;
            }
        }
        
        // a ? a : b -> a | b (如果a为真则a，否则b)
        // 注意：这里需要小心，因为a可能不是布尔值，但我们可以尝试优化
        // 如果 thenExpr 和 cond 相同，可以优化为 cond | elseExpr
        // 但为了安全，这里先不实现，因为可能改变语义
        
        // a ? b : a -> a & b (如果a为真则b，否则a)
        // 同样，为了安全，这里先不实现
        XCNode* saved_parent = parent_node;
        parent_node = ternary;
        // 如果当前表达式无法直接优化，再遍历子表达式进行进一步优化
        if (cond) TraverseNode(cond);
        if (thenExpr) TraverseNode(thenExpr);
        if (elseExpr) TraverseNode(elseExpr);
        
        parent_node = saved_parent;
    }
    
    // 处理连接表达式 - 遍历所有元素
    void VisitXCConcat(XCConcat* concat) override {
        if (!concat) return;
        
        // 保存父节点（concat 的父节点），用于后续替换 concat 本身
        XCNode* saved_parent = parent_node;
        
        // 设置 parent_node = concat，用于遍历 concat 的子元素
        parent_node = concat;
        
        // 遍历所有元素
        for (auto* elem : concat->GetElements()) {
            if (elem) {
                TraverseNode(elem);
            }
        }
        
        // 恢复父节点（concat 的父节点），用于替换 concat 本身
        parent_node = saved_parent;
    }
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
