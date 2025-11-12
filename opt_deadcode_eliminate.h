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




// ========== 1. 死代码消除 ==========
class DeadCodeEliminator {
    public:
        static bool eliminate(XCProcess* proc, 
                             CFG& cfg,
                             const std::unordered_map<int, Solver<VarRef,VarHash>::State>& lvStates,
                             const std::unordered_set<const void*>& globalVars) {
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
                                    // 检查是否是全局变量（module 层面的变量）
                                    // 全局变量可能被其他 process 使用，不能标记为不活跃
                                    if (isGlobalVariable(defVar, globalVars)) {
                                        // 全局变量不能删除，即使不在活跃集中
                                        isDead = false;
                                    } else if (liveSet.count(defVar) == 0) {
                                        // 非全局变量且不在活跃集中，可能是死代码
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
                            
                            // 移除定义的变量（但保留全局变量，因为全局变量可能被其他 process 使用）
                            if (auto* left = getLeftExpr(stmt)) {
                                if (auto* defVar = pickDefinedVar(left)) {
                                    // 只有非全局变量才从活跃集中移除
                                    // 全局变量可能被其他 process 使用，应该保持活跃
                                    if (!isGlobalVariable(defVar, globalVars)) {
                                        liveSet.erase(defVar);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            
            // 删除死代码
            // 获取 process 的 scope（包括子 scope）
            XCBlock* procScope = nullptr;
            if (auto* procStmt = proc->GetStmt()) {
                if (auto* be = dynamic_cast<XCBeginEnd*>(procStmt)) {
                    procScope = be->GetBlockScope();
                }
            }
            
            for (auto* stmt : toDelete) {
                // std::cout<<"stmt::::"<<stmt->GetPrettyPrintedString()<<std::endl;
                // 检查被赋值的变量是否在 process 内（包括子 scope）定义
                bool canDelete = true;
                if (auto* left = getLeftExpr(stmt)) {
                    if (auto* defVar = pickDefinedVar(left)) {
                        // 获取变量的定义 scope
                        XCScope* varScope = nullptr;
                        // defVar 是 const void*，需要先转换为 const XCNode*，再转换为非 const
                        const XCNode* varNode = static_cast<const XCNode*>(defVar);
                        if (varNode) {
                            if (auto* baseSig = dynamic_cast<const XCBaseSig*>(varNode)) {
                                varScope = const_cast<XCBaseSig*>(baseSig)->GetUpperScope();
                            } else if (auto* node = dynamic_cast<const XCNode*>(varNode)) {
                                varScope = const_cast<XCNode*>(node)->GetUpperScope();
                            }
                        }
                        
                        // 检查变量的定义 scope 是否在 process scope 或其子 scope 中
                        // 只有在变量的定义 scope 在 process scope 或其子 scope 中时，才能删除
                        if (varScope && procScope) {
                            canDelete = isScopeWithinProcess(varScope, procScope);
                        } else {
                            // 如果无法获取变量的定义 scope 或 process scope，不能删除（保守处理）
                            canDelete = false;
                        }
                    }
                }
                
                if (canDelete) {
                    // 从父节点删除语句
                    removeStmt(proc, stmt);
                }
            }
            
            return !toDelete.empty();  // 返回是否有改变
        }
        
    private:
        // 检查 scope 是否在 process scope 或其子 scope 中
        // 如果变量的定义 scope 是 process scope 或其子 scope，返回 true
        static bool isScopeWithinProcess(XCScope* varScope, XCBlock* procScope) {
            if (!varScope || !procScope) return false;
            
            // 从变量的定义 scope 向上遍历，检查是否在 process scope 或其子 scope 中
            // 如果变量的定义 scope 是 process scope 或其子 scope，那么从 varScope 向上遍历
            // 应该能找到 process scope
            XCScope* current = varScope;
            while (current) {
                // 如果当前 scope 就是 process scope，说明变量是在 process scope 或其子 scope 中定义的
                if (current == procScope) {
                    return true;
                }
                
                // 继续向上查找
                current = current->GetUpperScope();
            }
            
            // 如果向上遍历到根都没有找到 process scope，说明变量不在 process scope 或其子 scope 中
            return false;
        }
        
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
    
}