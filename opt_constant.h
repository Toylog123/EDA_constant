#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"
#include "df_avail_exprs.h"
#include "df_live_vars.h"
#include "df_cfg_build.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_number.h"
#include "ast/node/xc_scope.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_builder.h"
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "util.h"

namespace df {
using namespace frontend::xcdb;
// using namespace df;

// ========== 2. 常量传播和折叠 ==========
// 基于RD流图和CFG的常量传播优化
// 
// 流程说明：
// 1. 对于每个基本块，按语句顺序处理：
//    a. 计算当前语句之前的RD状态（模拟OUT集合的增量计算）
//    b. 对于每个变量的使用点，检查其所有到达定义是否都是同一个常量值
//    c. 如果是，则在该使用点替换为常量
// 2. 关键点：
//    - 使用RD流图的IN/OUT集合来确定每个使用点的到达定义
//    - 控制流敏感：不同基本块入口处可能有不同的常量值
//    - 在同一基本块内，需要考虑语句顺序（后面的语句不能影响前面的使用）
//    - 对于数组索引，需要精确匹配（如h[0]和h[i]是不同的定义）
class ConstantOptimizer {
    public:
        static bool optimize(XCProcess* proc, 
                            CFG& cfg,
                            const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates,
                            const std::unordered_set<const void*>& globalVars) {
            bool changed = false;
            
            // 基于RD流图进行常量传播
            changed = propagateOnCFG(cfg, rdStates, globalVars) || changed;
            
            // 常量折叠（在常量传播后，可能产生新的常量表达式）
            if (auto* body = proc->GetStmt()) {
                changed = foldInBlock(body) || changed;
            }
            
            return changed;
        }
        
    private:
        // ============================================================
        // 基于RD流图和CFG的常量传播
        // ============================================================
        static bool propagateOnCFG(CFG& cfg,
                                   const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates,
                                   const std::unordered_set<const void*>& globalVars) {
            bool changed = false;
            
            // 遍历所有基本块
            for (auto& bb : cfg.blocks) {
                // 获取基本块入口的RD状态（IN集合）
                auto& rdState = rdStates.at(bb->id);
                std::unordered_set<Def, DefHash> currentRD = rdState.IN;
                
                // 按顺序处理基本块中的每个语句
                for (auto& sref : bb->stmts) {
                    if (!dynamic_cast<XCStmt*>(sref.stmt)) {
                        continue;
                    }
                    
                    XCStmt* stmt = sref.stmt->AsStmt();
                    if (!stmt) continue;
                    
                    // 在语句的所有使用点进行常量传播
                    // 使用当前RD状态（即该语句入口处的到达定义）
                    if (propagateInStmtWithRD(stmt, currentRD, globalVars)) {
                        // std::cout<<"propagateInStmtWithRD::::"<<stmt->GetPrettyPrintedString()<<std::endl;
                        changed = true;
                    }
                    
                    // 更新当前RD状态：模拟OUT = GEN ∪ (IN - KILL)
                    // 这里简化处理：直接使用RD求解器计算的结果
                    // 在实际实现中，可以增量计算，但为了简化，我们重新计算
                    updateRDForStmt(stmt, currentRD);
                }
            }
            
            return changed;
        }
        
        // 在语句中使用RD状态进行常量传播
        static bool propagateInStmtWithRD(XCStmt* stmt,
                                          const std::unordered_set<Def, DefHash>& rdState,
                                          const std::unordered_set<const void*>& globalVars) {
            if (!stmt) return false;
            bool changed = false;
            
            // 处理右值表达式（使用点）
            if (auto* right = getRightExpr(stmt)) {
                // 如果整个右值表达式是变量引用，需要特殊处理
                if (auto* ref = dynamic_cast<XCRefExpr*>(right)) {
                    if (auto* tgt = ref->GetTarget()) {
                        // 检查是否是全局变量，全局变量不能被替换为常量
                        if (isGlobalVariable(tgt, globalVars)) {
                            // 全局变量可能随时被其他process改变，不能进行常量传播
                        } else {
                            XCLiteral* constVal = findConstantValue(tgt, rdState);
                            if (constVal) {
                                // 替换整个右值表达式
                                auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
                                    ba->SetRight(newLit);
                                    changed = true;
                                } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
                                    nba->SetRight(newLit);
                                    changed = true;
                                } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
                                    ca->SetRight(newLit);
                                    changed = true;
                                }
                                // else if(auto* fo = dynamic_cast<XCForce*>(stmt)) {
                                //     fo->SetRight(newLit);
                                //     changed = true;
                                // }
                            }
                        }
                    }
                } else {
                    // 递归处理复杂表达式
                    if (propagateInExprWithRD(right, rdState, globalVars, stmt)) {
                        changed = true;
                    }
                }
            }
            
            // 处理左值表达式中的索引变量（如h[i]中的i）
            if (auto* left = getLeftExpr(stmt)) {
                if (propagateInExprWithRD(left, rdState, globalVars, stmt)) {
                    changed = true;
                }
            }
            
            // 处理其他语句类型（如if条件、while条件等）
            if (auto* ifelse = dynamic_cast<XCIfElse*>(stmt)) {
                if (auto* cond = ifelse->GetIfExpr()) {
                    if (auto* ref = dynamic_cast<XCRefExpr*>(cond)) {
                        if (auto* tgt = ref->GetTarget()) {
                            // 检查是否是全局变量，全局变量不能被替换为常量
                            if (isGlobalVariable(tgt, globalVars)) {
                                // 全局变量可能随时被其他process改变，不能进行常量传播
                            } else {
                                XCLiteral* constVal = findConstantValue(tgt, rdState);
                                if (constVal) {
                                    auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                    ifelse->SetIfExpr(newLit);
                                    changed = true;
                                }
                            }
                        }
                    } else {
                        if (propagateInExprWithRD(cond, rdState, globalVars, stmt)) {
                            changed = true;
                        }
                    }
                }
            } else if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
                if (auto* cond = wh->GetCondition()) {
                    if (auto* ref = dynamic_cast<XCRefExpr*>(cond)) {
                        if (auto* tgt = ref->GetTarget()) {
                            // 检查是否是全局变量，全局变量不能被替换为常量
                            if (isGlobalVariable(tgt, globalVars)) {
                                // 全局变量可能随时被其他process改变，不能进行常量传播
                            } else {
                                XCLiteral* constVal = findConstantValue(tgt, rdState);
                                if (constVal) {
                                    auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                    wh->SetCondition(newLit);
                                    changed = true;
                                }
                            }
                        }
                    } else {
                        if (propagateInExprWithRD(cond, rdState, globalVars, stmt)) {
                            changed = true;
                        }
                    }
                }
            }
            
            return changed;
        }
        
        // 辅助函数：计算常量表达式的值
        // 输入：表达式、RD状态、全局变量集合
        // 输出：如果表达式是常量，返回其整数值；否则返回 nullptr
        static long long* evaluateConstantExpr(XCExpr* expr,
                                               const std::unordered_set<Def, DefHash>& rdState,
                                               const std::unordered_set<const void*>& globalVars) {
            if (!expr) return nullptr;
            
            // 如果表达式本身就是常量表达式，直接获取值
            if (expr->IsConstExpr(nullptr)) {
                if (auto* lit = expr->ConstVal(0, nullptr)) {
                    // 尝试获取整数值
                    if (auto* radixVal = dynamic_cast<XCRadixVal*>(lit)) {
                        long long value = radixVal->GetIntValue();
                        return new long long(value);
                    } else {
                        // 尝试从其他类型的字面量获取值
                        // 可能需要解析字符串
                        XCString numStr = lit->GetPrettyPrintedString();
                        try {
                            long long value = std::stoll(numStr.c_str(), nullptr, 10);
                            return new long long(value);
                        } catch (...) {
                            return nullptr;
                        }
                    }
                }
            }
            
            // 如果是二元表达式（如 2+3, 4*2）
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                long long* leftVal = evaluateConstantExpr(bin->GetLeft(), rdState, globalVars);
                long long* rightVal = evaluateConstantExpr(bin->GetRight(), rdState, globalVars);
                
                if (leftVal && rightVal) {
                    long long result = 0;
                    token_type op = bin->GetOperator();
                    
                    // 根据操作符计算
                    // 注意：操作符常量名称可能需要根据实际定义调整
                    if (op == kTK_PLUS) {
                        result = *leftVal + *rightVal;
                    } else if (op == kTK_MUL) {
                        result = *leftVal * *rightVal;
                    } else if (op == kTK_DIV) {
                        if (*rightVal != 0) {
                            result = *leftVal / *rightVal;
                        } else {
                            delete leftVal;
                            delete rightVal;
                            return nullptr;
                        }
                    } else if (op == kTK_MODULUS) {
                        if (*rightVal != 0) {
                            result = *leftVal % *rightVal;
                        } else {
                            delete leftVal;
                            delete rightVal;
                            return nullptr;
                        }
                    } else if (op == kTK_LSHIFT) {
                        result = *leftVal << *rightVal;
                    } else if (op == kTK_RSHIFT) {
                        result = *leftVal >> *rightVal;
                    } else if (op == kTK_AND) {
                        result = *leftVal & *rightVal;
                    } else if (op == kTK_OR) {
                        result = *leftVal | *rightVal;
                    } else if (op == kTK_XOR) {
                        result = *leftVal ^ *rightVal;
                    } else {
                        // 对于减法，尝试常见的减法操作符名称
                        // 可能是 kTK_MINUS, kTK_SUB, kTK_SUBTRACT 等
                        // 这里使用字符串比较作为备选方案
                        XCString opStr = bin->GetPrettyPrintedString();
                        std::string opStrStd = opStr.c_str();
                        if (opStrStd.find('-') != std::string::npos && opStrStd.find("+") == std::string::npos) {
                            result = *leftVal - *rightVal;
                        } else {
                            delete leftVal;
                            delete rightVal;
                            return nullptr;
                        }
                    }
                    
                    delete leftVal;
                    delete rightVal;
                    return new long long(result);
                } else {
                    if (leftVal) delete leftVal;
                    if (rightVal) delete rightVal;
                }
            }
            
            // 如果是变量引用，尝试从 RD 状态中查找常量值
            if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
                if (auto* tgt = ref->GetTarget()) {
                    if (!isGlobalVariable(tgt, globalVars)) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            // 尝试获取整数值
                            if (auto* radixVal = dynamic_cast<XCRadixVal*>(constVal)) {
                                long long value = radixVal->GetIntValue();
                                return new long long(value);
                            }
                        }
                    }
                }
            }
            
            return nullptr;
        }
        
        // 在表达式中使用RD状态进行常量传播
        static bool propagateInExprWithRD(XCExpr* expr,
                                          const std::unordered_set<Def, DefHash>& rdState,
                                          const std::unordered_set<const void*>& globalVars,
                                          XCNode* parent = nullptr) {
            if (!expr) return false;
            bool changed = false;
            // std::cout<<"propagateInExprWithRD::::"<<expr->GetPrettyPrintedString()<<std::endl;

            // 处理变量引用：检查是否所有到达定义都是同一个常量
            if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
                if (auto* tgt = ref->GetTarget()) {
                    // 检查是否是全局变量，全局变量不能被替换为常量
                    if (isGlobalVariable(tgt, globalVars)) {
                        // 全局变量可能随时被其他process改变，不能进行常量传播
                        return false;
                    }
                    XCLiteral* constVal = findConstantValue(tgt, rdState);
                    if (constVal) {
                        // 替换为常量（需要在父节点中替换）
                        // 这里标记需要替换，实际替换由调用者处理
                        return true; // 表示找到了可传播的常量
                    }
                }
            }
            
            // 递归处理子表达式
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                if (propagateInExprWithRD(bin->GetLeft(), rdState, globalVars, expr)) {
                    // 替换左操作数
                    if (auto* leftRef = dynamic_cast<XCRefExpr*>(bin->GetLeft())) {
                        if (auto* tgt = leftRef->GetTarget()) {
                            // 检查是否是全局变量
                            if (!isGlobalVariable(tgt, globalVars)) {
                                XCLiteral* constVal = findConstantValue(tgt, rdState);
                                if (constVal) {
                                    auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                    bin->SetLeft(newLit, true);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
                if (propagateInExprWithRD(bin->GetRight(), rdState, globalVars, expr)) {
                    // 替换右操作数
                    if (auto* rightRef = dynamic_cast<XCRefExpr*>(bin->GetRight())) {
                        if (auto* tgt = rightRef->GetTarget()) {
                            // 检查是否是全局变量
                            if (!isGlobalVariable(tgt, globalVars)) {
                                XCLiteral* constVal = findConstantValue(tgt, rdState);
                                if (constVal) {
                                    auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                    bin->SetRight(newLit, true);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
                
                // 在替换操作数后，检查整个表达式是否变成了常量表达式（如 2+3, 4*2）
                // 如果是，计算其值并在父节点中替换
                if (parent && bin->IsConstExpr(nullptr)) {
                    long long* constValue = evaluateConstantExpr(bin, rdState, globalVars);
                    if (constValue) {
                        // 获取表达式的类型和位宽
                        auto exprTypeInfo = bin->GetExprTypeInfo(nullptr);
                        if (exprTypeInfo) {
                            XCType* exprType = exprTypeInfo.get();
                            if (exprType) {
                                int bitWidth = getTypeBitWidth(exprType);
                                
                                // 如果无法从类型获取位宽，尝试使用默认值或从表达式推断
                                if (bitWidth == 0) {
                                    // 对于常量表达式，如果无法获取位宽，使用 32 位作为默认值
                                    // 或者尝试从操作数的类型推断
                                    bitWidth = 32; // 默认位宽
                                }
                                
                                // 创建指定位数的 XCRadixVal 对象
                                if (bitWidth > 0) {
                                    xcu::sourcel::SourceL loc = bin->GetLoc();
                                    XCExpr* newLit = createRadixValWithWidth(*constValue, bitWidth, loc);
                                    
                                    if (newLit && parent) {
                                        // 在父节点中替换整个表达式
                                        if (auto* parentExpr = dynamic_cast<XCExpr*>(parent)) {
                                            if (parentExpr->ReplaceExpr(bin, newLit, false)) {
                                                changed = true;
                                            }
                                        } else if (auto* parentStmt = dynamic_cast<XCStmt*>(parent)) {
                                            // 如果是语句，可能需要特殊处理
                                            if (auto* ba = dynamic_cast<XCBlockingAssign*>(parentStmt)) {
                                                if (ba->GetRight() == bin) {
                                                    ba->SetRight(newLit);
                                                    changed = true;
                                                }
                                            } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(parentStmt)) {
                                                if (nba->GetRight() == bin) {
                                                    nba->SetRight(newLit);
                                                    changed = true;
                                                }
                                            } else if (auto* ca = dynamic_cast<XCAssign*>(parentStmt)) {
                                                if (ca->GetRight() == bin) {
                                                    ca->SetRight(newLit);
                                                    changed = true;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        
                        delete constValue;
                    }
                }
            } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
                if (propagateInExprWithRD(unary->GetArg(), rdState, globalVars, expr)) {
                    if (auto* argRef = dynamic_cast<XCRefExpr*>(unary->GetArg())) {
                        if (auto* tgt = argRef->GetTarget()) {
                            // 检查是否是全局变量
                            if (!isGlobalVariable(tgt, globalVars)) {
                                XCLiteral* constVal = findConstantValue(tgt, rdState);
                                if (constVal) {
                                    auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                                    unary->SetArg(newLit);
                                    changed = true;
                                }
                            }
                        }
                    }
                }
            }else if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
                // 处理索引表达式：递归处理索引部分
                const auto& indexes = indexed->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        if (propagateInExprWithRD(indexExpr, rdState, globalVars, expr)) {
                            changed = true;
                        }
                    }
                }
                // 处理前缀
                // if (auto* prefix = indexed->GetPrefix()) {
                //     if (propagateInExprWithRD(prefix, rdState, globalVars, expr)) {
                //         changed = true;
                //     }
                // }
            } 
            else if (auto* ternary = dynamic_cast<XCTernary*>(expr)) {
                if (propagateInExprWithRD(ternary->GetIfExpr(), rdState, globalVars, expr)) changed = true;
                if (propagateInExprWithRD(ternary->GetThenExpr(), rdState, globalVars, expr)) changed = true;
                if (propagateInExprWithRD(ternary->GetElseExpr(), rdState, globalVars, expr)) changed = true;
            } else if (auto* concat = dynamic_cast<XCConcat*>(expr)) {
                // 处理连接表达式：递归处理每个元素
                for (auto* e : concat->GetElements()) {
                    if (!e) continue;
                    if (propagateInExprWithRD(e, rdState, globalVars, expr)) {
                        // 如果元素是常量表达式，先计算其值
                        long long* constValue = evaluateConstantExpr(e, rdState, globalVars);
                        
                        if (constValue) {
                            // 获取原始元素的类型和位宽
                            auto elemTypeInfo = e->GetExprTypeInfo(nullptr);
                            
                            if (elemTypeInfo) {
                                XCType* elemType = elemTypeInfo.get();
                                if (elemType) {
                                    // 获取位宽
                                    int bitWidth = getTypeBitWidth(elemType);
                                    
                                    // 如果无法从类型获取位宽，尝试从表达式本身获取
                                    if (bitWidth == 0) {
                                        auto exprTypeInfo = e->GetExprTypeInfo(nullptr);
                                        if (exprTypeInfo) {
                                            bitWidth = getTypeBitWidth(exprTypeInfo.get());
                                        }
                                    }
                                    
                                    // 如果获取到位宽，创建指定位数的 XCRadixVal 对象
                                    if (bitWidth > 0) {
                                        xcu::sourcel::SourceL loc = e->GetLoc();
                                        XCExpr* newLit = createRadixValWithWidth(*constValue, bitWidth, loc);
                                        
                                        if (newLit) {
                                            concat->ReplaceExpr(e, newLit);
                                            changed = true;
                                        }
                                    }
                                }
                            }
                            
                            delete constValue;
                        } else {
                            // 如果不是常量表达式，尝试变量引用替换
                            if (auto* elemRef = dynamic_cast<XCRefExpr*>(e)) {
                                if (auto* tgt = elemRef->GetTarget()) {
                                    // 检查是否是全局变量
                                    if (!isGlobalVariable(tgt, globalVars)) {
                                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                                        if (constVal) {
                                            // 获取原始元素的类型和位宽
                                            auto elemTypeInfo = e->GetExprTypeInfo(nullptr);
                                            
                                            if (elemTypeInfo) {
                                                XCType* elemType = elemTypeInfo.get();
                                                if (elemType) {
                                                    // 获取位宽
                                                    int bitWidth = getTypeBitWidth(elemType);
                                                    
                                                    // 如果无法从类型获取位宽，尝试从表达式本身获取
                                                    if (bitWidth == 0) {
                                                        auto exprTypeInfo = e->GetExprTypeInfo(nullptr);
                                                        if (exprTypeInfo) {
                                                            bitWidth = getTypeBitWidth(exprTypeInfo.get());
                                                        }
                                                    }
                                                    
                                                    // 如果获取到位宽，创建指定位数的 XCRadixVal 对象
                                                    if (bitWidth > 0) {
                                                        // 获取常量值的整数值
                                                        long long value = 0;
                                                        if (auto* radixVal = dynamic_cast<XCRadixVal*>(constVal)) {
                                                            value = radixVal->GetIntValue();
                                                        } else {
                                                            // 尝试从其他类型的常量获取值
                                                            XCString constValStr = constVal->GetPrettyPrintedString();
                                                            try {
                                                                value = std::stoll(constValStr.c_str(), nullptr, 10);
                                                            } catch (...) {
                                                                value = 0;
                                                            }
                                                        }
                                                        
                                                        xcu::sourcel::SourceL loc = e->GetLoc();
                                                        XCExpr* newLit = createRadixValWithWidth(value, bitWidth, loc);
                                                        
                                                        if (newLit) {
                                                            concat->ReplaceExpr(e, newLit);
                                                            changed = true;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            return changed;
        }
        
        // 在RD状态中查找变量的常量值
        
        // 辅助函数：获取类型的位宽
        static int getTypeBitWidth(XCType* type) {
            if (!type) return 0;
            
            // 尝试从不同类型获取位宽
            if (auto* builtInType = dynamic_cast<XCBuiltInType*>(type)) {
                // 对于内置类型，从类型字符串中解析位宽
                XCString typeStr = type->GetPrettyPrintedString();
                std::string typeStrStd = typeStr.c_str();
                
                // 尝试解析位宽（例如 "reg [7:0]" -> 8, "wire [15:0]" -> 16）
                // 查找 [MSB:LSB] 模式
                size_t bracketStart = typeStrStd.find('[');
                if (bracketStart != std::string::npos) {
                    size_t colonPos = typeStrStd.find(':', bracketStart);
                    size_t bracketEnd = typeStrStd.find(']', bracketStart);
                    
                    if (colonPos != std::string::npos && bracketEnd != std::string::npos) {
                        try {
                            int msb = std::stoi(typeStrStd.substr(bracketStart + 1, colonPos - bracketStart - 1));
                            int lsb = std::stoi(typeStrStd.substr(colonPos + 1, bracketEnd - colonPos - 1));
                            // 计算位宽：MSB >= LSB 时，位宽 = MSB - LSB + 1
                            if (msb >= lsb) {
                                return msb - lsb + 1;
                            } else {
                                // MSB < LSB 的情况（降序范围）
                                return lsb - msb + 1;
                            }
                        } catch (...) {
                            // 解析失败，继续尝试其他方法
                        }
                    }
                }
                
                // 如果没有范围，可能是单比特类型，返回 1
                // 或者尝试其他方法获取位宽
            } else if (auto* packedArrayType = dynamic_cast<XCPackedArrayType*>(type)) {
                // 对于 packed 数组类型，计算总位宽
                // 需要获取所有维度的范围并计算乘积
                // 简化实现：尝试从类型字符串中解析
                XCString typeStr = type->GetPrettyPrintedString();
                std::string typeStrStd = typeStr.c_str();
                
                // 尝试解析所有维度并计算总位宽
                // 例如 "[7:0][3:0]" -> 8 * 4 = 32
                int totalWidth = 1;
                size_t pos = 0;
                while ((pos = typeStrStd.find('[', pos)) != std::string::npos) {
                    size_t colonPos = typeStrStd.find(':', pos);
                    size_t bracketEnd = typeStrStd.find(']', pos);
                    
                    if (colonPos != std::string::npos && bracketEnd != std::string::npos) {
                        try {
                            int msb = std::stoi(typeStrStd.substr(pos + 1, colonPos - pos - 1));
                            int lsb = std::stoi(typeStrStd.substr(colonPos + 1, bracketEnd - colonPos - 1));
                            int dimWidth = (msb >= lsb) ? (msb - lsb + 1) : (lsb - msb + 1);
                            totalWidth *= dimWidth;
                            pos = bracketEnd + 1;
                        } catch (...) {
                            break;
                        }
                    } else {
                        break;
                    }
                }
                
                if (totalWidth > 1) {
                    return totalWidth;
                }
            }
            
            return 0; // 如果无法获取，返回 0
        }
        
        // 辅助函数：将数值字符串转换为指定位宽的二进制字符串
        // 输入：数值字符串（可能是十进制、十六进制等）和位宽
        // 输出：二进制字符串（例如 "8'b00000101"）
        static std::string convertToBinary(const XCString& valueStr, int bitWidth) {
            if (bitWidth <= 0) return "";
            
            // 解析数值字符串
            // 可能的形式：十进制 "5", "10", 十六进制 "5'hA", "8'hFF", 二进制 "4'b1010" 等
            std::string valStr = valueStr.c_str();
            long long value = 0;
            
            // 尝试解析数值
            // 如果是十六进制（以 'h 或 'H 开头）
            size_t hPos = valStr.find("'h");
            if (hPos == std::string::npos) hPos = valStr.find("'H");
            if (hPos != std::string::npos) {
                std::string hexPart = valStr.substr(hPos + 2);
                value = std::stoll(hexPart, nullptr, 16);
            }
            // 如果是二进制（以 'b 或 'B 开头）
            else {
                size_t bPos = valStr.find("'b");
                if (bPos == std::string::npos) bPos = valStr.find("'B");
                if (bPos != std::string::npos) {
                    std::string binPart = valStr.substr(bPos + 2);
                    value = std::stoll(binPart, nullptr, 2);
                }
                // 否则假设是十进制
                else {
                    // 移除可能的空格和前缀
                    std::string cleanStr = valStr;
                    // 移除可能的符号
                    if (!cleanStr.empty() && (cleanStr[0] == '+' || cleanStr[0] == '-')) {
                        cleanStr = cleanStr.substr(1);
                    }
                    // 尝试解析为十进制
                    try {
                        value = std::stoll(cleanStr, nullptr, 10);
                    } catch (...) {
                        // 如果解析失败，返回空字符串
                        return "";
                    }
                }
            }
            
            // 将数值转换为指定位宽的二进制字符串
            std::string binaryStr = std::to_string(bitWidth) + "'b";
            
            // 处理负数（使用补码）
            if (value < 0) {
                // 计算补码
                unsigned long long mask = (1ULL << bitWidth) - 1;
                value = (value & mask);
            }
            
            // 转换为二进制字符串
            for (int i = bitWidth - 1; i >= 0; i--) {
                binaryStr += ((value >> i) & 1) ? '1' : '0';
            }
            
            return binaryStr;
        }
        
        // 辅助函数：创建指定位数的 XCRadixVal 对象
        // 输入：整数值、位宽、位置信息
        // 输出：XCExpr* 指向新创建的 XCRadixVal 常量
        static XCExpr* createRadixValWithWidth(long long value, int bitWidth, 
                                               xcu::sourcel::SourceL loc) {
            if (bitWidth <= 0) return nullptr;
            
            // 处理负数（使用补码）
            unsigned long long unsignedValue = value;
            if (value < 0) {
                // 计算指定位宽的补码
                unsigned long long mask = (1ULL << bitWidth) - 1;
                unsignedValue = (static_cast<unsigned long long>(value) & mask);
            } else {
                // 确保值在指定位宽范围内
                unsigned long long maxValue = (1ULL << bitWidth) - 1;
                if (unsignedValue > maxValue) {
                    unsignedValue = unsignedValue & maxValue;
                }
            }
            
            // 构建二进制字符串格式：例如 "8'b00000101"
            std::string binaryStr = std::to_string(bitWidth) + "'b";
            
            // 转换为二进制字符串
            for (int i = bitWidth - 1; i >= 0; i--) {
                binaryStr += ((unsignedValue >> i) & 1) ? '1' : '0';
            }
            
            // 使用 MakeRadixVal 创建 XCRadixVal 对象
            // MakeRadixVal 接受 XCString 参数
            XCString binaryStrXC(binaryStr.c_str());
            XCRadixVal* radixVal = MakeRadixVal(binaryStrXC, loc);
            
            if (radixVal) {
                return static_cast<XCExpr*>(radixVal);
            }
            
            return nullptr;
        }
        
        // 在RD状态中查找变量的常量值
        // 如果该变量的所有到达定义都是同一个常量值，则返回该常量；否则返回nullptr
        static XCLiteral* findConstantValue(const void* var,
                                           const std::unordered_set<Def, DefHash>& rdState) {
            XCLiteral* foundConst = nullptr;
            int constDefCount = 0;
            int totalDefCount = 0;
            
            // 收集该变量的所有到达定义
            for (const auto& def : rdState) {
                if (def.var == var) {
                    totalDefCount++;
                    // 检查该定义是否为常量
                    if (auto* stmt = const_cast<XCStmt*>(def.site)) {
                        if (auto* right = getRightExpr(stmt)) {
                            if (right->IsConstExpr(nullptr)) {
                                if (auto* lit = right->ConstVal(0, nullptr)) {
                                    // 检查是否所有常量定义都是同一个值
                                    if (!foundConst) {
                                        foundConst = lit;
                                        
                                        // std::cout<<"right: "<<right->GetXCClassName()<<":"<<right->GetPrettyPrintedString()<<std::endl;
                                        // std::cout<<"foundConst: "<<foundConst->GetXCClassName()<<":"<<foundConst->GetPrettyPrintedString()<<std::endl;
                                        constDefCount++;
                                    } else {
                                        // 检查值是否相同（简化：比较字符串表示）
                                        XCString foundStr = foundConst->GetPrettyPrintedString();
                                        XCString litStr = lit->GetPrettyPrintedString();
                                        if (foundStr == litStr) {
                                            constDefCount++;
                                        } else {
                                            // 有不同的常量值，不能传播
                                            return nullptr;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            // 只有当所有到达定义都是同一个常量值时，才返回该常量
            if (totalDefCount > 0 && totalDefCount == constDefCount && foundConst) {
                // std::cout << "rdState for var @" << var << ":" << std::endl;
                // for (const auto& def : rdState) {
                    
                //     std::cout << "  ";
                //     def.dump(std::cout);
                //     std::cout << std::endl;
                    
                // }
                return foundConst;
            }
            
            return nullptr;
        }
        
        // 更新RD状态：模拟语句执行后的OUT集合
        // 简化实现：直接使用GEN和KILL的概念
        static void updateRDForStmt(XCStmt* stmt,
                                    std::unordered_set<Def, DefHash>& currentRD) {
            if (!stmt) return;
            
            // 获取该语句定义的所有变量
            if (auto* left = getLeftExpr(stmt)) {
                if (auto* defVar = pickDefinedVar(left)) {
                    // KILL：删除所有对该变量的旧定义
                    for (auto it = currentRD.begin(); it != currentRD.end(); ) {
                        if (it->var == defVar) {
                            it = currentRD.erase(it);
                        } else {
                            ++it;
                        }
                    }
                    
                    // GEN：添加新定义
                    Def newDef{defVar, stmt};
                    currentRD.insert(newDef);
                }
            }
        }
        
        static void propagateInStmt(XCStmt* stmt,
                                   const std::unordered_map<const void*, XCLiteral*>& constMap) {
            if (!stmt) return;
            
            if (auto* right = getRightExpr(stmt)) {
                propagateInExpr(right, constMap);
            }
            if (auto* left = getLeftExpr(stmt)) {
                propagateInExpr(left, constMap);
            }
        }
        
        static void propagateInExpr(XCExpr* expr,
                                   const std::unordered_map<const void*, XCLiteral*>& constMap) {
            if (!expr) return;
            
            // 简化：在语句级别进行替换，而不是在表达式级别
            // 递归处理
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                propagateInExpr(bin->GetLeft(), constMap);
                propagateInExpr(bin->GetRight(), constMap);
                // 检查是否可以替换整个表达式
                if (auto* leftRef = dynamic_cast<XCRefExpr*>(bin->GetLeft())) {
                    if (auto* tgt = leftRef->GetTarget()) {
                        if (auto it = constMap.find(tgt); it != constMap.end()) {
                            auto* newLit = static_cast<XCExpr*>(it->second->Copy());
                            bin->SetLeft(newLit, true);
                        }
                    }
                }
                if (auto* rightRef = dynamic_cast<XCRefExpr*>(bin->GetRight())) {
                    if (auto* tgt = rightRef->GetTarget()) {
                        if (auto it = constMap.find(tgt); it != constMap.end()) {
                            auto* newLit = static_cast<XCExpr*>(it->second->Copy());
                            bin->SetRight(newLit, true);
                        }
                    }
                }
            } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
                propagateInExpr(unary->GetArg(), constMap);
                if (auto* argRef = dynamic_cast<XCRefExpr*>(unary->GetArg())) {
                    if (auto* tgt = argRef->GetTarget()) {
                        if (auto it = constMap.find(tgt); it != constMap.end()) {
                            auto* newLit = static_cast<XCExpr*>(it->second->Copy());
                            unary->SetArg(newLit);
                        }
                    }
                }
            } else if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
                if (auto* tgt = ref->GetTarget()) {
                    if (auto it = constMap.find(tgt); it != constMap.end()) {
                        // 需要在父节点中替换，这里暂时标记
                    }
                }
            }
        }
        
        static bool foldInBlock(XCStmt* block) {
            if (!block) return false;
            bool changed = false;
            
            if (auto* be = dynamic_cast<XCBeginEnd*>(block)) {
                for (auto* stmt : be->GetStmts()) {
                    changed = foldInStmt(stmt) || changed;
                    changed = foldInBlock(stmt) || changed;
                }
            } else if (auto* ifelse = dynamic_cast<XCIfElse*>(block)) {
                changed = foldInExpr(ifelse->GetIfExpr(), block) || changed;
                changed = foldInBlock(ifelse->GetThenStmt()) || changed;
                if (ifelse->GetElseStmt()) changed = foldInBlock(ifelse->GetElseStmt()) || changed;
            } else if (auto* wh = dynamic_cast<XCWhile*>(block)) {
                changed = foldInExpr(wh->GetCondition(), block) || changed;
                changed = foldInBlock(wh->GetBody()) || changed;
            }
            
            return changed;
        }
        
        static bool foldInStmt(XCStmt* stmt) {
            if (!stmt) return false;
            bool changed = false;
            
            if (auto* right = getRightExpr(stmt)) {
                changed = foldInExpr(right, stmt) || changed;
            }
            
            return changed;
        }
        
        // 辅助函数：获取常量的位宽
        static int getConstBitWidth(XCExpr* expr) {
            if (!expr) return 0;
            
            // 如果表达式是常量，尝试获取其位宽
            if (expr->IsConstExpr(nullptr)) {
                if (auto* lit = expr->ConstVal(0, nullptr)) {
                    // 如果是 XCRadixVal，尝试从字符串中解析位宽
                    if (auto* radixVal = dynamic_cast<XCRadixVal*>(lit)) {
                        XCString litStr = radixVal->GetPrettyPrintedString();
                        std::string litStrStd = litStr.c_str();
                        
                        // 解析格式：例如 "8'b00000101" -> 8
                        size_t quotePos = litStrStd.find("'");
                        if (quotePos != std::string::npos) {
                            try {
                                int width = std::stoi(litStrStd.substr(0, quotePos));
                                return width;
                            } catch (...) {
                                // 解析失败
                            }
                        }
                    }
                }
            }
            
            // 尝试从类型信息获取位宽
            auto typeInfo = expr->GetExprTypeInfo(nullptr);
            if (typeInfo) {
                return getTypeBitWidth(typeInfo.get());
            }
            
            return 0;
        }
        
        // 辅助函数：将值扩展到指定位宽（无符号扩展）
        static unsigned long long extendToWidth(long long value, int targetWidth) {
            if (targetWidth <= 0) return 0;
            
            // 无符号扩展：使用掩码截断到指定位宽
            unsigned long long mask = (1ULL << targetWidth) - 1;
            unsigned long long unsignedValue = static_cast<unsigned long long>(value);
            
            // 如果值是负数，使用补码
            if (value < 0) {
                unsignedValue = (unsignedValue & mask);
            } else {
                // 正数，直接截断到指定位宽
                unsignedValue = (unsignedValue & mask);
            }
            
            return unsignedValue;
        }
        
        // 辅助函数：计算常量表达式的值和结果位宽（不需要 RD 状态，只检查表达式本身是否是常量）
        // 用于常量折叠阶段，此时变量已经被替换为常量
        // 返回：pair<值, 位宽>，如果无法计算则返回 nullptr
        static std::pair<long long, int>* evaluateConstExprSimpleWithWidth(XCExpr* expr) {
            if (!expr) return nullptr;
            
            // 如果表达式本身就是常量表达式，直接获取值和位宽
            if (expr->IsConstExpr(nullptr)) {
                if (auto* lit = expr->ConstVal(0, nullptr)) {
                    long long value = 0;
                    int bitWidth = 0;
                    
                    // 尝试获取整数值和位宽
                    if (auto* radixVal = dynamic_cast<XCRadixVal*>(lit)) {
                        value = radixVal->GetIntValue();
                        bitWidth = getConstBitWidth(expr);
                    } else {
                        // 尝试从其他类型的字面量获取值
                        XCString numStr = lit->GetPrettyPrintedString();
                        try {
                            value = std::stoll(numStr.c_str(), nullptr, 10);
                            bitWidth = getConstBitWidth(expr);
                        } catch (...) {
                            return nullptr;
                        }
                    }
                    
                    // 如果无法获取位宽，使用默认值
                    if (bitWidth == 0) {
                        bitWidth = 32; // 默认位宽
                    }
                    
                    return new std::pair<long long, int>(value, bitWidth);
                }
            }
            
            // 如果是二元表达式（如 2+3, 4*2），检查两个操作数是否都是常量
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                auto* leftInfo = evaluateConstExprSimpleWithWidth(bin->GetLeft());
                auto* rightInfo = evaluateConstExprSimpleWithWidth(bin->GetRight());
                
                if (leftInfo && rightInfo) {
                    long long leftVal = leftInfo->first;
                    int leftWidth = leftInfo->second;
                    long long rightVal = rightInfo->first;
                    int rightWidth = rightInfo->second;
                    
                    // 确定结果位宽：通常是两个操作数中较大的位宽
                    // 对于某些运算（如乘法），结果位宽可能是 leftWidth + rightWidth
                    int resultWidth = std::max(leftWidth, rightWidth);
                    token_type op = bin->GetOperator();
                    
                    // 对于乘法，结果位宽是两个操作数位宽之和
                    if (op == kTK_MUL) {
                        resultWidth = leftWidth + rightWidth;
                    }
                    
                    // 对于按位运算，需要将较小的操作数扩展到较大的位宽
                    unsigned long long leftExtended = extendToWidth(leftVal, resultWidth);
                    unsigned long long rightExtended = extendToWidth(rightVal, resultWidth);
                    
                    long long result = 0;
                    
                    // 根据操作符计算
                    if (op == kTK_PLUS) {
                        result = static_cast<long long>(leftExtended + rightExtended);
                    } else if (op == kTK_MUL) {
                        result = static_cast<long long>(leftExtended * rightExtended);
                    } else if (op == kTK_DIV) {
                        if (rightExtended != 0) {
                            result = static_cast<long long>(leftExtended / rightExtended);
                        } else {
                            delete leftInfo;
                            delete rightInfo;
                            return nullptr;
                        }
                    } else if (op == kTK_MODULUS) {
                        if (rightExtended != 0) {
                            result = static_cast<long long>(leftExtended % rightExtended);
                        } else {
                            delete leftInfo;
                            delete rightInfo;
                            return nullptr;
                        }
                    } else if (op == kTK_LSHIFT) {
                        result = static_cast<long long>(leftExtended << rightExtended);
                        // 左移后，结果位宽可能需要增加
                        resultWidth = leftWidth + (1 << rightWidth); // 简化处理
                        if (resultWidth > 64) resultWidth = 64; // 限制最大位宽
                    } else if (op == kTK_RSHIFT) {
                        result = static_cast<long long>(leftExtended >> rightExtended);
                    } else if (op == kTK_AND) {
                        // 按位与：将两个操作数扩展到相同位宽后进行计算
                        result = static_cast<long long>(leftExtended & rightExtended);
                    } else if (op == kTK_OR) {
                        // 按位或：将两个操作数扩展到相同位宽后进行计算
                        result = static_cast<long long>(leftExtended | rightExtended);
                    } else if (op == kTK_XOR) {
                        // 按位异或：将两个操作数扩展到相同位宽后进行计算
                        result = static_cast<long long>(leftExtended ^ rightExtended);
                    } else {
                        // 对于减法，使用字符串比较作为备选方案
                        XCString opStr = bin->GetPrettyPrintedString();
                        std::string opStrStd = opStr.c_str();
                        if (opStrStd.find('-') != std::string::npos && opStrStd.find("+") == std::string::npos) {
                            result = static_cast<long long>(leftExtended - rightExtended);
                        } else {
                            delete leftInfo;
                            delete rightInfo;
                            return nullptr;
                        }
                    }
                    
                    // 将结果截断到结果位宽
                    unsigned long long mask = (1ULL << resultWidth) - 1;
                    result = static_cast<long long>((static_cast<unsigned long long>(result) & mask));
                    
                    delete leftInfo;
                    delete rightInfo;
                    return new std::pair<long long, int>(result, resultWidth);
                } else {
                    if (leftInfo) delete leftInfo;
                    if (rightInfo) delete rightInfo;
                }
            }
            
            return nullptr;
        }
        
        static bool foldInExpr(XCExpr* expr, XCNode* parent_node) {
            if (!expr) return false;
            bool changed = false;
            
            // 递归折叠子表达式
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                changed = foldInExpr(bin->GetLeft(), expr) || changed;
                changed = foldInExpr(bin->GetRight(), expr) || changed;
                
                // 尝试折叠二元表达式（如 2+3, 4*2）
                // 只处理两个操作数都是常量的情况
                if (bin->GetLeft() && bin->GetRight()) {
                    // 检查两个操作数是否都是常量
                    if (bin->GetLeft()->IsConstExpr(nullptr) && bin->GetRight()->IsConstExpr(nullptr)) {
                        // 计算常量表达式的值和结果位宽
                        auto* constInfo = evaluateConstExprSimpleWithWidth(bin);
                        if (constInfo) {
                            long long constValue = constInfo->first;
                            int resultBitWidth = constInfo->second;
                            
                            // 如果无法从计算获取位宽，尝试从表达式类型获取
                            if (resultBitWidth == 0) {
                                auto exprTypeInfo = bin->GetExprTypeInfo(nullptr);
                                if (exprTypeInfo) {
                                    XCType* exprType = exprTypeInfo.get();
                                    if (exprType) {
                                        resultBitWidth = getTypeBitWidth(exprType);
                                    }
                                }
                                if (resultBitWidth == 0) {
                                    resultBitWidth = 32; // 默认位宽
                                }
                            }
                            
                            // 创建指定位数的 XCRadixVal 对象
                            xcu::sourcel::SourceL loc = bin->GetLoc();
                            XCExpr* newLit = createRadixValWithWidth(constValue, resultBitWidth, loc);
                            
                            if (newLit && parent_node) {
                                // 在父节点中替换
                                bool replaced = false;
                                if (auto* parentExpr = dynamic_cast<XCExpr*>(parent_node)) {
                                    replaced = parentExpr->ReplaceExpr(bin, newLit, false);
                                } else if (auto* parentStmt = dynamic_cast<XCStmt*>(parent_node)) {
                                    if (auto* ba = dynamic_cast<XCBlockingAssign*>(parentStmt)) {
                                        if (ba->GetRight() == bin) {
                                            ba->SetRight(newLit);
                                            replaced = true;
                                        }
                                    } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(parentStmt)) {
                                        if (nba->GetRight() == bin) {
                                            nba->SetRight(newLit);
                                            replaced = true;
                                        }
                                    } else if (auto* ca = dynamic_cast<XCAssign*>(parentStmt)) {
                                        if (ca->GetRight() == bin) {
                                            ca->SetRight(newLit);
                                            replaced = true;
                                        }
                                    }
                                }
                                changed = replaced || changed;
                            }
                            
                            delete constInfo;
                        }
                    }
                }
            } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
                changed = foldInExpr(unary->GetArg(), expr) || changed;
                // 对于一元表达式，如果参数是常量，可以进一步处理
                // 这里暂时不处理，因为一元表达式的常量折叠可能需要更复杂的逻辑
            }
            
            return changed;
        }
    };
}