#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_design.h"
#include <unordered_set>

using namespace frontend::xcdb;
using namespace df;




// 收集一条赋值里的 LHS “被定义对象”
// 参考 df_live_vars.h 中的 LVGetBaseVar 实现，确保能处理各种表达式类型
inline const void* pickDefinedVar(XCExpr* lval) {
    if (!lval) return nullptr;

    // 1) XCSelectedName：obj.field 这种结构体/类成员访问
    //    例如：obj.field[i] = value，prefix 是 obj.field
    if (auto *sel = dynamic_cast<XCSelectedName*>(lval)) {
        return sel->GetTarget();
    }
    if (auto *sel2 = dynamic_cast<experimental::XCSelectedNameV2*>(lval)) {
        return sel2->GetTarget();
    }

    // 2) 典型：XCRefExpr 指到 XCBaseSig/XCVar
    if (auto *ref = dynamic_cast<XCRefExpr*>(lval)) {
        return ref->GetTarget();
    }

    // 3) 数组索引表达式：arr[i] = value 视为对 arr 的定义（保守方法）
    //    递归处理前缀，支持以下情况：
    //    - arr[i] -> prefix 是 XCRefExpr (arr)
    //    - arr[i][j] -> prefix 是另一个 XCIndexedExpr (arr[i])
    //    - obj.field[i] -> prefix 是 XCSelectedName (obj.field)
    if (auto *idx = dynamic_cast<XCIndexedExpr*>(lval)) {
        if (auto *prefix = idx->GetPrefix()) {
            return pickDefinedVar(prefix);  // 递归处理前缀
        }
    }

    return nullptr;
}
    
    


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

// 收集表达式中的所有变量引用（使用Visitor模式）
inline void collectVarRefs(XCExpr* expr, std::unordered_set<const void*>& vars) {
    if (!expr) return;
    
    // 使用 Visitor 模式收集变量引用
    struct VarRefVisitor : public XCVisitor {
        std::unordered_set<const void*>& vars;
        VarRefVisitor(std::unordered_set<const void*>& v) : vars(v) {}
        
        void VisitXCRefExpr(XCRefExpr* node) override {
            if (auto* tgt = node->GetTarget()) {
                vars.insert(tgt);
            }
        }
        
        void VisitXCSelectedName(XCSelectedName* node) override {
            if (auto* tgt = node->GetTarget()) {
                vars.insert(tgt);
            }
            TraverseXCSelectedName(node);
        }
        
        void VisitXCSelectedNameV2(experimental::XCSelectedNameV2* node) override {
            if (auto* tgt = node->GetTarget()) {
                vars.insert(tgt);
            }
            TraverseXCSelectedNameV2(node);
        }
        
        void VisitXCIndexedExpr(XCIndexedExpr* node) override {
            // 收集数组基变量（如 arr[i] 中的 arr）
            if (auto* prefix = node->GetPrefix()) {
                prefix->Accept(*this);
            }
            // 收集索引表达式中的变量（如 arr[i] 中的 i）
            const auto& indexes = node->GetIndexes();
            for (XCExpr* indexExpr : indexes) {
                if (indexExpr) {
                    indexExpr->Accept(*this);
                }
            }
        }
        
        void VisitXCConcat(XCConcat* node) override {
            // 收集连接表达式中的所有变量
            for (XCExpr* elem : node->GetElements()) {
                if (elem) {
                    elem->Accept(*this);
                }
            }
        }
        
        void VisitXCBinary(XCBinary* node) override {
            // 递归处理左右操作数
            if (auto* left = node->GetLeft()) {
                left->Accept(*this);
            }
            if (auto* right = node->GetRight()) {
                right->Accept(*this);
            }
        }
        
        void VisitXCUnary(XCUnary* node) override {
            // 递归处理操作数
            if (auto* arg = node->GetArg()) {
                arg->Accept(*this);
            }
        }
        
        void VisitXCTernary(XCTernary* node) override {
            // 递归处理所有分支
            if (auto* ifExpr = node->GetIfExpr()) {
                ifExpr->Accept(*this);
            }
            if (auto* thenExpr = node->GetThenExpr()) {
                thenExpr->Accept(*this);
            }
            if (auto* elseExpr = node->GetElseExpr()) {
                elseExpr->Accept(*this);
            }
        }
    };
    
    VarRefVisitor visitor(vars);
    expr->Accept(visitor);
}

// 通用的函数：从AST节点收集所有变量（包括引用和赋值）
// 参数：
//   node: AST节点（可以是 XCStmt 或 XCExpr）
//   vars: 输出参数，收集到的所有变量
// 功能：
//   1. 收集所有引用的变量（use）
//   2. 收集所有定义的变量（def）
//   3. 处理各种场景（赋值、索引、选择等）
inline void collectAllVars(XCNode* node, std::unordered_set<const void*>& vars) {
    if (!node) return;
    
    // 处理语句节点
    if (auto* stmt = dynamic_cast<XCStmt*>(node)) {
        // 1. 收集赋值语句中定义的变量
        if (auto* left = getLeftExpr(stmt)) {
            if (auto* defVar = pickDefinedVar(left)) {
                vars.insert(defVar);
            }
            // 收集左值表达式中的变量引用（如索引表达式中的变量）
            collectVarRefs(left, vars);
        }
        
        // 2. 收集赋值语句右值表达式中的变量引用
        if (auto* right = getRightExpr(stmt)) {
            collectVarRefs(right, vars);
        }
        
        // 3. 处理其他类型的语句
        // 处理 if-else 语句：收集条件表达式中的变量
        if (auto* ifElse = dynamic_cast<XCIfElse*>(stmt)) {
            if (auto* cond = ifElse->GetIfExpr()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 while 循环：收集条件表达式中的变量
        if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
            if (auto* cond = wh->GetCondition()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 do-while 循环：收集条件表达式中的变量
        if (auto* doWhile = dynamic_cast<XCDoWhile*>(stmt)) {
            if (auto* cond = doWhile->GetCondition()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 for 循环：收集条件、init和step中的变量
        if (auto* forStmt = dynamic_cast<XCFor*>(stmt)) {
            // 收集条件表达式中的变量
            if (auto* cond = forStmt->GetCondition()) {
                collectVarRefs(cond, vars);
            }
            // 收集 init 语句中的变量（包括定义和引用）
            for (auto* init : forStmt->GetInits()) {
                if (init) {
                    collectAllVars(init, vars);
                }
            }
            // 收集 step 语句中的变量（包括定义和引用）
            for (auto* step : forStmt->GetSteps()) {
                if (step) {
                    collectAllVars(step, vars);
                }
            }
        }
        
        // 处理 repeat 循环：收集条件表达式中的变量
        if (auto* repeat = dynamic_cast<XCRepeat*>(stmt)) {
            if (auto* cond = repeat->GetCondition()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 case 语句：收集条件表达式中的变量
        if (auto* caseStmt = dynamic_cast<XCCase*>(stmt)) {
            if (auto* cond = caseStmt->GetCondition()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 wait 语句：收集条件表达式中的变量
        if (auto* wait = dynamic_cast<XCWait*>(stmt)) {
            if (auto* cond = wait->GetCondition()) {
                collectVarRefs(cond, vars);
            }
        }
        
        // 处理 begin-end 块：递归处理所有子语句
        if (auto* be = dynamic_cast<XCBeginEnd*>(stmt)) {
            for (auto* subStmt : be->GetStmts()) {
                if (subStmt) {
                    collectAllVars(subStmt, vars);
                }
            }
        }
        
        // 处理 fork-join 块：递归处理所有子语句
        if (auto* fj = dynamic_cast<XCForkJoin*>(stmt)) {
            for (auto* subStmt : fj->GetStmts()) {
                if (subStmt) {
                    collectAllVars(subStmt, vars);
                }
            }
        }
        
        // 处理事件控制语句：收集事件列表中的变量
        if (auto* eventCtrl = dynamic_cast<XCEventControl*>(stmt)) {
            const auto& sens = eventCtrl->GetSens();
            for (XCExpr* sensExpr : sens) {
                if (sensExpr) {
                    collectVarRefs(sensExpr, vars);
                }
            }
        }
        
        // 处理延迟控制语句：收集延迟表达式中的变量
        if (auto* delayCtrl = dynamic_cast<XCDelayControl*>(stmt)) {
            if (auto* delay = delayCtrl->GetDelay()) {
                collectVarRefs(delay, vars);
            }
        }
        
        // 处理任务调用：收集参数表达式中的变量
        if (auto* taskCall = dynamic_cast<XCTaskCall*>(stmt)) {
            // 这里可以扩展收集任务调用的参数
            // 具体实现取决于 XCTaskCall 的接口
        }
        
        // 处理系统任务调用：收集参数表达式中的变量
        if (auto* sysTaskCall = dynamic_cast<XCSysTaskCall*>(stmt)) {
            // 这里可以扩展收集系统任务调用的参数
            // 具体实现取决于 XCSysTaskCall 的接口
        }
    }
    // 处理表达式节点
    else if (auto* expr = dynamic_cast<XCExpr*>(node)) {
        // 直接收集表达式中的所有变量引用
        collectVarRefs(expr, vars);
    }
}

// 便捷函数：只收集引用的变量（不收集定义的变量）
inline void collectVarRefsOnly(XCNode* node, std::unordered_set<const void*>& vars) {
    if (!node) return;
    
    if (auto* stmt = dynamic_cast<XCStmt*>(node)) {
        // 收集右值表达式中的变量引用
        if (auto* right = getRightExpr(stmt)) {
            collectVarRefs(right, vars);
        }
        
        // 收集左值索引表达式中的变量引用（如 arr[i] 中的 i）
        if (auto* left = getLeftExpr(stmt)) {
            if (auto* indexed = dynamic_cast<XCIndexedExpr*>(left)) {
                // 收集索引表达式中的变量
                const auto& indexes = indexed->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        collectVarRefs(indexExpr, vars);
                    }
                }
            }
        }
        
        // 处理其他语句类型（条件表达式等）
        if (auto* ifElse = dynamic_cast<XCIfElse*>(stmt)) {
            if (auto* cond = ifElse->GetIfExpr()) {
                collectVarRefs(cond, vars);
            }
        }
        // ... 其他语句类型的处理类似
    } else if (auto* expr = dynamic_cast<XCExpr*>(node)) {
        collectVarRefs(expr, vars);
    }
}

// 收集module级别的全局变量
// 全局变量是指定义在 module 层面，而不是在任何 process 或其子 scope 中的变量
inline void collectGlobalVars(XCModule* mod, std::unordered_set<const void*>& globalVars) {
    if (!mod) return;
    
    // 收集module scope中定义的所有信号/变量
    const auto& sigs = mod->GetSigs();
    for (auto* sig : sigs) {
        if (!sig) continue;
        
        // 检查变量是否定义在module级别（不在任何process中）
        XCScope* varScope = nullptr;
        if (auto* baseSig = dynamic_cast<XCBaseSig*>(sig)) {
            varScope = baseSig->GetUpperScope();
        } else if (auto* node = dynamic_cast<XCNode*>(sig)) {
            varScope = node->GetUpperScope();
        }
        
        if (!varScope) continue;
        
        // 检查是否定义在module级别（不是在任何process的scope中）
        bool isGlobal = true;
        XCScope* current = varScope;
        while (current) {
            // 如果向上遍历到module，说明是全局变量
            if (dynamic_cast<XCModule*>(current)) {
                // 检查是否在任何process的scope中
                // 遍历所有process，检查变量是否在process scope或其子scope中
                for (auto* proc : mod->GetProcesses()) {
                    if (!proc) continue;
                    XCBlock* procScope = nullptr;
                    if (auto* procStmt = proc->GetStmt()) {
                        if (auto* be = dynamic_cast<XCBeginEnd*>(procStmt)) {
                            procScope = be->GetBlockScope();
                        }
                    }
                    if (!procScope) continue;
                    
                    // 检查变量是否在process scope或其子scope中
                    XCScope* checkScope = varScope;
                    while (checkScope) {
                        if (checkScope == procScope) {
                            isGlobal = false;
                            break;
                        }
                        checkScope = checkScope->GetUpperScope();
                    }
                    if (!isGlobal) break;
                }
                break;
            }
            current = current->GetUpperScope();
        }
        
        if (isGlobal) {
            globalVars.insert(sig);
        }
    }
}

// 检查变量是否是全局变量（使用预收集的全局变量集合）
// 这个函数比原来的实现更高效，因为不需要每次都遍历scope
inline bool isGlobalVariable(const void* var, const std::unordered_set<const void*>& globalVars) {
    if (!var) return false;
    return globalVars.count(var) > 0;
}

// 输入统一为 XCNode*，递归遍历所有子节点收集被赋值的变量
inline void collectDefinedVars(XCNode* node, std::unordered_set<const void*>& vars) {
    if (!node) return;
    
    // 处理语句节点
    if (auto* stmt = dynamic_cast<XCStmt*>(node)) {
        // 收集赋值语句中定义的变量
        if (auto* left = getLeftExpr(stmt)) {
            if (auto* defVar = pickDefinedVar(left)) {
                vars.insert(defVar);
            }
        }
        
        // 处理 for 循环：递归处理 init、step 和循环体
        if (auto* forStmt = dynamic_cast<XCFor*>(stmt)) {
            // 收集 init 语句中定义的变量
            for (auto* init : forStmt->GetInits()) {
                if (init) {
                    collectDefinedVars(init, vars);
                }
            }
            // 收集 step 语句中定义的变量
            for (auto* step : forStmt->GetSteps()) {
                if (step) {
                    collectDefinedVars(step, vars);
                }
            }
            // 递归处理循环体
            if (auto* body = forStmt->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 if-else 语句：递归处理 then 和 else 子语句
        if (auto* ifElse = dynamic_cast<XCIfElse*>(stmt)) {
            if (auto* thenStmt = ifElse->GetThenStmt()) {
                collectDefinedVars(thenStmt, vars);
            }
            if (auto* elseStmt = ifElse->GetElseStmt()) {
                collectDefinedVars(elseStmt, vars);
            }
        }
        
        // 处理 while 循环：递归处理循环体
        if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
            if (auto* body = wh->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 do-while 循环：递归处理循环体
        if (auto* doWhile = dynamic_cast<XCDoWhile*>(stmt)) {
            if (auto* body = doWhile->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 repeat 循环：递归处理循环体
        if (auto* repeat = dynamic_cast<XCRepeat*>(stmt)) {
            if (auto* body = repeat->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 foreach 循环：递归处理循环体
        if (auto* foreach = dynamic_cast<XCForeach*>(stmt)) {
            if (auto* body = foreach->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 forever 循环：递归处理循环体
        if (auto* forever = dynamic_cast<XCForever*>(stmt)) {
            if (auto* body = forever->GetBody()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理 case 语句：递归处理所有分支
        if (auto* caseStmt = dynamic_cast<XCCase*>(stmt)) {
            // 这里需要根据 XCCase 的接口来获取所有分支
            // 具体实现取决于 XCCase 的接口
        }
        
        // 处理 begin-end 块：递归处理所有子语句
        if (auto* be = dynamic_cast<XCBeginEnd*>(stmt)) {
            for (auto* subStmt : be->GetStmts()) {
                if (subStmt) {
                    collectDefinedVars(subStmt, vars);
                }
            }
        }
        
        // 处理 fork-join 块：递归处理所有子语句
        if (auto* fj = dynamic_cast<XCForkJoin*>(stmt)) {
            for (auto* subStmt : fj->GetStmts()) {
                if (subStmt) {
                    collectDefinedVars(subStmt, vars);
                }
            }
        }
        
        // 处理事件控制语句：递归处理内部语句
        if (auto* eventCtrl = dynamic_cast<XCEventControl*>(stmt)) {
            if (auto* body = eventCtrl->GetStmt()) {
                collectDefinedVars(body, vars);
            }
        }
        
        // 处理延迟控制语句：递归处理内部语句
        if (auto* delayCtrl = dynamic_cast<XCDelayControl*>(stmt)) {
            if (auto* body = delayCtrl->GetStmt()) {
                collectDefinedVars(body, vars);
            }
        }
    }
    // 表达式节点不定义变量，只引用变量，所以不需要处理
}

