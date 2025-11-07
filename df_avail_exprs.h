#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"

namespace df {
using namespace frontend::xcdb;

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

inline void normalizeBinary(XCBinary* b, ExprKey& key) {
    // 可选：对交换律 +/ * 做操作数排序
}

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

// 收集表达式中使用的所有变量（操作数）
inline void getExprOperands(const ExprKey& ek, std::unordered_set<const void*>& operands) {
    for (auto* op : ek.operands) {
        operands.insert(op);
    }
}

// 检查表达式是否包含某个变量作为操作数
inline bool exprUsesVar(const ExprKey& ek, const void* var) {
    for (auto* op : ek.operands) {
        if (op == var) return true;
    }
    return false;
}

// 收集CFG中所有表达式（ALL_EXPR）
inline void collectAllExprs(const CFG& cfg, 
                           std::unordered_set<ExprKey, ExprKeyHash>& allExprs) {
    allExprs.clear();
    
    // 遍历所有基本块
    for (auto& bb : cfg.blocks) {
        // 遍历基本块中的所有语句
        for (auto& sref : bb->stmts) {
            XCStmt* stmt = nullptr;
            if (sref.stmt->IsStmt()) {
                stmt = sref.stmt->AsStmt();
            }
            if (!stmt) continue;
            
            // 收集赋值语句右值表达式
            if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
                ExprKey key{};
                if (toExprKey(ba->GetRight(), key)) {
                    allExprs.insert(key);
                }
            } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
                ExprKey key{};
                if (toExprKey(nba->GetRight(), key)) {
                    allExprs.insert(key);
                }
            } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
                ExprKey key{};
                if (toExprKey(ca->GetRight(), key)) {
                    allExprs.insert(key);
                }
            } else if (auto* force = dynamic_cast<XCForce*>(stmt)) {
                ExprKey key{};
                if (toExprKey(force->GetRight(), key)) {
                    allExprs.insert(key);
                }
            }
            
            // 收集条件表达式中的赋值语句（if、while等）
            if (auto* ifelse = dynamic_cast<XCIfElse*>(stmt)) {
                if (auto* cond = ifelse->GetIfExpr()) {
                    ExprKey key{};
                    if (toExprKey(cond, key)) {
                        allExprs.insert(key);
                    }
                }
            } else if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
                if (auto* cond = wh->GetCondition()) {
                    ExprKey key{};
                    if (toExprKey(cond, key)) {
                        allExprs.insert(key);
                    }
                }
            }
        }
    }
}

// 计算基本块的GEN和KILL集合
// 需要先收集所有表达式（ALL_EXPR），然后计算每个基本块的GEN和KILL
inline void computeGenKillAE(BasicBlock& bb, 
                             typename Solver<ExprKey,ExprKeyHash>::State& S,
                             const std::unordered_set<ExprKey, ExprKeyHash>& allExprs) {
    S.GEN.clear();
    S.KILL.clear();
    
    // 第一步：收集本块中改变的所有变量(待完善)
    std::unordered_set<const void*> changedVarsInBlock;
    for (auto& sref : bb.stmts) {
        if(sref.stmt->IsStmt()){
            XCStmt* stmt = sref.stmt->AsStmt();
            // 收集定义的变量
            if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
                if (auto v = pickDefinedVar(ba->GetLeft())) {
                    changedVarsInBlock.insert(v);
                }
            } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
                if (auto v = pickDefinedVar(nba->GetLeft())) {
                    changedVarsInBlock.insert(v);
                }
            } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
                if (auto v = pickDefinedVar(ca->GetLeft())) {
                    changedVarsInBlock.insert(v);
                }
            } else if (auto* force = dynamic_cast<XCForce*>(stmt)) {
                if (auto v = pickDefinedVar(force->GetLeft())) {
                    changedVarsInBlock.insert(v);
                }
            }

        }else if(sref.stmt->IsFor()){
            XCFor* forStmt = sref.stmt->AsFor();
            if (auto* cond = forStmt->GetCondition()) {
                std::cout<<"遇到 for 条件语句需要完善(其改变了变量值): "<<cond->GetPrettyPrintedString()<<std::endl;
                exit(-1);
            }

        }
        
    }
    
    // 第二步：计算KILL(B)
    // KILL(B) = 所有表达式中，操作数包含changedVarsInBlock中变量的表达式
    for (const auto& expr : allExprs) {
        // 检查表达式的操作数是否包含被定义的变量
        for (auto* var : expr.operands) {
            if (changedVarsInBlock.count(var)) {
                // 表达式的操作数包含被定义的变量，该表达式被杀死
                S.KILL.insert(expr);
                break;
            }
        }
    }
    
    // 第三步：计算GEN(B)（按语句顺序，先杀死再生成）
    std::unordered_set<ExprKey, ExprKeyHash> generated;  // 临时集合，跟踪生成的表达式
    
    // 按顺序遍历基本块中的语句
    for (auto& sref : bb.stmts) {
        XCStmt* stmt = nullptr;
        if (sref.stmt->IsStmt()) {
            stmt = sref.stmt->AsStmt();
        }
        if (!stmt) continue;
        
        // 杀死阶段：如果语句定义变量v，从generated中移除所有操作数含v的表达式
        const void* defVar = nullptr;
        if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
            defVar = pickDefinedVar(ba->GetLeft());
        } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
            defVar = pickDefinedVar(nba->GetLeft());
        } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
            defVar = pickDefinedVar(ca->GetLeft());
        } else if (auto* force = dynamic_cast<XCForce*>(stmt)) {
            defVar = pickDefinedVar(force->GetLeft());
        }
        
        if (defVar) {
            // 从generated中移除所有操作数包含defVar的表达式
            for (auto it = generated.begin(); it != generated.end();) {
                if (exprUsesVar(*it, defVar)) {
                    it = generated.erase(it);
                } else {
                    ++it;
                }
            }
        }
        
        // 生成阶段：如果语句计算表达式e，且e未被后续杀死，添加到generated
        ExprKey exprKey{};
        bool hasExpr = false;
        if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) {
            hasExpr = toExprKey(ba->GetRight(), exprKey);
        } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) {
            hasExpr = toExprKey(nba->GetRight(), exprKey);
        } else if (auto* ca = dynamic_cast<XCAssign*>(stmt)) {
            hasExpr = toExprKey(ca->GetRight(), exprKey);
        }
        
        if (hasExpr) {
            // 生成阶段：直接添加表达式到generated
            // 如果表达式的操作数在后续语句中被定义，会在后续迭代的杀死阶段被移除
            generated.insert(exprKey);
        }
    }
    
    // 最终：GEN(B) = generated（那些存活到块末尾的表达式）
    S.GEN = generated;
}

// —— 交 meet 的转移：OUT = GEN ∪ (IN - KILL)
//     这里 KILL 通过“是否依赖被定义变量”动态计算
inline std::unordered_set<ExprKey,ExprKeyHash>
transferAE(const std::unordered_set<ExprKey,ExprKeyHash>& IN,
           const std::unordered_set<ExprKey,ExprKeyHash>& GEN,
           const std::unordered_set<const void*>& killedVars) {
    auto OUT = GEN;
    auto killed = [&](const ExprKey& ek)->bool{
        for (auto *v : ek.operands) if (killedVars.count(v)) return true;
        return false;
    };
    for (auto &e : IN) if (!killed(e)) OUT.insert(e);
    return OUT;
}

} // namespace df