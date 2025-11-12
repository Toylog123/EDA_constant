#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"
#include "df_cfg_build.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/api/xc_visitor.h"
#include <unordered_map>
#include <unordered_set>
#include "util.h"
#include <iostream>

namespace df {
using namespace frontend::xcdb;

// ========== 复制传播优化 ==========
class CopyPropagator {
public:
    // 便捷入口：构建CFG -> RD分析 -> 执行复制传播
    // 返回是否有改动
    static bool run(XCProcess* proc,
                    XCModule* module,
                    CFG& cfg) {
        if (!proc) return false;
        if (!buildCFG(proc, cfg)) return false;

        // RD: compute GEN/KILL
        Solver<Def, DefHash> dummy(cfg, Direction::Forward, MeetOp::Union);
        dummy.initialize([](BasicBlock& bb, Solver<Def, DefHash>::State& S) {
            computeGenRD(bb, S);
        });
        computeKillRD(cfg, dummy.states);

        // 用自定义 transferRD 求解 RD（数组索引的精细化规则）
        // 状态容器：沿用 Solver 的 State 结构 {IN, OUT, GEN, KILL}
        std::unordered_map<int, Solver<Def, DefHash>::State> rdStates = dummy.states;

        // 初始化 IN/OUT
        for (auto& up : cfg.blocks) {
            auto& bb = *up;
            auto& S = rdStates[bb.id];
            if (&bb == cfg.entry) {
                S.IN.clear();
            } else {
                S.IN.clear();
            }
            // OUT 由 transferRD 计算
            S.OUT = transferRD(S.IN, S.GEN, S.KILL);
        }

        // 迭代到不动点
        bool changed = true;
        while (changed) {
            changed = false;
            for (auto& up : cfg.blocks) {
                auto& bb = *up;
                auto& S = rdStates[bb.id];

                // IN = ∪ preds.OUT
                std::unordered_set<Def, DefHash> meetIn;
                bool first = true;
                for (auto* p : bb.pred) {
                    const auto& OUTp = rdStates[p->id].OUT;
                    if (first) {
                        meetIn = OUTp;
                        first = false;
                    } else {
                        meetIn.insert(OUTp.begin(), OUTp.end());
                    }
                }
                if (meetIn != S.IN) {
                    S.IN.swap(meetIn);
                    changed = true;
                }

                auto newOUT = transferRD(S.IN, S.GEN, S.KILL);
                if (newOUT != S.OUT) {
                    S.OUT.swap(newOUT);
                    changed = true;
                }
            }
        }

        // 收集全局变量集合
        std::unordered_set<const void*> globalVars;
        if (module) {
            collectGlobalVars(module, globalVars);
        }

        // 执行复制传播
        bool didChange = propagate(proc, cfg, rdStates, globalVars);
        return didChange;
    }

    static bool propagate(XCProcess* proc,
                          CFG& cfg,
                          const std::unordered_map<int, Solver<Def, DefHash>::State>& rdStates,
                          const std::unordered_set<const void*>& globalVars) {
        // 创建 CopyPropagator 实例
        CopyPropagator instance(globalVars);
        
        bool changed = false;

        // 遍历 CFG 中的每个基本块
        for (const auto& block : cfg.blocks) {
            changed = instance.propagateInBlock(block, rdStates) || changed;  // 为每个块进行优化
        }

        return changed;
    }

private:
    const std::unordered_set<const void*>& globalVars; // 全局变量集合

    // 构造函数
    CopyPropagator(const std::unordered_set<const void*>& globals) : globalVars(globals) {}

    // 在块内传播以优化语句
    bool propagateInBlock(const std::unique_ptr<BasicBlock>& block,
                          const std::unordered_map<int, Solver<Def, DefHash>::State>& rdStates) {
        if (!block) return false;
        bool changed = false;

        // 1) 基于 IN 集合构建当前块的初始映射表（仅对唯一到达的拷贝定义 x = y，且赋值语句不含全局变量）
        auto copyMap = buildCopyMap(block->id, rdStates);

        
        

        // 2) 按语句顺序遍历：先尝试替换，再依据当前语句更新映射
        for (const auto& sref : block->stmts) {
            auto* stmt = dynamic_cast<XCStmt*>(sref.stmt);
            if (!stmt) continue;
            if (stmt->IsLoopStmt()) continue; // 跳过循环语句

            // 2.1 替换
            changed = propagateInStmt(stmt, copyMap) || changed;

            // 2.2 依据本条赋值语句更新映射
            if (auto* l = getLeftExpr(stmt)) {
                const void* defVar = pickDefinedVar(l);
                if (defVar) {
                    // 先删除该 LHS 变量的旧映射
                    copyMap->erase(defVar);
                    // 若某些映射的 RHS 依赖此变量，也失效
                    invalidateMappingsReferencing(*copyMap, defVar);

                    // 若该语句是简单拷贝 a=b，且语句内不包含全局变量，则建立新的映射
                    auto* r = getRightExpr(stmt);
                    if (r) {
                        if (auto* ref = dynamic_cast<XCRefExpr*>(r)) {
                            if (!stmtHasGlobalVar(stmt)) {
                                const void* rhsVar = ref->GetTarget();
                                if (rhsVar && rhsVar != defVar) {
                                    (*copyMap)[defVar] = ref;
                                }
                            }
                        }
                    }
                }
            }
        }

        return changed;
    }

    // 根据 IN 集合构建当前块的映射表
    std::shared_ptr<std::unordered_map<const void*, XCExpr*>> buildCopyMap(int blockId,
        const std::unordered_map<int, Solver<Def, DefHash>::State>& rdStates) {
        
        auto copyMap = std::make_shared<std::unordered_map<const void*, XCExpr*>>();
        const auto it = rdStates.find(blockId);
        if (it == rdStates.end()) return copyMap;
        const auto& state = it->second;

        // 统计每个变量在 IN 中的定义个数
        std::unordered_map<const void*, int> counts;
        for (const auto& def : state.IN) counts[def.var] += 1;

        // 仅当某变量恰有一个到达定义，且该定义为“简单拷贝 x = y”，并且该定义语句不涉及全局变量
        for (const auto& def : state.IN) {
            if (counts[def.var] != 1) continue;
            auto* stmt = const_cast<XCStmt*>(def.site);
            if (!stmt) continue;
            auto* right = getRightExpr(stmt);
            if (!right) continue;

            // x = y（y 必须是引用表达式），且不涉及全局
            if (auto* ref = dynamic_cast<XCRefExpr*>(right)) {
                const void* rhsVar = ref->GetTarget();
                if (!rhsVar) continue;
                if (rhsVar == def.var) continue; // 跳过自拷贝
                // 若该赋值语句中出现任意全局变量，则不建立映射
                if (stmtHasGlobalVar(stmt)) continue;
                // 保存 RHS 表达式指针，替换时会做深拷贝
                (*copyMap)[def.var] = ref;
            }
        }

        return copyMap; // 返回智能指针
    }

    // 判断一个赋值语句是否包含全局变量（LHS/RHS 或索引/条件等任意子表达式）
    bool stmtHasGlobalVar(XCStmt* stmt) const {
        if (!stmt) return false;
        std::unordered_set<const void*> vars;
        collectAllVars(stmt, vars);
        for (const void* v : vars) {
            if (isGlobalVariable(v, globalVars)) return true;
        }
        return false;
    }

    // 当某变量被重新赋值时，失效所有以此变量为 RHS 的映射（x -> var）
    void invalidateMappingsReferencing(std::unordered_map<const void*, XCExpr*>& map,
                                       const void* changedVar) const {
        for (auto it = map.begin(); it != map.end();) {
            auto* e = it->second;
            auto* ref = dynamic_cast<XCRefExpr*>(e);
            if (ref && ref->GetTarget() == changedVar) {
                it = map.erase(it);
            } else {
                ++it;
            }
        }
    }

    // 在语句中传播
    bool propagateInStmt(XCStmt* stmt,
                         std::shared_ptr<std::unordered_map<const void*, XCExpr*>> copyMap) {
        if (!stmt) return false;
        
        if (stmt->IsLoopStmt()) return false; // 跳过循环语句

        bool changed = false;
        // 仅对右值做替换；左值仅在索引里替换，不改 base（避免改写定义点）
        if (auto* right = getRightExpr(stmt)) {
            changed = replaceInExpr(stmt, right, copyMap) || changed;
        }
        if (auto* left = getLeftExpr(stmt)) {
            changed = replaceInLHS(stmt, left, copyMap) || changed;
        }
        
        return changed;
    }

    // 在 LHS 中替换：仅替换索引/选择中的子表达式，不替换 LHS 的基变量
    bool replaceInLHS(XCNode* parent_node, XCExpr* lval,
                      std::shared_ptr<std::unordered_map<const void*, XCExpr*>> copyMap) {
        if (!lval) return false;
        bool changed = false;
        if (auto* idx = dynamic_cast<XCIndexedExpr*>(lval)) {
            // prefix 继续深入（但不替换其为其他变量）
            if (auto* prefix = idx->GetPrefix()) {
                changed = replaceInLHS(idx, prefix, copyMap) || changed;
            }
            // 替换索引表达式里的引用
            for (auto* indexExpr : idx->GetIndexes()) {
                if (indexExpr) {
                    changed = replaceInExpr(idx, indexExpr, copyMap) || changed;
                }
            }
        }
        // 其他类型作为 LHS 的根，不替换
        return changed;
    }

    // 在表达式中传播并替换
    bool replaceInExpr(XCNode* parent_node, XCExpr* expr,
                       std::shared_ptr<std::unordered_map<const void*, XCExpr*>> copyMap) {
        if (!expr) return false;
        bool changed = false;

        // 处理二元表达式
        if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
            changed = replaceInExpr(expr, bin->GetLeft(), copyMap) || changed;
            changed = replaceInExpr(expr, bin->GetRight(), copyMap) || changed;

            changed = tryReplaceRef(bin, bin->GetLeft(), copyMap) || changed;
            changed = tryReplaceRef(bin, bin->GetRight(), copyMap) || changed;
        } else if (auto* un = dynamic_cast<XCUnary*>(expr)) {
            changed = replaceInExpr(expr, un->GetArg(), copyMap) || changed;
            changed = tryReplaceRef(un, un->GetArg(), copyMap) || changed;
        } else if (auto* te = dynamic_cast<XCTernary*>(expr)) {
            changed = replaceInExpr(expr, te->GetIfExpr(), copyMap) || changed;
            changed = replaceInExpr(expr, te->GetThenExpr(), copyMap) || changed;
            changed = replaceInExpr(expr, te->GetElseExpr(), copyMap) || changed;
            changed = tryReplaceRef(te, te->GetIfExpr(), copyMap) || changed;
            changed = tryReplaceRef(te, te->GetThenExpr(), copyMap) || changed;
            changed = tryReplaceRef(te, te->GetElseExpr(), copyMap) || changed;
        } else if (auto* concat = dynamic_cast<XCConcat*>(expr)) {
            // 递归处理并尝试在元素上替换
            for (auto* e : concat->GetElements()) {
                if (!e) continue;
                changed = replaceInExpr(expr, e, copyMap) || changed;
                changed = tryReplaceRef(concat, e, copyMap) || changed;
            }
        } else if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
            changed = tryReplaceRef(parent_node, ref, copyMap) || changed;
        }

        return changed;
    }

    // 尝试替换一个子表达式 ref 为映射表达式
    bool tryReplaceRef(XCNode* parent, XCExpr* child,
                       std::shared_ptr<std::unordered_map<const void*, XCExpr*>> copyMap) {
        if (!child) return false;
        auto* ref = dynamic_cast<XCRefExpr*>(child);
        if (!ref) return false;
        const void* tgt = ref->GetTarget();
        if (!tgt) return false;
        auto it = copyMap->find(tgt);
        if (it == copyMap->end()) return false;
        auto* newExpr = static_cast<XCExpr*>(it->second->Copy());
        return replaceInParent(child, newExpr, parent);
    }

    // 替换表达式的工具方法：根据父节点类型执行 child 替换
    bool replaceInParent(XCExpr* oldExpr, XCExpr* newExpr, XCNode* parent) {
        if (!parent || !oldExpr || !newExpr) return false;

        if (auto* bin = dynamic_cast<XCBinary*>(parent)) {
            if (bin->GetLeft() == oldExpr) { bin->SetLeft(newExpr); return true; }
            if (bin->GetRight() == oldExpr) { bin->SetRight(newExpr); return true; }
            return false;
        }
        if (auto* un = dynamic_cast<XCUnary*>(parent)) {
            if (un->GetArg() == oldExpr) { un->SetArg(newExpr); return true; }
            return false;
        }
        if (auto* te = dynamic_cast<XCTernary*>(parent)) {
            if (te->GetIfExpr() == oldExpr) { te->SetIfExpr(newExpr); return true; }
            if (te->GetThenExpr() == oldExpr) { te->SetThenExpr(newExpr); return true; }
            if (te->GetElseExpr() == oldExpr) { te->SetElseExpr(newExpr); return true; }
            return false;
        }
        // XCConcat / XCIndexedExpr：尝试使用通用 ReplaceExpr
        if (auto* concat = dynamic_cast<XCConcat*>(parent)) {
            concat->ReplaceExpr(oldExpr, newExpr);
            return true;
        }
        if (auto* idx = dynamic_cast<XCIndexedExpr*>(parent)) {
            idx->ReplaceExpr(oldExpr, newExpr);
            return true;
        }
        if (auto* ba = dynamic_cast<XCBlockingAssign*>(parent)) {
            if (ba->GetRight() == oldExpr) { ba->SetRight(newExpr); return true; }
            if (ba->GetLeft() == oldExpr) { ba->SetLeft(newExpr); return true; }
            return false;
        }
        if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(parent)) {
            if (nba->GetRight() == oldExpr) { nba->SetRight(newExpr); return true; }
            if (nba->GetLeft() == oldExpr) { nba->SetLeft(newExpr); return true; }
            return false;
        }
        if (auto* ca = dynamic_cast<XCAssign*>(parent)) {
            if (ca->GetRight() == oldExpr) { ca->SetRight(newExpr); return true; }
            if (ca->GetLeft() == oldExpr) { ca->SetLeft(newExpr); return true; }
            return false;
        }
        if (auto* ifelse = dynamic_cast<XCIfElse*>(parent)) {
            if (ifelse->GetIfExpr() == oldExpr) { ifelse->SetIfExpr(newExpr); return true; }
            return false;
        }
        // 兜底：父节点若支持 ReplaceExpr
        if (auto* block = dynamic_cast<XCBeginEnd*>(parent)) {
            block->ReplaceExpr(oldExpr, newExpr);
            return true;
        }
        return false;
    }

    
    
    
    };

}