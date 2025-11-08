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
                            }
                        }
                    }
                } else {
                    // 递归处理复杂表达式
                    if (propagateInExprWithRD(right, rdState, globalVars)) {
                        changed = true;
                    }
                }
            }
            
            // 处理左值表达式中的索引变量（如h[i]中的i）
            if (auto* left = getLeftExpr(stmt)) {
                if (propagateInExprWithRD(left, rdState, globalVars)) {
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
                        if (propagateInExprWithRD(cond, rdState, globalVars)) {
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
                        if (propagateInExprWithRD(cond, rdState, globalVars)) {
                            changed = true;
                        }
                    }
                }
            }
            
            return changed;
        }
        
        // 在表达式中使用RD状态进行常量传播
        static bool propagateInExprWithRD(XCExpr* expr,
                                          const std::unordered_set<Def, DefHash>& rdState,
                                          const std::unordered_set<const void*>& globalVars) {
            if (!expr) return false;
            bool changed = false;
            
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
                if (propagateInExprWithRD(bin->GetLeft(), rdState, globalVars)) {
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
                if (propagateInExprWithRD(bin->GetRight(), rdState, globalVars)) {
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
            } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
                if (propagateInExprWithRD(unary->GetArg(), rdState, globalVars)) {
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
            } else if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
                // 处理索引表达式：递归处理索引部分
                const auto& indexes = indexed->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        if (propagateInExprWithRD(indexExpr, rdState, globalVars)) {
                            changed = true;
                        }
                    }
                }
                // 处理前缀
                if (auto* prefix = indexed->GetPrefix()) {
                    if (propagateInExprWithRD(prefix, rdState, globalVars)) {
                        changed = true;
                    }
                }
            } else if (auto* ternary = dynamic_cast<XCTernary*>(expr)) {
                if (propagateInExprWithRD(ternary->GetIfExpr(), rdState, globalVars)) changed = true;
                if (propagateInExprWithRD(ternary->GetThenExpr(), rdState, globalVars)) changed = true;
                if (propagateInExprWithRD(ternary->GetElseExpr(), rdState, globalVars)) changed = true;
            }
            
            return changed;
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
                    foldInStmt(stmt);
                    changed = foldInBlock(stmt) || changed;
                }
            } else if (auto* ifelse = dynamic_cast<XCIfElse*>(block)) {
                foldInExpr(ifelse->GetIfExpr());
                changed = foldInBlock(ifelse->GetThenStmt()) || changed;
                if (ifelse->GetElseStmt()) changed = foldInBlock(ifelse->GetElseStmt()) || changed;
            } else if (auto* wh = dynamic_cast<XCWhile*>(block)) {
                foldInExpr(wh->GetCondition());
                changed = foldInBlock(wh->GetBody()) || changed;
            }
            
            return changed;
        }
        
        static void foldInStmt(XCStmt* stmt) {
            if (auto* right = getRightExpr(stmt)) {
                foldInExpr(right);
            }
        }
        
        static void foldInExpr(XCExpr* expr) {
            if (!expr) return;
            
            // 递归折叠子表达式
            if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
                foldInExpr(bin->GetLeft());
                foldInExpr(bin->GetRight());
                
                // 尝试折叠二元表达式
                if (bin->GetLeft() && bin->GetRight()) {
                    if (bin->IsConstExpr(nullptr)) {
                        if (auto* lit = bin->ConstVal(0, nullptr)) {
                            // 在语句中替换（需要访问父语句）
                        }
                    }
                }
            } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
                foldInExpr(unary->GetArg());
                if (unary->GetArg() && unary->IsConstExpr(nullptr)) {
                    if (auto* lit = unary->ConstVal(0, nullptr)) {
                        // 在语句中替换
                    }
                }
            }
        }
    };
}