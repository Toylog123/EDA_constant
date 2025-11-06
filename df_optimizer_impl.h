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
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace df {
using namespace frontend::xcdb;

// ========== 工具函数 ==========

// 从语句获取左值表达式
inline XCExpr* getLeftExpr(XCStmt* stmt) {
    if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) return ba->GetLeft();
    if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) return nba->GetLeft();
    if (auto* ca = dynamic_cast<XCAssign*>(stmt)) return ca->GetLeft();
    if (auto* force = dynamic_cast<XCForce*>(stmt)) return force->GetLeft();
    return nullptr;
}

// 从语句获取右值表达式
inline XCExpr* getRightExpr(XCStmt* stmt) {
    if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) return ba->GetRight();
    if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) return nba->GetRight();
    if (auto* ca = dynamic_cast<XCAssign*>(stmt)) return ca->GetRight();
    return nullptr;
}

// 收集表达式中的所有变量引用
inline void collectVarRefs(XCExpr* expr, std::unordered_set<const void*>& vars) {
    if (!expr) return;
    if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
        if (auto* tgt = ref->GetTarget()) vars.insert(tgt);
    }
    // 递归处理子表达式
    if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
        collectVarRefs(bin->GetLeft(), vars);
        collectVarRefs(bin->GetRight(), vars);
    } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
        collectVarRefs(unary->GetArg(), vars);
    } else if (auto* ternary = dynamic_cast<XCTernary*>(expr)) {
        collectVarRefs(ternary->GetIfExpr(), vars);
        collectVarRefs(ternary->GetThenExpr(), vars);
        collectVarRefs(ternary->GetElseExpr(), vars);
    } else if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
        collectVarRefs(indexed->GetPrefix(), vars);
        // 遍历所有索引表达式
        for (auto it = indexed->BeginIndex(); it != indexed->EndIndex(); ++it) {
            collectVarRefs(*it, vars);
        }
    }
}

// ========== 1. 死代码消除 ==========
class DeadCodeEliminator {
public:
    static bool eliminate(XCProcess* proc, 
                         CFG& cfg,
                         const std::unordered_map<int, Solver<VarRef,VarHash>::State>& lvStates) {
        // 收集需要删除的语句
        std::vector<XCStmt*> toDelete;
        
        for (auto& bb : cfg.blocks) {
            std::unordered_set<const void*> liveSet;
            // 获取基本块出口的活跃变量
            if (auto it = lvStates.find(bb->id); it != lvStates.end()) {
                for (const auto& vr : it->second.OUT) {
                    liveSet.insert(vr.var);
                }
            }
            
            // 从后向前扫描语句
            for (auto it = bb->stmts.rbegin(); it != bb->stmts.rend(); ++it) {
                if (it->stmt->IsStmt()){
            
                    XCStmt* stmt = it->stmt->AsStmt();
                    // auto* stmt = it->stmt;
                    bool isDead = false;
                    
                    // 检查是否有副作用（如系统任务调用、控制流语句等）
                    if (dynamic_cast<XCSysTaskCall*>(stmt)) {
                        isDead = false;  // 有副作用的语句不能删除
                    } else if (dynamic_cast<XCIfElse*>(stmt) || 
                               dynamic_cast<XCWhile*>(stmt) ||
                               dynamic_cast<XCFor*>(stmt) ||
                               dynamic_cast<XCDoWhile*>(stmt) ||
                               dynamic_cast<XCRepeat*>(stmt) ||
                               dynamic_cast<XCForeach*>(stmt) ||
                               dynamic_cast<XCCase*>(stmt) ||
                               dynamic_cast<XCWait*>(stmt)) {
                        isDead = false;  // 控制流语句不能删除
                    } else {
                        // 检查定义的变量是否活跃
                        if (auto* left = getLeftExpr(stmt)) {
                            if (auto* defVar = pickDefinedVar(left)) {
                                if (liveSet.count(defVar) == 0) {
                                    isDead = true;
                                }
                            }
                        } else {
                            // 没有定义变量的语句（如空的begin-end），如果不在活跃集中，可能是死代码
                            // 但为了安全，默认不删除
                            isDead = false;
                        }
                    }
                    
                    if (isDead) {
                        toDelete.push_back(stmt);
                    } else {
                        // 更新活跃集：添加使用的变量，移除定义的变量
                        // 使用collectUsesFromStmt来收集语句中使用的所有变量（包括if、while等控制流语句）
                        std::unordered_set<VarRef, VarHash> uses;
                        collectUsesFromStmt(stmt, uses);
                        
                        // 将VarRef转换为const void*并添加到活跃集
                        for (const auto& vr : uses) {
                            liveSet.insert(vr.var);
                        }
                        
                        // 移除定义的变量
                        if (auto* left = getLeftExpr(stmt)) {
                            if (auto* defVar = pickDefinedVar(left)) {
                                liveSet.erase(defVar);
                            }
                        }
                    }
                }
            }
        }
        
        // 删除死代码
        for (auto* stmt : toDelete) {
            // 从父节点删除语句
            removeStmt(proc, stmt);
        }
        
        return !toDelete.empty();  // 返回是否有改变
    }
    
private:
    static void removeStmt(XCProcess* proc, XCStmt* stmt) {
        // 在 begin-end 块中查找并删除
        if (auto* body = proc->GetStmt()) {
            removeFromBlock(body, stmt);
        }
    }
    
    static void removeFromBlock(XCStmt* block, XCStmt* toRemove) {
        if (auto* be = dynamic_cast<XCBeginEnd*>(block)) {
            auto& stmts = const_cast<XCList<XCStmt*>&>(be->GetStmts());
            for (auto it = stmts.begin(); it != stmts.end(); ++it) {
                if (*it == toRemove) {
                    be->EraseStmt(it, true);
                    return;
                } else {
                    // 递归查找子块
                    removeFromBlock(*it, toRemove);
                }
            }
        } else if (auto* ifelse = dynamic_cast<XCIfElse*>(block)) {
            if (ifelse->GetThenStmt()) removeFromBlock(ifelse->GetThenStmt(), toRemove);
            if (ifelse->GetElseStmt()) removeFromBlock(ifelse->GetElseStmt(), toRemove);
        } else if (auto* wh = dynamic_cast<XCWhile*>(block)) {
            if (wh->GetBody()) removeFromBlock(wh->GetBody(), toRemove);
        }
    }
};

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
                        const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
        bool changed = false;
        
        // 基于RD流图进行常量传播
        changed = propagateOnCFG(cfg, rdStates) || changed;
        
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
                               const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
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
                if (propagateInStmtWithRD(stmt, currentRD)) {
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
                                      const std::unordered_set<Def, DefHash>& rdState) {
        if (!stmt) return false;
        bool changed = false;
        
        // 处理右值表达式（使用点）
        if (auto* right = getRightExpr(stmt)) {
            // 如果整个右值表达式是变量引用，需要特殊处理
            if (auto* ref = dynamic_cast<XCRefExpr*>(right)) {
                if (auto* tgt = ref->GetTarget()) {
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
            } else {
                // 递归处理复杂表达式
                if (propagateInExprWithRD(right, rdState)) {
                    changed = true;
                }
            }
        }
        
        // 处理左值表达式中的索引变量（如h[i]中的i）
        if (auto* left = getLeftExpr(stmt)) {
            if (propagateInExprWithRD(left, rdState)) {
                changed = true;
            }
        }
        
        // 处理其他语句类型（如if条件、while条件等）
        if (auto* ifelse = dynamic_cast<XCIfElse*>(stmt)) {
            if (auto* cond = ifelse->GetIfExpr()) {
                if (auto* ref = dynamic_cast<XCRefExpr*>(cond)) {
                    if (auto* tgt = ref->GetTarget()) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                            ifelse->SetIfExpr(newLit);
                            changed = true;
                        }
                    }
                } else {
                    if (propagateInExprWithRD(cond, rdState)) {
                        changed = true;
                    }
                }
            }
        } else if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
            if (auto* cond = wh->GetCondition()) {
                if (auto* ref = dynamic_cast<XCRefExpr*>(cond)) {
                    if (auto* tgt = ref->GetTarget()) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                            wh->SetCondition(newLit);
                            changed = true;
                        }
                    }
                } else {
                    if (propagateInExprWithRD(cond, rdState)) {
                        changed = true;
                    }
                }
            }
        }
        
        return changed;
    }
    
    // 在表达式中使用RD状态进行常量传播
    static bool propagateInExprWithRD(XCExpr* expr,
                                      const std::unordered_set<Def, DefHash>& rdState) {
        if (!expr) return false;
        bool changed = false;
        
        // 处理变量引用：检查是否所有到达定义都是同一个常量
        if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
            if (auto* tgt = ref->GetTarget()) {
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
            if (propagateInExprWithRD(bin->GetLeft(), rdState)) {
                // 替换左操作数
                if (auto* leftRef = dynamic_cast<XCRefExpr*>(bin->GetLeft())) {
                    if (auto* tgt = leftRef->GetTarget()) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                            bin->SetLeft(newLit, true);
                            changed = true;
                        }
                    }
                }
            }
            if (propagateInExprWithRD(bin->GetRight(), rdState)) {
                // 替换右操作数
                if (auto* rightRef = dynamic_cast<XCRefExpr*>(bin->GetRight())) {
                    if (auto* tgt = rightRef->GetTarget()) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                            bin->SetRight(newLit, true);
                            changed = true;
                        }
                    }
                }
            }
        } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
            if (propagateInExprWithRD(unary->GetArg(), rdState)) {
                if (auto* argRef = dynamic_cast<XCRefExpr*>(unary->GetArg())) {
                    if (auto* tgt = argRef->GetTarget()) {
                        XCLiteral* constVal = findConstantValue(tgt, rdState);
                        if (constVal) {
                            auto* newLit = static_cast<XCExpr*>(constVal->Copy());
                            unary->SetArg(newLit);
                            changed = true;
                        }
                    }
                }
            }
        } else if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
            // 处理索引表达式：递归处理索引部分
            const auto& indexes = indexed->GetIndexes();
            for (XCExpr* indexExpr : indexes) {
                if (indexExpr) {
                    if (propagateInExprWithRD(indexExpr, rdState)) {
                        changed = true;
                    }
                }
            }
            // 处理前缀
            if (auto* prefix = indexed->GetPrefix()) {
                if (propagateInExprWithRD(prefix, rdState)) {
                    changed = true;
                }
            }
        } else if (auto* ternary = dynamic_cast<XCTernary*>(expr)) {
            if (propagateInExprWithRD(ternary->GetIfExpr(), rdState)) changed = true;
            if (propagateInExprWithRD(ternary->GetThenExpr(), rdState)) changed = true;
            if (propagateInExprWithRD(ternary->GetElseExpr(), rdState)) changed = true;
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

// ========== 3. 复制传播 ==========
class CopyPropagator {
public:
    static bool propagate(XCProcess* proc,
                         CFG& cfg,
                         const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
        // 建立复制映射：var -> source expr
        std::unordered_map<const void*, XCExpr*> copyMap = buildCopyMap(cfg, rdStates);
        bool changed = false;
        
        // 在语句中替换
        if (auto* body = proc->GetStmt()) {
            changed = propagateInBlock(body, copyMap);
        }
        
        return changed;
    }
    
private:
    static std::unordered_map<const void*, XCExpr*>
    buildCopyMap(CFG& cfg,
                const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
        std::unordered_map<const void*, XCExpr*> copyMap;
        
        for (auto& bb : cfg.blocks) {
            auto& state = rdStates.at(bb->id);
            for (auto& sref : bb->stmts) {
                if (!dynamic_cast<XCStmt*>(sref.stmt)) {
                    continue;
                }
                XCStmt* stmt_tmp = sref.stmt->AsStmt();
                if (auto* left = getLeftExpr(stmt_tmp)) {
                    if (auto* defVar = pickDefinedVar(left)) {
                        if (auto* right = getRightExpr(stmt_tmp)) {
                            // 检查是否为简单复制（右值是单一变量引用）
                            if (auto* ref = dynamic_cast<XCRefExpr*>(right)) {
                                // 检查是否只有一个到达定值
                                int defCount = 0;
                                for (const auto& def : state.OUT) {
                                    if (def.var == defVar && def.site == sref.stmt) {
                                        defCount++;
                                    }
                                }
                                // 简化：假设可传播
                                copyMap[defVar] = right;
                            }
                        }
                    }
                }
            }
        }
        
        return copyMap;
    }
    
    static bool propagateInBlock(XCStmt* block,
                               const std::unordered_map<const void*, XCExpr*>& copyMap) {
        if (!block) return false;
        bool changed = false;
        
        if (auto* be = dynamic_cast<XCBeginEnd*>(block)) {
            for (auto* stmt : be->GetStmts()) {
                propagateInStmt(stmt, copyMap);
                changed = propagateInBlock(stmt, copyMap) || changed;
            }
        } else if (auto* ifelse = dynamic_cast<XCIfElse*>(block)) {
            propagateInExpr(ifelse->GetIfExpr(), copyMap);
            changed = propagateInBlock(ifelse->GetThenStmt(), copyMap) || changed;
            if (ifelse->GetElseStmt()) changed = propagateInBlock(ifelse->GetElseStmt(), copyMap) || changed;
        } else if (auto* wh = dynamic_cast<XCWhile*>(block)) {
            propagateInExpr(wh->GetCondition(), copyMap);
            changed = propagateInBlock(wh->GetBody(), copyMap) || changed;
        }
        
        return changed;
    }
    
    static void propagateInStmt(XCStmt* stmt,
                               const std::unordered_map<const void*, XCExpr*>& copyMap) {
        if (auto* right = getRightExpr(stmt)) {
            propagateInExpr(right, copyMap);
        }
    }
    
    static void propagateInExpr(XCExpr* expr,
                              const std::unordered_map<const void*, XCExpr*>& copyMap) {
        if (!expr) return;
        
        // 递归处理
        if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
            propagateInExpr(bin->GetLeft(), copyMap);
            propagateInExpr(bin->GetRight(), copyMap);
            
            // 替换左操作数
            if (auto* leftRef = dynamic_cast<XCRefExpr*>(bin->GetLeft())) {
                if (auto* tgt = leftRef->GetTarget()) {
                    if (auto it = copyMap.find(tgt); it != copyMap.end()) {
                        auto* newExpr = static_cast<XCExpr*>(it->second->Copy());
                        bin->SetLeft(newExpr, true);
                    }
                }
            }
            // 替换右操作数
            if (auto* rightRef = dynamic_cast<XCRefExpr*>(bin->GetRight())) {
                if (auto* tgt = rightRef->GetTarget()) {
                    if (auto it = copyMap.find(tgt); it != copyMap.end()) {
                        auto* newExpr = static_cast<XCExpr*>(it->second->Copy());
                        bin->SetRight(newExpr, true);
                    }
                }
            }
        } else if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
            if (auto* tgt = ref->GetTarget()) {
                if (auto it = copyMap.find(tgt); it != copyMap.end()) {
                    // 需要在父节点中替换
                }
            }
        }
    }
};

// ========== 4. 循环不变代码外提（基于可用表达式和到达定义分析）==========
// 核心思路：不依赖 IN(header) 作为唯一条件，通过检查：
// 1. 本地不变性：表达式操作数在循环内不被修改（使用 KILL/GEN）
// 2. 全局不变性：使用 RD 确认操作数定义在循环外且唯一
// 3. 外提到 pre-header，确保首次迭代也能安全计算
class LoopInvariantMotion {
public:
    // RD 流图通过参数传入，不需要重新构建
    static bool hoist(XCProcess* proc,
                     CFG& cfg,
                     const std::unordered_map<int, Solver<ExprKey,ExprKeyHash>::State>& aeStates,
                     const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
        bool changed = false;
        
        // 1. 识别循环：查找有回边的基本块（循环头）
        // 循环头：存在一个后继基本块，该后继有一条路径回到循环头
        std::unordered_set<BasicBlock*> loopHeaders;
        for (auto& bb : cfg.blocks) {
            // 检查是否有回边：后继指向自己，或者后继有一条路径回到当前块
            for (auto* succ : bb->succ) {
                if (succ == bb.get()) {
                    // 自环
                    loopHeaders.insert(bb.get());
                } else if (hasPath(succ, bb.get(), cfg)) {
                    // 后继有路径回到当前块，形成循环
                    loopHeaders.insert(bb.get());
                }
            }
        }
        
        // 2. 对每个循环头，识别循环体并外提不变量
        for (auto* header : loopHeaders) {
            changed = hoistFromLoop(header, cfg, aeStates, rdStates) || changed;
        }
        
        return changed;
    }
    
private:
    // 检查从 from 到 to 是否存在路径
    static bool hasPath(BasicBlock* from, BasicBlock* to, CFG& cfg) {
        std::unordered_set<int> visited;
        return dfsPath(from, to, visited);
    }
    
    static bool dfsPath(BasicBlock* current, BasicBlock* target, std::unordered_set<int>& visited) {
        if (current == target) return true;
        if (visited.count(current->id)) return false;
        visited.insert(current->id);
        
        for (auto* succ : current->succ) {
            if (dfsPath(succ, target, visited)) return true;
        }
        return false;
    }
    
    // 从循环中外提不变量（不依赖 IN(header)）
    static bool hoistFromLoop(BasicBlock* header,
                              CFG& cfg,
                              const std::unordered_map<int, Solver<ExprKey,ExprKeyHash>::State>& aeStates,
                              const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates) {
        bool changed = false;
        int tempVarCounter = 0;  // 用于生成唯一的临时变量名
        // 随机生成长度为10的字符串，用于定义临时变量名字
        auto genRandomTempVarName = [&]() -> std::string {
            static const char alphanum[] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                "abcdefghijklmnopqrstuvwxyz"
                "0123456789";
            std::string s;
            for (int i = 0; i < 5; ++i) {
                s += alphanum[rand() % (sizeof(alphanum) - 1)];
            }
            return s;
        };
        // 1. 识别循环体内的所有基本块
        std::unordered_set<BasicBlock*> loopBody;
        collectLoopBody(header, header, loopBody, cfg);
        
        // 2. 找到 pre-header（循环头的前驱，但不是循环体的一部分）
        BasicBlock* preHeader = findPreHeader(header, loopBody, cfg);
        if (!preHeader) {
            // 如果没有 pre-header，尝试创建或者跳过
            // 简化：如果没有 pre-header，跳过外提
            return false;
        }
        
        // 3. 收集循环内被修改的变量（用于 KILL 检查）
        std::unordered_set<const void*> modifiedVars;
        for (auto* bb : loopBody) {
            collectDefinedVars(bb, modifiedVars);
        }
        
        // 4. 收集循环内所有基本块的 KILL 集合（用于检查表达式是否被杀死）
        std::unordered_map<int, std::unordered_set<ExprKey, ExprKeyHash>> blockKills;
        for (auto* bb : loopBody) {
            if (auto it = aeStates.find(bb->id); it != aeStates.end()) {
                blockKills[bb->id] = it->second.KILL;
            }
        }
        
        // 5. 对于循环体中的每个基本块，检查可以外提的语句
        for (auto* bb : loopBody) {
            if(bb->id == 2) {
                int a=1;
            }
        
            std::vector<StmtRef*> toHoist;
            
            for (auto& sref : bb->stmts) {
                XCStmt* stmt = nullptr;
                if (sref.stmt && sref.stmt->IsStmt()) {
                    stmt = sref.stmt->AsStmt();
                }
                if (!stmt) continue;
                
                // 检查是否是赋值语句
                if (!getRightExpr(stmt)) continue;
                
                // 提取右值表达式
                ExprKey exprKey{};
                if (!toExprKey(getRightExpr(stmt), exprKey)) continue;
                
                // 步骤 1: 检查本地不变性（不依赖 IN(header)）
                // 1.1 确认表达式操作数在循环内不被修改
                if (!isLoopInvariantExpr(exprKey, modifiedVars)) {
                    continue;  // 操作数在循环内被修改，不是不变量
                }
                
                // 1.2 确认表达式在其计算块的 GEN 中，且不被后续语句杀死
                if (auto it = aeStates.find(bb->id); it != aeStates.end()) {
                    const auto& bbState = it->second;
                    // 检查表达式是否在 GEN 中，且存活到块出口（在 OUT 中）
                    if (!bbState.GEN.count(exprKey) && !bbState.OUT.count(exprKey)) {
                        continue;  // 表达式未生成或未存活
                    }
                    
                    // 检查表达式是否被本块或其他循环体块杀死
                    bool isKilled = false;
                    for (auto* loopBB : loopBody) {
                        if (auto killIt = blockKills.find(loopBB->id); killIt != blockKills.end()) {
                            if (killIt->second.count(exprKey)) {
                                isKilled = true;
                                break;
                            }
                        }
                    }
                    if (isKilled) {
                        continue;  // 表达式在循环内被杀死
                    }
                }
                
                // 步骤 2: 检查全局不变性（使用 RD 确认操作数定义在循环外且唯一）
                // if (!checkOperandsDefinedOutsideLoop(exprKey, loopBody, rdStates, preHeader, cfg)) {
                //     continue;  // 操作数定义不在循环外或不是唯一定义
                // }
                
                // 步骤 3: 检查外提安全性
                // 3.1 检查左值变量在循环外被使用（如果只在循环内使用，外提可能无意义）
                // const void* defVar = pickDefinedVar(getLeftExpr(stmt));
                // if (defVar && isOnlyUsedInLoop(defVar, loopBody, cfg)) {
                //     // 简化：如果只在循环内使用，也可以外提（减少循环内计算）
                //     // 但这里可以更保守一些
                // }
                
                // 3.2 检查表达式是否有副作用（简化：假设赋值语句本身无副作用）
                
                // 所有条件满足，可以外提
                toHoist.push_back(&sref);
            }
            
            // 6. 外提语句：创建临时变量，在 pre-header 中提前计算，在循环体中重用结果
            if (!toHoist.empty()) {
                // 步骤 1: 获取 pre-header 的最后一条语句所在的 scope 和位置信息，用于声明临时变量
                // 所有临时变量都应该在这个 scope 中声明，位置为 pre-header 的最后一条语句之后
                XCBlock* blockScope = nullptr;
                xcu::sourcel::SourceL varDeclLoc;  // 用于变量声明的位置信息（pre-header 最后一条语句之后）
                xcu::sourcel::SourceL stmtLoc;    // 用于创建语句的位置信息
                // 辅助函数：从语句获取其所在的 XCBlock scope（处理所有类型的语句）
                auto findBlockScopeFromStmt = [](XCStmt* stmt) -> XCBlock* {
                    if (!stmt) return nullptr;
                    
                    XCScope* scope = nullptr;
                    
                    // 如果语句是 BeginEndStmt，直接获取其 BlockScope
                    if (stmt->IsBeginEndStmt()) {
                        scope = stmt->AsBeginEndStmt()->GetBlockScope();
                        
                    } else {
                        // 对于其他类型的语句，使用 GetUpperScope() 获取其所在的 scope
                        scope = stmt->GetUpperScope();
                    }
                    
                    // 向上查找 XCBlock
                    XCScope* current = scope;
                    while (current) {
                        if (auto* be = dynamic_cast<XCBlock*>(current)) {
                            return be;
                        }
                        current = current->GetUpperScope();
                    }
                    
                    return nullptr;
                };
                
                // 查找 pre-header 的最后一条语句
                XCStmt* lastPreHeaderStmt = nullptr;
                if (!preHeader->stmts.empty()) {
                    // 获取最后一条语句
                    auto& lastStmtRef = preHeader->stmts.back();
                    if (lastStmtRef.stmt) {
                        if (lastStmtRef.stmt->IsStmt()) {
                            lastPreHeaderStmt = lastStmtRef.stmt->AsStmt();
                            blockScope = findBlockScopeFromStmt(lastPreHeaderStmt);
                            // 获取最后一条语句的位置信息，用于变量声明（位置在其之后）
                            if (lastPreHeaderStmt) {
                                varDeclLoc = lastPreHeaderStmt->GetLoc();
                            }
                        }
                    }
                }
                
                // 如果 pre-header 中没有语句或无法找到 BlockScope，尝试从循环头获取 scope
                if (!blockScope) {
                    // 从循环头获取第一条语句的 scope
                    if (!header->stmts.empty()) {
                        auto& firstStmtRef = header->stmts.front();
                        if (firstStmtRef.stmt) {
                            if (firstStmtRef.stmt->IsStmt()) {
                                XCStmt* firstStmt = firstStmtRef.stmt->AsStmt();
                                blockScope = findBlockScopeFromStmt(firstStmt);
                                // 如果还没有位置信息，使用循环头第一条语句的位置
                                if (!lastPreHeaderStmt && firstStmt) {
                                    varDeclLoc = firstStmt->GetLoc();
                                }
                            }
                        }
                    }
                }
                
                if (!blockScope) {
                    // 如果无法找到 BlockScope，跳过外提
                    continue;
                }
                // 步骤 2: 为所有要外提的语句创建临时变量（都在同一个 blockScope 中）
                for (auto* sref : toHoist) {
                    XCStmt* stmt = sref->stmt->AsStmt();
                    if (!stmt) continue;
                    
                    XCExpr* left = getLeftExpr(stmt);
                    XCExpr* right = getRightExpr(stmt);
                    if (!left || !right) continue;
                    
                    // 获取原语句的位置信息（用于创建新语句）
                    stmtLoc = stmt->GetLoc();
                    
                    // 临时变量的 scope 已在循环外确定（pre-header 最后一条语句所在的 scope）
                    
                    // 步骤 3: 确定临时变量的类型（根据左值表达式）
                    // 返回类型指针（XCType*），可以直接用于 MakeVar
                    auto* tempVarType = determineTempVarType(left);
                    if (!tempVarType) {
                        // 无法确定类型，跳过
                        continue;
                    }
                    
                    // 步骤 4: 创建临时变量（在 blockScope 中，位置为 pre-header 最后一条语句之后）
                    std::string tempVarName = "__loop_invariant_temp_" + genRandomTempVarName() + "_" + std::to_string(tempVarCounter++);
                    // std::cout<<"tempVarName: "<<tempVarName<<std::endl;
                    // 使用 pre-header 最后一条语句的位置信息（变量声明位置在其之后）
                    // varDeclLoc 已在循环外确定
                    
                    // 创建临时变量：使用 MakeVar，在 blockScope 中声明，位置为 pre-header 最后一条语句之后
                    // std::cout<<"tempVarType: "<<tempVarType->GetPrettyPrintedString()<<std::endl;

                    XCVar* tempVar = blockScope->MakeVar(tempVarType, STRING::StrID(tempVarName), varDeclLoc, 0);
                    if (!tempVar) {
                        // 如果无法创建变量，跳过（可能需要正确创建 StrID）
                        continue;
                    }
                    
                    // 步骤 5: 创建对临时变量的引用表达式（使用 XCBuilder）
                    XCRefExpr* tempVarRef = MakeRefExpr(tempVar, stmtLoc);
                    if (!tempVarRef) {
                        continue;
                    }
                    
                    // 步骤 6: 在 pre-header 中创建新语句：temp = expr（提前计算）
                    // 新语句位置应该在变量声明之后（使用 varDeclLoc）
                    XCExpr* rightCopy = static_cast<XCExpr*>(right->Copy(false, false));
                    if (!rightCopy) {
                        continue;
                    }
                    
                    // 根据原语句类型创建新语句（使用 XCBuilder）
                    // 新语句位置：在变量声明之后（varDeclLoc）
                    XCStmt* newStmt = nullptr;
                    if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
                        // 使用 MakeBlockingAssign，需要获取操作符类型
                        token_type opType = ba->GetOpType();
                        newStmt = MakeBlockingAssign(tempVarRef, nullptr, rightCopy, opType, varDeclLoc);
                    } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
                        // 使用 MakeNonBlockingAssign
                        newStmt = MakeNonBlockingAssign(tempVarRef, nullptr, rightCopy, varDeclLoc);
                    } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
                        // 使用 MakeAssign
                        newStmt = MakeAssign(tempVarRef, rightCopy, varDeclLoc);
                    }
                    
                    if (!newStmt) {
                        continue;
                    }
                    // std::cout<<"newStmt: "<<newStmt->GetPrettyPrintedString()<<std::endl;
                    // std::cout<<"lastPreHeaderStmt: "<<lastPreHeaderStmt->GetPrettyPrintedString()<<std::endl;
                    // 将新语句添加到 AST 中：在 pre-header 最后一条语句后面插入
                    // 需要找到 lastPreHeaderStmt 所在的 AST 容器（如 XCBeginEnd），然后在其后插入
                    if (lastPreHeaderStmt) {
                        // 获取 lastPreHeaderStmt 所在的父节点（应该是 XCBeginEnd）
                        XCScope* parentScope = lastPreHeaderStmt->GetUpperScope();
                        // std::cout<<"parentScope: "<<parentScope->GetPrettyPrintedString()<<std::endl;

                        // 查找包含该语句的 XCBeginEnd 块
                        XCBeginEnd* beginEndBlock = nullptr;
                        
                        // 如果 parentScope 本身就是 XCBeginEnd
                        if (auto* be = dynamic_cast<XCBeginEnd*>(parentScope)) {
                            beginEndBlock = be;
                        } else if (auto* block = dynamic_cast<XCBlock*>(parentScope)) {
                            // 如果 parentScope 是语句，继续向上查找
                            beginEndBlock =  dynamic_cast<XCBeginEnd*>(block->GetStmt());
                        }



                        
                        if (beginEndBlock) {
                            // 获取 XCBeginEnd 中的语句列表
                            const auto& stmts = beginEndBlock->GetStmts();
                            
                            // 找到 lastPreHeaderStmt 在列表中的位置
                            auto it = stmts.begin();
                            auto end = stmts.end();
                            
                            for (; it != end; ++it) {
                                if (*it == lastPreHeaderStmt) {
                                    // 找到位置，在其后插入（++it 指向下一个位置）
                                    ++it;
                                    beginEndBlock->InsertStmt(it, newStmt);
                                    break;
                                }
                            }
                            
                            // 如果没找到（不应该发生），使用 AddStmt 添加到末尾
                            if (it == end) {
                                beginEndBlock->AddStmt(newStmt);
                            }
                        } else {
                            // 如果找不到 XCBeginEnd，作为备选方案直接添加到 CFG
                            preHeader->stmts.push_back({newStmt});
                        }
                    } 

                    // 步骤 7: 在循环体中，将原语句的右值替换为临时变量引用
                    // 创建临时变量引用（作为右值）
                    XCRefExpr* tempVarRefForRight = MakeRefExpr(tempVar, stmtLoc);
                    if (!tempVarRefForRight) {
                        continue;
                    }
                    
                    // 直接替换原语句的右值表达式
                    if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
                        ba->SetRight(tempVarRefForRight, false);
                    } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
                        nba->SetRight(tempVarRefForRight, false);
                    } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
                        ca->SetRight(tempVarRefForRight, false);
                    }
                    
                changed = true;
            }
            }
        }
        
        return changed;
    }
    
    // 找到 pre-header（循环头的前驱，但不是循环体的一部分）
    static BasicBlock* findPreHeader(BasicBlock* header,
                                     const std::unordered_set<BasicBlock*>& loopBody,
                                     CFG& cfg) {
        // pre-header 是循环头的前驱，但不是循环体的一部分
        // 如果有多个前驱，需要找到那个不在循环体中的
        for (auto* pred : header->pred) {
            if (!loopBody.count(pred)) {
                // 找到前驱，且不在循环体中
                // 简化：如果只有一个这样的前驱，返回它
                // 如果有多个，可能需要合并或选择（这里简化处理）
                return pred;
            }
        }
        return nullptr;
    }
    
    // 检查表达式的操作数是否在循环外定义且唯一（使用 RD 分析）
    static bool checkOperandsDefinedOutsideLoop(const ExprKey& exprKey,
                                                const std::unordered_set<BasicBlock*>& loopBody,
                                                const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates,
                                                BasicBlock* preHeader,
                                                CFG& cfg) {
        // 对每个操作数，检查其定义是否在循环外且唯一
        for (auto* op : exprKey.operands) {
            // 检查该变量在循环头入口处的到达定义
            if (preHeader) {
                if (auto it = rdStates.find(preHeader->id); it != rdStates.end()) {
                    const auto& rdState = it->second;
                    // 检查 pre-header 出口处（即循环头入口处）的到达定义
                    std::unordered_set<Def, DefHash> defs;
                    
                    // 收集所有对 op 的定义
                    for (const auto& def : rdState.OUT) {
                        if (def.var == op) {
                            defs.insert(def);
                        }
                    }
                    
                    if (defs.empty()) {
                        // 没有定义，可能是未初始化（不安全）
                        return false;
                    }
                    
                    // 检查这些定义是否都在循环外
                    for (const auto& def : defs) {
                        // 找到定义所在的块（在整个 CFG 中查找）
                        BasicBlock* defBlock = findBlockContainingStmt(def.site, cfg);
                        if (!defBlock) {
                            // 无法找到定义块，保守处理：不允许外提
                            return false;
                        }
                        
                        if (loopBody.count(defBlock)) {
                            // 定义在循环内，不符合条件
                            return false;
                        }
                    }
                    
                    // 如果有多个定义，需要确认它们都是同一个值（简化：这里要求唯一定义）
                    if (defs.size() > 1) {
                        // 多个定义，需要更复杂的分析（简化：不允许外提）
                        // 实际应该检查是否所有定义都是同一个常量值
                        return false;
                    }
                }
            }
        }
        
        return true;
    }
    
    // 找到包含指定语句的基本块（在整个 CFG 中查找）
    static BasicBlock* findBlockContainingStmt(const XCNode* stmt, CFG& cfg) {
        for (auto& bb : cfg.blocks) {
            for (auto& sref : bb->stmts) {
                if (sref.stmt == stmt) {
                    return bb.get();
                }
            }
        }
        return nullptr;
    }
    
    // 确定临时变量的类型（根据左值表达式）
    // 优先从被赋值的变量获取类型，避免直接使用 XCType
    // 返回类型指针（XCType*），可以直接用于 MakeVar
    static decltype(std::declval<XCBaseSig*>()->GetSigXCType()) determineTempVarType(XCExpr* left) {
        if (!left) return nullptr;
        
        // 方法1: 如果是简单变量引用（如 a = ...），直接从变量获取类型
        if (auto* ref = dynamic_cast<XCRefExpr*>(left)) {
            if (auto* target = ref->GetTarget()) {
                // target 可能是 XCVar 或 XCBaseSig
                if (auto* baseSig = dynamic_cast<XCBaseSig*>(target)) {
                    // 使用 GetSigXCType 获取变量类型，这是公共API
                    return baseSig->GetSigXCType();
                }
            }
        }
        
        // 方法2: 如果是数组索引表达式（如 arr[i] = ...），需要确定部分赋值的类型
        // 优先处理数组索引表达式，确保返回数组元素的类型而不是整个数组的类型
        // 直接使用 GetExprTypeInfo 获取索引表达式的类型，这会自动返回元素类型
        if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
            auto typeInfo = getIndexedExprType(idx);
            return typeInfo;
            // auto typeInfo = left->GetExprTypeInfo(nullptr);
            // if (typeInfo) {
            //     // GetExprTypeInfo 返回 XCSharedPtr，需要转换为裸指针
            //     // 注意：这里返回的指针不应该被删除，因为由 shared_ptr 管理
            //     return typeInfo.get();
            // }
        }
        
        // 方法3: 使用 pickDefinedVar 提取被定义的变量，然后获取类型
        // 注意：这个方法在数组索引表达式处理之后，所以不会处理数组索引表达式
        if (auto* defVar = pickDefinedVar(left)) {
            // defVar 是 const void*，需要转换为 XCBaseSig*
            if (auto* baseSig = const_cast<XCBaseSig*>(static_cast<const XCBaseSig*>(defVar))) {
                return baseSig->GetSigXCType();
            }
        }
        
        // 方法4: 使用 GetExprTypeInfo 获取表达式类型信息（最后的后备方案）
        auto typeInfo = left->GetExprTypeInfo(nullptr);
        if (typeInfo) {
            // GetExprTypeInfo 返回 XCSharedPtr，需要转换为裸指针
            // 注意：这里返回的指针不应该被删除，因为由 shared_ptr 管理
            return typeInfo.get();
        }
        
        return nullptr;
    }
    
    // 从 XCIndexedExpr 获取类型并创建相同类型的变量
    // 例如：对于 int[10][20] a，a[3] 的类型是 int[20]
    // 返回类型指针（XCType*），可以直接用于 MakeVar
    // 注意：返回的类型是复制后的新类型，调用者需要负责管理内存
    static XCType* getIndexedExprType(XCIndexedExpr* indexedExpr) {
        if (!indexedExpr) return nullptr;
        
        // 方法1: 使用 GetExprTypeInfo 获取索引后的类型（推荐）
        // 这会自动处理维度减少，例如 int[10][20] a，a[3] 返回 int[20]
        auto typeInfo = indexedExpr->GetExprTypeInfo(nullptr);
        if (typeInfo) {
            // GetExprTypeInfo 返回 XCSharedPtr<XCType>
            // 需要复制类型才能创建新变量（因为 MakeVar 需要拥有类型的所有权）
            XCType* type = typeInfo.get();
            if (type) {
                // 复制类型（根据类型的具体类型进行复制）
                if (auto* unpackedArrayType = dynamic_cast<XCUnpackedArrayType*>(type)) {
                    return unpackedArrayType->Copy(false, false);
                } else if (auto* packedArrayType = dynamic_cast<XCPackedArrayType*>(type)) {
                    return packedArrayType->Copy(false, false);
                } else if (auto* builtInType = dynamic_cast<XCBuiltInType*>(type)) {
                    return builtInType->Copy(false, false);
                } else {
                    // 对于其他类型，尝试复制
                    return type->Copy(false, false);
                }
            }
        }
        
        // 方法2: 从前缀类型使用 ReduceDims 减少维度（备选方案）
        // 获取前缀的类型
        if (auto* prefix = indexedExpr->GetPrefix()) {
            XCType* prefixType = nullptr;
            
            // 获取前缀的类型
            if (auto* ref = dynamic_cast<XCRefExpr*>(prefix)) {
                if (auto* target = ref->GetTarget()) {
                    if (auto* baseSig = dynamic_cast<XCBaseSig*>(target)) {
                        prefixType = baseSig->GetSigXCType();
                    }
                }
            } else if (auto* nestedIdx = dynamic_cast<XCIndexedExpr*>(prefix)) {
                // 递归处理嵌套索引
                prefixType = getIndexedExprType(nestedIdx);
            } else {
                // 使用 GetExprTypeInfo 获取前缀类型
                auto prefixTypeInfo = prefix->GetExprTypeInfo(nullptr);
                if (prefixTypeInfo) {
                    prefixType = prefixTypeInfo.get();
                }
            }
            
            if (prefixType) {
                // 获取索引列表
                const auto& indexes = indexedExpr->GetIndexes();
                
                // 使用 ReduceDims 根据索引数量减少维度
                // ReduceDims 会返回新类型，调用者需要负责删除
                if (auto* arrayType = dynamic_cast<XCUnpackedArrayType*>(prefixType)) {
                    // 对于 unpacked 数组，使用索引列表减少维度
                    return arrayType->ReduceDims(indexes);
                } else if (auto* packedArrayType = dynamic_cast<XCPackedArrayType*>(prefixType)) {
                    // 对于 packed 数组，使用索引列表减少维度
                    return packedArrayType->ReduceDims(indexes);
                } else {
                    // 如果前缀类型不是数组类型，可能需要复制类型
                    return prefixType->Copy(false, false);
                }
            }
        }
        
        return nullptr;
    }
    
    // 创建左值引用表达式（用于在循环体中重用预计算的值）
    // 例如：如果 left = a，创建 a 的引用；如果 left = arr[i]，创建 arr[i] 的引用
    static XCExpr* createLeftRef(XCExpr* left) {
        if (!left) return nullptr;
        
        // 如果是简单引用，直接复制
        if (auto* ref = dynamic_cast<XCRefExpr*>(left)) {
            return static_cast<XCExpr*>(ref->Copy(false, false));
        }
        
        // 如果是索引表达式（如 arr[i]），创建索引表达式的引用
        if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
            auto* newIdx = static_cast<XCIndexedExpr*>(idx->Copy(false, false));
            if (newIdx) {
                // 索引表达式需要复制前缀和所有索引
                if (auto* prefix = idx->GetPrefix()) {
                    auto* newPrefix = createLeftRef(prefix);
                    if (newPrefix) {
                        newIdx->SetPrefix(newPrefix);  // SetPrefix 只接受一个参数
                    }
                }
                // 索引已经通过 Copy 复制了，不需要单独处理
            }
            return newIdx;
        }
        
        // 如果是选择表达式（如 obj.field），创建选择表达式的引用
        if (auto* sel = dynamic_cast<XCSelectedName*>(left)) {
            return static_cast<XCExpr*>(sel->Copy(false, false));
        }
        
        // 其他情况：直接复制
        return static_cast<XCExpr*>(left->Copy(false, false));
    }
    
    // 收集循环体内的所有基本块
    static void collectLoopBody(BasicBlock* header,
                                BasicBlock* current,
                                std::unordered_set<BasicBlock*>& loopBody,
                                CFG& cfg) {
        if (loopBody.count(current)) return;
        loopBody.insert(current);
        
        // 沿着后继边收集，直到回到循环头
        for (auto* succ : current->succ) {
            if (succ == header || hasPath(succ, header, cfg)) {
                collectLoopBody(header, succ, loopBody, cfg);
            }
        }
    }
    
    // 收集基本块中定义的所有变量
    static void collectDefinedVars(BasicBlock* bb, std::unordered_set<const void*>& vars) {
        for (auto& sref : bb->stmts) {
            XCStmt* stmt = nullptr;
            if (sref.stmt && sref.stmt->IsStmt()) {
                stmt = sref.stmt->AsStmt();
            }
            if (!stmt) continue;
            
                if (auto* left = getLeftExpr(stmt)) {
                    if (auto* defVar = pickDefinedVar(left)) {
                    vars.insert(defVar);
                }
            }
        }
    }
    
    // 检查表达式是否是循环不变量（操作数在循环内不被修改）
    static bool isLoopInvariantExpr(const ExprKey& exprKey,
                                    const std::unordered_set<const void*>& modifiedVars) {
        for (auto* op : exprKey.operands) {
            if (modifiedVars.count(op)) {
                return false;  // 操作数在循环内被修改，不是不变量
            }
        }
        return true;
    }
    
    // 检查变量是否只在循环内被使用
    static bool isOnlyUsedInLoop(const void* var,
                                 const std::unordered_set<BasicBlock*>& loopBody,
                                 CFG& cfg) {
        // 简化实现：检查变量是否在其他基本块中被使用
        // 实际应该做更精确的分析
        for (auto& bb : cfg.blocks) {
            if (!loopBody.count(bb.get())) {
                // 检查这个基本块是否使用该变量
                for (auto& sref : bb->stmts) {
                    XCStmt* stmt = nullptr;
                    if (sref.stmt && sref.stmt->IsStmt()) {
                        stmt = sref.stmt->AsStmt();
                    }
                    if (!stmt) continue;
                    
                    std::unordered_set<const void*> used;
                    if (auto* right = getRightExpr(stmt)) {
                        collectVarRefs(right, used);
                    }
                    if (used.count(var)) {
                        return false;  // 在循环外被使用
                    }
                }
            }
        }
        return true;
    }
};

} // namespace df

