#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_design.h"
#include <unordered_set>
#include <string>

using namespace frontend::xcdb;
namespace df{

std::string getVarScopeInfo(const void* var);

#ifndef DF_DEBUG_DEFAULT
#define DF_DEBUG_DEFAULT 0
#endif

// =======================================================
// ② 运行时开关：DF_DEBUG=1 会覆盖编译期的默认值
//    注意：这不会改 galaxsim 的命令行，只是你在 shell 里先 export 一下
// =======================================================
inline bool DF_VERBOSE() {
    const char* env = std::getenv("DF_DEBUG");
    if (env) {
        // 只要设置了 DF_DEBUG，就按环境变量来
        return std::string(env) == "1";
    }
    // 否则按编译期默认值
    return DF_DEBUG_DEFAULT != 0;
}

// 一个表达式由“运算类型 + 操作数等价类”判等（忽略交换律顺序等可以加归一化）
// 这里用指针集合作为简化标识
struct ExprKey {
    const XCNode* shape;                // 操作符/结点形状指针（如 XCBinary 的 class id + oper）
    std::vector<const void*> operands;  // 叶子变量目标
    bool operator==(const ExprKey& o) const {
        if (shape!=o.shape || operands.size()!=o.operands.size()) return false;
        for (size_t i=0;i<operands.size();++i) if (operands[i]!=o.operands[i]) return false;
        return true;
    }

    void dump(std::ostream& os) const {
        os << "AE:(" << shape->GetPrettyPrintedString() << ")";
        if (!operands.empty()) {
            os << " [operands: ";
            for (size_t i = 0; i < operands.size(); ++i) {
                if (i > 0) os << ", ";
                const void* op = operands[i];
                const XCNode* node = static_cast<const XCNode*>(op);
                if (node) {
                    // 获取变量名称和作用域信息
                    std::string scopeInfo = getVarScopeInfo(op);
                    
                    // 尝试转换为具体类型并打印
                    if (const XCVar* var_t = dynamic_cast<const XCVar*>(node)) {
                        os << var_t->GetPrettyPrintedString();
                    } else if (const XCBaseSig* base_sig = dynamic_cast<const XCBaseSig*>(node)) {
                        os << base_sig->GetPrettyPrintedString();
                    } else {
                        os << node->GetPrettyPrintedString();
                    }
                    
                    // 添加作用域信息
                    if (!scopeInfo.empty()) {
                        os << " [scope: " << scopeInfo << "]";
                    }
                } else {
                    os << "@" << op;
                }
            }
            os << "]";
        }
    }
};

struct ExprKeyHash {
    size_t operator()(const ExprKey& k) const {
        size_t h = std::hash<const void*>()(k.shape);
        for (auto*p: k.operands) h ^= (std::hash<const void*>()(p)<<1);
        return h;
    }
};


// 递归收集表达式中的操作数（变量引用）
inline void collectOperandsRecursive(XCExpr* e, std::vector<const void*>& operands) {
    if (!e) return;
    
    if (auto *ref = dynamic_cast<XCRefExpr*>(e)) {
        // 直接变量引用
        if (auto* tgt = ref->GetTarget()) {
            operands.push_back(tgt);
        }
    } else if (auto *concat = dynamic_cast<XCConcat*>(e)) {
        // 嵌套的 XCConcat：递归处理每个元素
        for (auto *elem : concat->GetElements()) {
            collectOperandsRecursive(elem, operands);
        }
    } else if (auto *b = dynamic_cast<XCBinary*>(e)) {
        // 二元表达式：递归处理左右操作数
        collectOperandsRecursive(b->GetLeft(), operands);
        collectOperandsRecursive(b->GetRight(), operands);
    } else if (auto *unary = dynamic_cast<XCUnary*>(e)) {
        // 一元表达式：递归处理操作数
        collectOperandsRecursive(unary->GetArg(), operands);
    } else if (auto *ternary = dynamic_cast<XCTernary*>(e)) {
        // 三元表达式：递归处理所有分支
        collectOperandsRecursive(ternary->GetIfExpr(), operands);
        collectOperandsRecursive(ternary->GetThenExpr(), operands);
        collectOperandsRecursive(ternary->GetElseExpr(), operands);
    } else if (auto *indexed = dynamic_cast<XCIndexedExpr*>(e)) {
        // 数组索引表达式：如 a[i]，需要同时收集数组名 a 和索引表达式 i
        // 1. 处理前缀（数组名 a）
        if (auto* prefix = indexed->GetPrefix()) {
            collectOperandsRecursive(prefix, operands);
        }
        // 2. 递归处理所有索引表达式（如 i）
        const auto& indexes = indexed->GetIndexes();
        for (XCExpr* indexExpr : indexes) {
            if (indexExpr) {
                collectOperandsRecursive(indexExpr, operands);
            }
        }
    } 
    // 对于其他类型的表达式，暂时跳过（可以后续扩展）
}

// 将表达式转换为 ExprKey，用于可用表达式分析
// 支持：二元表达式（+、-、*、/等）、连接表达式（{a,b,c}）、一元表达式（!、~等）、三元表达式（a?b:c）
// 返回值：true 表示成功识别并转换，false 表示不支持的表达式类型
inline bool toExprKey(XCExpr* e, ExprKey& out) {
    if (!e) return false;
    
    // 二元表达式：如 a+b, a*b, (a+b)*c 等
    if (auto *b = dynamic_cast<XCBinary*>(e)) {
        out.shape = b; // 简化：直接以节点地址作"形状"；更稳妥可用 (GetClassId, oper)
        // 递归收集所有操作数（包括嵌套的表达式，如 (a+b)+c）
        collectOperandsRecursive(b, out.operands);
        return true;
    } 
    // 连接表达式：如 {a, b, c}, {a, {b, c}} 等（支持嵌套）
    else if (auto *concat = dynamic_cast<XCConcat*>(e)) {
        out.shape = concat;
        // 递归收集所有操作数（包括嵌套的 XCConcat）
        collectOperandsRecursive(concat, out.operands);
        return true;
    } 
    // 一元表达式：如 !a, ~b, -c 等
    else if (auto *unary = dynamic_cast<XCUnary*>(e)) {
        out.shape = unary;
        // 递归收集所有操作数（包括嵌套的表达式）
        collectOperandsRecursive(unary, out.operands);
        return true;
    } 
    // 三元表达式：如 a ? b : c
    else if (auto *ternary = dynamic_cast<XCTernary*>(e)) {
        out.shape = ternary;
        // 递归收集所有操作数（包括嵌套的表达式）
        collectOperandsRecursive(ternary, out.operands);
        return true;
    }

    // 不支持的表达式类型
    return false;
}



// 辅助函数：获取作用域路径字符串（用于调试输出）
inline std::string getScopePath(const XCScope* scope) {
    if (!scope) return "<no-scope>";
    
    std::vector<std::string> path;
    const XCScope* current = scope;
    int depth = 0;
    const int MAX_DEPTH = 5;  // 限制最大深度，避免输出过长
    
    // 从当前作用域向上遍历到根作用域
    while (current && depth < MAX_DEPTH) {
        std::string scopeName;
        
        // 优先尝试使用 GetName() 获取 Block 的名字
        const STRING::StrID& name = current->GetName();
        // 检查名字是否有效（通过比较或转换为字符串）
        STRING::StrID emptyId;  // 默认构造的空 StrID
        if (name != emptyId) {
            // 使用 PrintVerilogIdentifier 将 StrID 转换为字符串
            // XCString 是 std::string 的别名，可以直接使用
            const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
            if (!nameStr.empty()) {
                scopeName = nameStr;
            }
        }
        
        // 如果 GetName() 没有返回有效名字，尝试使用 GetVerilogIdentifier()
        if (scopeName.empty()) {
            STRING::StrID verilogId = current->GetVerilogIdentifier();
            if (verilogId != emptyId) {
                const XCString& idStr = XCNode::PrintVerilogIdentifier(verilogId);
                if (!idStr.empty()) {
                    scopeName = idStr;
                }
            }
        }
        
        // 如果仍然没有名字，使用类名作为后备
        if (scopeName.empty()) {
            const char* className = current->GetXCClassName();
            if (className) {
                scopeName = std::string(className);
            } else {
                scopeName = "<unknown>";
            }
        }
        
        path.push_back(scopeName);
        current = current->GetUpperScope();
        depth++;
    }
    
    if (path.empty()) return "<global>";
    
    // 从根到当前作用域的顺序反转
    std::reverse(path.begin(), path.end());
    
    std::string result;
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) result += "::";
        result += path[i];
    }
    
    if (depth >= MAX_DEPTH && current) {
        result += "::...";
    }
    
    return result;
}

// 辅助函数：获取变量的作用域信息
inline std::string getVarScopeInfo(const void* var) {
    const XCNode* node = static_cast<const XCNode*>(var);
    if (!node) return "";
    
    const XCBaseSig* base_sig = dynamic_cast<const XCBaseSig*>(node);
    if (base_sig) {
        XCScope* scope = base_sig->GetUpperScope();
        if (scope) {
            return getScopePath(scope);
        }
    }
    
    // 尝试从 XCNode 获取作用域
    XCScope* scope = node->GetUpperScope();
    if (scope) {
        return getScopePath(scope);
    }
    
    return "";
}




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

struct Pass : XCListener {
    // void PostAction(XCModule* node) override { 
    //         std::cout<<node->GetXCClassName()<<"-:-"<<node->GetPrettyPrintedString()<<std::endl;
    // }

    void PostAction(XCProcess* node) override { 
            // std::cout<<node->GetXCClassName()<<"-:-"<<node->GetPrettyPrintedString()<<std::endl;
            std::cout<<node->GetXCClassName()<<"(with GetStmt):-"<<node->GetStmt()->GetPrettyPrintedString()<<std::endl;
            if(node->GetStmt()->IsBeginEndStmt()){
                for(auto* s_stmt:node->GetStmt()->AsBeginEndStmt()->GetBlockScope()->GetSigs()){
                std::cout<<"with process->GetStmt()->GetStmts():-"<<s_stmt->GetPrettyPrintedString()<<std::endl;
            }
            }
            
            // std::cout<<"GetLabelScope:\t"<<node->GetStmt()->GetLabelScope() ->GetPrettyPrintedString()<<std::endl;
    }
    void PostAction(XCExpr* node) override { 
        std::cout<<node->GetXCClassName()<<"-:\t"<<node->GetPrettyPrintedString()<<std::endl;
    }
    // void PostAction(XCStmt* node) override { 
    //     std::cout<<node->GetXCClassName()<<"::\t"<<node->GetPrettyPrintedString()<<std::endl;
    // }

//     // void PostAction(XCLibrary* node) override { 
//     //     std::cout<<node->GetXCClassName()<<"::\t"<<node->GetPrettyPrintedString()<<std::endl;
//     // }


//     // void PostAction(XCRefExpr* node) override { 
//     //     std::cout<<node->GetPrettyPrintedString()<<":"<<node->GetXCClassName()<<":"<<node->IsConstExpr()<<":"<<node->GetOrigName()<<":"<<node->GetName()<<std::endl;
//     //     // MakeEmptyStmt();
//     // }

        // void PostAction(XCScope* node) override { 
        // std::cout<<node->GetXCClassName()<<"-:\t"<<node->GetPrettyPrintedString()<<std::endl;
        // }

        // void PostAction(XCBlock* node) override {
        //     std::cout<<node->GetXCClassName()<<std::endl; 
        //     for(auto* xcp:node->GetSigs()){
        //         std::cout<<"\t"<<xcp->GetPrettyPrintedString();
        //     }
        //     std::cout<<std::endl;
        // }

//     void PostAction(XCBlock* node) override { 
//         int random_num = 100 + rand() % 900;
//         // std::cout << "[RANDOM] 三位随机数: " << random_num << std::endl;

//         std::cout<<"000"<<random_num<<"\t"<<node->GetXCClassName()<<"\tchlout:\t"<<node->GetPrettyPrintedString()<<random_num<<"\t111"<<std::endl;
        
    
} pass;

}//namespace df