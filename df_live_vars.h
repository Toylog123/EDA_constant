#pragma once

#include <unordered_set>
#include"df_reaching_defs.h"
#include "df_framework.h"                  // BasicBlock / Solver / pickDefinedVar(...)
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/api/xc_visitor.h"

namespace df {
using namespace frontend::xcdb;

// =========================
// 变量引用在 LV 里的表示
// =========================
struct VarRef {
    const void* var;
    bool operator==(const VarRef& o) const { return var == o.var; }
    void dump(std::ostream& os) const {
        os << "LV:";
        // 先将 const void* 转换为 const XCNode*，然后进行类型检查
        const XCNode* node = static_cast<const XCNode*>(var);
        if (node) {
            // 获取作用域信息
            std::string scopeInfo = getVarScopeInfo(var);
            
            // 尝试转换为具体类型并打印
            if (const XCVar* var_t = dynamic_cast<const XCVar*>(node)) {
                os << "(XCVar: " << var_t->GetPrettyPrintedString();
            } else if (const XCBaseSig* base_sig = dynamic_cast<const XCBaseSig*>(node)) {
                // 处理其他 XCBaseSig 派生类（如 XCNet 等）
                os << "(XCBaseSig: " << base_sig->GetPrettyPrintedString();
            } else {
                // 兜底：如果是 XCNode 类型，也能打印
                os << "(XCNode: " << node->GetPrettyPrintedString();
            }
            
            // 添加作用域信息
            if (!scopeInfo.empty()) {
                os << " [scope: " << scopeInfo << "]";
            }
            os << ")";
        } else {
            // 如果无法转换，显示指针地址
            os << "(var: @" << var << ")";
        }
    }
};

struct VarHash {
    size_t operator()(const VarRef& v) const {
        return std::hash<const void*>()(v.var);
    }
};

// ------------------------------------------------------------
// 能把 “h[i] / h[j+1] / h[0]” 这种都还原成同一个基变量 h
// 这里故意写得很保守，只识别我们确定存在的几种表达式
// ------------------------------------------------------------
inline const void* LVGetBaseVar(XCExpr* e) {
    if (!e) return nullptr;

    // 1) a.b 这类选名
    if (auto* sel = dynamic_cast<XCSelectedName*>(e)) {
        return sel->GetTarget();
    }
    if (auto* sel2 = dynamic_cast<experimental::XCSelectedNameV2*>(e)) {
        return sel2->GetTarget();
    }

    // 2) 单纯引用
    if (auto* ref = dynamic_cast<XCRefExpr*>(e)) {
        return ref->GetTarget();
    }

    // 3) 下标：往上爬前缀
    if (auto* idx = dynamic_cast<XCIndexedExpr*>(e)) {
        return LVGetBaseVar(idx->GetPrefix());
    }

    return nullptr;
}

// ============================================================
// 一个小 visitor：凡是走到“引用一个变量”的地方就记到 out_ 里
// 其它一律交给官方的 Traverse... 去往下走
// ============================================================
class LVUseVisitor : public XCVisitor {
public:
    explicit LVUseVisitor(std::unordered_set<VarRef,VarHash>& out)
        : out_(out) {}

    // 基础表达式
    void VisitXCExpr(XCExpr* node) override {
        // 默认：什么都不干，直接往下走
        TraverseXCExpr(node);
    }

    // 单纯的变量引用
    void VisitXCRefExpr(XCRefExpr* node) override {
        if (auto tgt = node->GetTarget()) {
            out_.insert({tgt});
        }
        // 引用下面一般就没子节点了，不用再 Traverse
    }

    // a.b 这种
    void VisitXCSelectedName(XCSelectedName* node) override {
        if (auto tgt = node->GetTarget()) {
            out_.insert({tgt});
        }
        // 它可能还有前缀，官方已经写好 Traverse 了
        TraverseXCSelectedName(node);
    }

    void VisitXCSelectedNameV2(experimental::XCSelectedNameV2* node) override {
        if (auto tgt = node->GetTarget()) {
            out_.insert({tgt});
        }
        TraverseXCSelectedNameV2(node);
    }

    // h[i] 这种：既要把 "h" 记作 use，还要扫 index 里的表达式
    void VisitXCIndexedExpr(XCIndexedExpr* node) override {
        if (auto* prefix = node->GetPrefix()) {
            if (auto base = LVGetBaseVar(prefix)) {
                // 这是个"读数组元素" → 等价于"读这整个数组"
                out_.insert({base});
            }
        }
        // 显式处理索引表达式：确保索引变量被收集
        // 例如：h[i] 中的 i 应该被收集为活跃变量
        const auto& indexes = node->GetIndexes();
        for (XCExpr* indexExpr : indexes) {
            if (indexExpr) {
                // 递归访问索引表达式，收集其中的变量（如 i 在 h[i] 中）
                indexExpr->Accept(*this);
            }
        }
        // prefix 也交给官方遍历（以防万一有嵌套情况）
        TraverseXCIndexedExpr(node);
    }

    // void VisitXCWhile(XCWhile* node) override {
    //     if (auto* cond = node->GetCondition()) {
    //         cond->Accept(*this);
    //     }
    //     // TraverseXCWhile(node);
    // }

    

private:
    std::unordered_set<VarRef,VarHash>& out_;
};

// ============================================================
// 把“一个表达式里面用到的变量”收集出来
// ============================================================
inline void collectVarsInExpr(XCExpr* e,
                              std::unordered_set<VarRef,VarHash>& out) {
    if (!e) return;
    LVUseVisitor vis(out);
    e->Accept(vis);
}

// ============================================================
// 把“一个语句（包括它的子语句/子表达式）里面用到的变量”收集出来
// 注意：只收集被使用的变量（use），不收集被赋值的变量（def）
// 例如：a = b + c，只收集 b 和 c，不收集 a
// 存在条件判断的（例如if, while, for, repeat, foreach, case, 等），只收集条件表达式中的变量，不收while循环体,等其他子语句中的变量
// ============================================================
inline void collectUsesFromStmt(XCStmt* st,
                                std::unordered_set<VarRef,VarHash>& uses) {
    if (!st) return;
    // LVUseVisitor vis(uses);
    // st->Accept(vis);
    // return;
    // 对于赋值语句，只收集右值表达式中的变量，以及左值索引表达式中的变量
    // 不收集被赋值的变量本身
    if (auto* ba = dynamic_cast<XCBlockingAssign*>(st)) {
        // 收集右值表达式中的变量
        if (auto* right = ba->GetRight()) {
            collectVarsInExpr(right, uses);
        }
        // 收集左值索引表达式中的变量（如 h[i] 中的 i）
        // 对于部分写（如 h[i] = ...），索引变量 i 应该被收集
        if (auto* left = ba->GetLeft()) {
            if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
                // 收集索引表达式中的变量（如 h[i] 中的 i）
                const auto& indexes = idx->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        collectVarsInExpr(indexExpr, uses);
                    }
                }
                // 对于部分写，基变量 h 应该被收集（因为需要读取数组元素）
                // if (auto* prefix = idx->GetPrefix()) {
                //     if (auto base = LVGetBaseVar(prefix)) {
                //         uses.insert({base});
                //     }
                // }
            }
        }
    } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(st)) {
        // 收集右值表达式中的变量
        if (auto* right = nba->GetRight()) {
            collectVarsInExpr(right, uses);
        }
        // 收集左值索引表达式中的变量
        if (auto* left = nba->GetLeft()) {
            if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
                const auto& indexes = idx->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        collectVarsInExpr(indexExpr, uses);
                    }
                }
                // // 对于部分写，基变量应该被收集
                // if (auto* prefix = idx->GetPrefix()) {
                //     if (auto base = LVGetBaseVar(prefix)) {
                //         uses.insert({base});
                //     }
                // }
            }
        }
    } else if (auto* ca = dynamic_cast<XCAssign*>(st)) {
        // 收集右值表达式中的变量
        if (auto* right = ca->GetRight()) {
            collectVarsInExpr(right, uses);
        }
        // 收集左值索引表达式中的变量
        if (auto* left = ca->GetLeft()) {
            if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
                const auto& indexes = idx->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        collectVarsInExpr(indexExpr, uses);
                    }
                }
                // 对于部分写，基变量应该被收集
                // if (auto* prefix = idx->GetPrefix()) {
                //     if (auto base = LVGetBaseVar(prefix)) {
                //         uses.insert({base});
                //     }
                // }
            }
        }
    } else if (auto* force = dynamic_cast<XCForce*>(st)) {
        // 收集右值表达式中的变量
        if (auto* right = force->GetRight()) {
            collectVarsInExpr(right, uses);
        }
        // 收集左值索引表达式中的变量
        if (auto* left = force->GetLeft()) {
            if (auto* idx = dynamic_cast<XCIndexedExpr*>(left)) {
                const auto& indexes = idx->GetIndexes();
                for (XCExpr* indexExpr : indexes) {
                    if (indexExpr) {
                        collectVarsInExpr(indexExpr, uses);
                    }
                }
                // 对于部分写，基变量应该被收集
                // if (auto* prefix = idx->GetPrefix()) {
                //     if (auto base = LVGetBaseVar(prefix)) {
                //         uses.insert({base});
                //     }
                // }
            }
        }
    } else if (auto* ifelse = dynamic_cast<XCIfElse*>(st)) {
        // 对于 if 语句，只收集条件表达式中使用的变量
        if (auto* cond = ifelse->GetIfExpr()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历 then 和 else 子语句，因为子语句中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* wh = dynamic_cast<XCWhile*>(st)) {
        // 对于 while 语句，只收集条件表达式中使用的变量
        if (auto* cond = wh->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历循环体，因为循环体中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* dowhile = dynamic_cast<XCDoWhile*>(st)) {
        // 对于 do-while 语句，只收集条件表达式中使用的变量
        if (auto* cond = dowhile->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历循环体，因为循环体中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* forloop = dynamic_cast<XCFor*>(st)) {
        // 对于 for 语句，收集条件表达式、初始化语句和步进语句中使用的变量
        // 注意：for循环的init和step可能包含赋值，但我们只收集它们使用的变量
        if (auto* cond = forloop->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 遍历init和step语句，收集其中使用的变量（但不收集定义的变量）
        for (auto* init : forloop->GetInits()) {
            if (init) {
                collectUsesFromStmt(init, uses);  // 递归调用，只收集uses
            }
        }
        for (auto* step : forloop->GetSteps()) {
            if (step) {
                collectUsesFromStmt(step, uses);  // 递归调用，只收集uses
            }
        }
        // 注意：不遍历循环体，因为循环体中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* repeat = dynamic_cast<XCRepeat*>(st)) {
        // 对于 repeat 语句，只收集条件表达式中使用的变量
        if (auto* cond = repeat->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历循环体，因为循环体中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* foreach = dynamic_cast<XCForeach*>(st)) {
        // 对于 foreach 语句，收集数组表达式中使用的变量
        if (auto* array = foreach->GetArray()) {
            collectVarsInExpr(array, uses);
        }
        // 注意：不遍历循环体，因为循环体中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* case_stmt = dynamic_cast<XCCase*>(st)) {
        // 对于 case 语句，只收集条件表达式中使用的变量
        if (auto* cond = case_stmt->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历 case 项，因为 case 项中的变量使用和定义
        // 会在CFG构建时被分配到不同的基本块中处理
    } else if (auto* wait_stmt = dynamic_cast<XCWait*>(st)) {
        // 对于 wait 语句，只收集条件表达式中使用的变量
        if (auto* cond = wait_stmt->GetCondition()) {
            collectVarsInExpr(cond, uses);
        }
        // 注意：不遍历 wait 后的语句，因为该语句会在CFG构建时被分配到不同的基本块中处理
    } 
    else {
        // 对于其他语句（begin、forever等），正常遍历整个语句
        LVUseVisitor vis(uses);
        st->Accept(vis);
    }
}

// ============================================================
// 真正给 Solver 用的 GEN/KILL 计算
// backward
// ============================================================
inline void computeGenKillLV(
    BasicBlock& bb,
    typename Solver<VarRef,VarHash>::State& S)
{
    // 必须清空，solver 初始化的时候会调用你这个函数
    S.GEN.clear();
    S.KILL.clear();

    // 顺序扫 basic block 里的语句（从前往后）
    // 顺序扫描的逻辑更简单：只要变量不在KILL中，且被使用，就加入GEN
    for (auto it = bb.stmts.begin(); it != bb.stmts.end(); ++it) {
        if (it->stmt->IsStmt()){
            
            XCStmt* st = it->stmt->AsStmt();
            if (!st) continue;

            // 1) 先把"这条语句里使用的所有变量"收出来
            std::unordered_set<VarRef,VarHash> uses;
            collectUsesFromStmt(st, uses);
            // if(auto* a = dynamic_cast<XCWhile*>(st)){
            //     // 如果是XCWhile类型，a不为nullptr，可以在这里处理
            //     int c=1;
            // }
            // std::cout<<"step out :::stmt: "<<st->GetXCClassName()<<":"<<st->GetPrettyPrintedString()<<std::endl;
            // for(auto& u : uses) {
            //     u.dump(std::cout);
            // }
            // std::cout<<std::endl;
            // if(bb.id == 5) {
            //     std::cout<<"bb.id: "<<bb.id<<std::endl;
            // }
            // 2) 再看看它是不是“定义语句”
            const void* defVar = nullptr;
            bool isPartialWrite = false;   // h[i] = ... 这种

            if (auto* ba = dynamic_cast<XCBlockingAssign*>(st)) {
                XCExpr* lhs = ba->GetLeft();
                if (auto* idx = dynamic_cast<XCIndexedExpr*>(lhs)) {
                    // h[i] = ... → 读写 h
                    defVar = LVGetBaseVar(idx);
                    isPartialWrite = true;
                } else {
                    defVar = pickDefinedVar(lhs);   // 这个函数已经在 df_framework.h 里有了，别再重写
                    if (!defVar) {
                        defVar = LVGetBaseVar(lhs);
                    }
                }
            } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(st)) {
                XCExpr* lhs = nba->GetLeft();
                if (auto* idx = dynamic_cast<XCIndexedExpr*>(lhs)) {
                    defVar = LVGetBaseVar(idx);
                    isPartialWrite = true;
                } else {
                    defVar = pickDefinedVar(lhs);
                    if (!defVar) {
                        defVar = LVGetBaseVar(lhs);
                    }
                }
            } else if (auto* ca = dynamic_cast<XCAssign*>(st)) {
                XCExpr* lhs = ca->GetLeft();
                if (auto* idx = dynamic_cast<XCIndexedExpr*>(lhs)) {
                    defVar = LVGetBaseVar(idx);
                    isPartialWrite = true;
                } else {
                    defVar = pickDefinedVar(lhs);
                    if (!defVar) {
                        defVar = LVGetBaseVar(lhs);
                    }
                }
            } else if (auto* force = dynamic_cast<XCForce*>(st)) {
                // force 语句：force left = right，也是定义语句
                XCExpr* lhs = force->GetLeft();
                if (auto* idx = dynamic_cast<XCIndexedExpr*>(lhs)) {
                    defVar = LVGetBaseVar(idx);
                    isPartialWrite = true;
                } else {
                    defVar = pickDefinedVar(lhs);
                    if (!defVar) {
                        defVar = LVGetBaseVar(lhs);
                    }
                }
            }
            // 其它语句（if / while / begin / @(...) / #(...) / $display(...)）
            // 的 def 我们就不处理了，因为活跃变量只关心"写"
            
            // 4) 再把"用到的变量"加到 GEN 里（前提是它还没被 KILL）
            // 顺序扫描的逻辑很简单：只要变量不在KILL中，且被使用，就加入GEN
            // 如果变量在KILL中，说明它在当前语句之前已经被定义，所以不应该在GEN中
            for (const auto& u : uses) {
                //表明u不在KILL中，则加入GEN
                if (S.KILL.find(u) == S.KILL.end()) {
                    S.GEN.insert(u);
                }
            }

            // 3) 先处理 def → 影响 KILL
            // 在顺序扫描中，如果变量被定义，加入KILL集合
            // 如果变量之前在GEN中，从GEN中移除（因为它在基本块入口处不活跃）
            if (defVar) {
                VarRef d{defVar};
                S.KILL.insert(d); // 加入KILL集合
                // if (isPartialWrite) {
                //     // h[i] = ... : 既读又写
                //     // 对于部分写，基变量h既被使用（读取数组元素）又被定义（写入数组元素）
                //     // collectUsesFromStmt已经通过VisitXCIndexedExpr收集了基变量h到uses中
                //     // 所以不需要再次插入d到uses中
                //     // 注意：部分写不能把别的路径上对 h 的活跃性干掉，所以不往 KILL 里塞
                // } else {
                //     // 完整写：将变量加入KILL集合，并从GEN中移除（如果存在）
                //     // S.GEN.erase(d);  // 如果变量在GEN中，从GEN中移除
                //     S.KILL.insert(d); // 加入KILL集合
                // }
            }

            
        }
    }
}

} // namespace df
