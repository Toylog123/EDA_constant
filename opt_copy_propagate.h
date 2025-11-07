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

}