
// ============================================================================
// df_reaching_defs.h - Reaching Definitions (RD) 流图分析
// ============================================================================
//
// 本文件实现了基于数据流分析的Reaching Definitions（到达定义）流图生成。
// RD流图用于确定程序中每个使用点的所有可能到达的变量定义，是常量传播、
// 复制传播等优化技术的基础。
//
// 【RD流图生成流程】
//
// 1. GEN集合计算（computeGenRD）：
//    - 遍历基本块中的每个赋值语句（阻塞赋值、非阻塞赋值、过程连续赋值等）
//    - 使用 pickDefinedVar() 提取被定义的变量（支持普通变量、数组、结构体成员等）
//    - 将每个定义记录为 Def{变量指针, 语句指针}，加入该基本块的GEN集合
//    - 对于数组元素赋值（如 h[i] = ...），定义为对数组基变量 h 的定义
//
// 2. KILL集合计算（computeKillRD）：
//    - 首先收集所有基本块中所有变量的所有定义，建立变量到定义的映射
//    - 对于每个基本块B，计算KILL[B]：所有其他基本块中对B中定义的变量的定义
//    - 例如：如果块B定义了变量x，则KILL[B]包含所有其他块中对x的定义
//
// 3. 数据流求解（由 df_framework.h 中的 Solver 执行）：
//    - 使用前向数据流分析，Meet操作是并集（Union）
//    - 迭代求解：OUT[B] = GEN[B] ∪ (IN[B] - KILL[B])
//    - 其中 IN[B] = ∪{OUT[P] | P 是 B 的前驱基本块}
//    - 使用自定义的 transferRD() 函数进行转移，特殊处理数组变量的KILL
//
// 【数组变量KILL的特殊处理】
//
// 数组变量在RD分析中面临特殊的挑战：需要区分数组元素赋值（部分写）和完整赋值。
// 例如：h[i] = x 和 h = y 是不同的操作，h[i] 不应该 KILL h[j]（当 i ≠ j 时）。
//
// 本实现通过 transferRD() 函数实现了以下特殊处理：
//
// 1. 区分数组元素赋值和完整赋值：
//    - 使用 isArrayElementWrite() 检查左值是否为 XCIndexedExpr
//    - 数组元素赋值（如 h[i] = ...）：视为对数组基变量 h 的部分写
//    - 完整赋值（如 h = ...）：视为对数组基变量 h 的完整写
//
// 2. 区分常量索引和变量索引：
//    - 常量索引（如 h[0]）：索引表达式是常量，可以精确匹配
//      * h[0] 只 KILL h[0]，不 KILL h[1] 或其他 h[i]
//      * 通过比较索引表达式的字符串表示来判断是否相同
//
//    - 变量索引（如 h[i]）：索引表达式包含变量，需要保守处理
//      * 提取索引表达式中的所有变量（如 h[i] 中的 i）
//      * 如果索引变量集合不同（如 h[i] vs h[j]），则不 KILL
//      * 如果索引变量集合相同（如 h[i] vs h[i]），需要进一步检查：
//        - 检查索引变量是否在当前基本块的GEN中被重新定义
//        - 如果索引变量被重新定义（如基本块内有 i = i+1），则不 KILL
//          （因为 i 可能变化，h[i] 可能访问不同元素）
//        - 如果索引变量未被重新定义，且索引表达式相同，则可以 KILL
//
// 3. 完整赋值 vs 数组元素赋值：
//    - 完整赋值（h = ...）会 KILL 所有对 h 的数组元素赋值（h[0], h[1], h[i] 等）
//    - 数组元素赋值（h[i] = ...）不会 KILL 完整赋值（部分写不影响完整写）
//    - 数组元素赋值之间：只有当索引匹配且索引变量未重新定义时才 KILL
//
// 【辅助函数说明】
//
// - isArrayElementWrite(): 检查是否为数组元素赋值
// - hasConstantIndex(): 检查数组索引是否为常量
// - extractIndexVars(): 从数组索引表达式中提取所有索引变量
// - areIndexVarsRedefined(): 检查索引变量是否在当前基本块中被重新定义
// - getDefLValue(): 获取定义对应的赋值语句的左值表达式
// - pickDefinedVar(): 从左值表达式中提取被定义的变量（支持嵌套结构）
//
// ============================================================================

#pragma once
#include "df_framework.h"

namespace df {
using namespace frontend::xcdb;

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

// 一个"定义"由 (变量ID, 语句指针) 唯一标识
struct Def {
    const void* var;      // 指向 XCBaseSig/XCVar 等作为"标识"
    const XCStmt* site;   // 定义出现的语句
    bool operator==(const Def& o) const { return var==o.var && site==o.site; }
    void dump(std::ostream& os) const {
        os << "RD:";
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
        os << " @ (XCStmt: " << site->GetPrettyPrintedString() << ")";
    }
};
struct DefHash {
    size_t operator()(const Def& d) const {
        return std::hash<const void*>()(d.var) ^ (std::hash<const void*>()(d.site)<<1);
    }
};

// 辅助函数：检查是否为数组元素赋值（部分写）
inline bool isArrayElementWrite(const XCExpr* lval) {
    if (!lval) return false;
    // 如果最外层是数组索引表达式，则是数组元素赋值
    return dynamic_cast<const XCIndexedExpr*>(lval) != nullptr;
}

// 辅助函数：检查数组索引是否为常量
// 如果索引是常量（如 h[0]），返回 true；如果是变量（如 h[i]），返回 false
inline bool hasConstantIndex(const XCExpr* lval) {
    if (!lval) return false;
    
    const XCIndexedExpr* idx = dynamic_cast<const XCIndexedExpr*>(lval);
    if (!idx) return false;
    
    // 检查所有索引是否都是常量
    for (auto it = idx->BeginIndex(); it != idx->EndIndex(); ++it) {
        const XCExpr* indexExpr = *it;
        if (!indexExpr) return false;
        
        // 使用 IsConstExpr 检查索引表达式是否为常量
        // 注意：这里可能需要 resolve_table，但我们可以先尝试
        if (!indexExpr->IsConstExpr(nullptr)) {
            return false; // 至少有一个索引不是常量
        }
    }
    
    return true; // 所有索引都是常量
}

// 辅助函数：从数组索引表达式中提取索引变量
// 返回所有在索引表达式中使用的变量集合
inline void extractIndexVars(const XCExpr* lval, std::unordered_set<const void*>& indexVars) {
    if (!lval) return;
    
    const XCIndexedExpr* idx = dynamic_cast<const XCIndexedExpr*>(lval);
    if (!idx) return;
    
    // 遍历所有索引表达式，递归收集变量引用
    for (auto it = idx->BeginIndex(); it != idx->EndIndex(); ++it) {
        const XCExpr* indexExpr = *it;
        if (!indexExpr) continue;
        
        // 如果索引是常量，跳过
        if (indexExpr->IsConstExpr(nullptr)) continue;
        
        // 递归收集索引表达式中的所有变量引用
        // 处理各种表达式类型
        if (auto* ref = dynamic_cast<const XCRefExpr*>(indexExpr)) {
            if (auto* tgt = ref->GetTarget()) {
                indexVars.insert(tgt);
            }
        } else if (auto* bin = dynamic_cast<const XCBinary*>(indexExpr)) {
            // 二元表达式：递归处理左右操作数
            extractIndexVars(bin->GetLeft(), indexVars);
            extractIndexVars(bin->GetRight(), indexVars);
        } else if (auto* unary = dynamic_cast<const XCUnary*>(indexExpr)) {
            // 一元表达式：递归处理操作数
            extractIndexVars(unary->GetArg(), indexVars);
        } else if (auto* ternary = dynamic_cast<const XCTernary*>(indexExpr)) {
            // 三元表达式：递归处理所有分支
            extractIndexVars(ternary->GetIfExpr(), indexVars);
            extractIndexVars(ternary->GetThenExpr(), indexVars);
            extractIndexVars(ternary->GetElseExpr(), indexVars);
        } else if (auto* indexed = dynamic_cast<const XCIndexedExpr*>(indexExpr)) {
            // 嵌套索引表达式：递归处理
            extractIndexVars(indexed, indexVars);
        }
        // 对于其他类型的表达式，暂时跳过（可以后续扩展）
    }
    
    // 递归处理前缀（如 arr[i][j]）
    if (auto* prefix = idx->GetPrefix()) {
        // 注意：这里不应该递归到前缀，因为前缀是数组本身，不是索引
        // 但如果是嵌套索引（如 arr[i][j]），我们需要处理
        if (dynamic_cast<const XCIndexedExpr*>(prefix)) {
            extractIndexVars(prefix, indexVars);
        }
    }
}

// 辅助函数：检查索引变量是否在基本块中被定义
inline bool areIndexVarsRedefined(const XCExpr* lval, const std::unordered_set<Def,DefHash>& GEN) {
    if (!lval) return false;
    
    std::unordered_set<const void*> indexVars;
    extractIndexVars(lval, indexVars);
    
    if (indexVars.empty()) return false;
    
    // 检查这些索引变量是否在 GEN 中被定义
    for (const auto& def : GEN) {
        if (indexVars.find(def.var) != indexVars.end()) {
            return true; // 至少有一个索引变量被重新定义
        }
    }
    
    return false; // 索引变量没有被重新定义
}

// 辅助函数：获取定义对应的赋值语句的左值表达式
inline const XCExpr* getDefLValue(const Def& def) {
    if (auto *ba = dynamic_cast<const XCBlockingAssign*>(def.site)) {
        return ba->GetLeft();
    } else if (auto *nba = dynamic_cast<const XCNonBlockingAssign*>(def.site)) {
        return nba->GetLeft();
    } else if (auto *ca = dynamic_cast<const XCAssign*>(def.site)) {
        return ca->GetLeft();
    } else if (auto *force = dynamic_cast<const XCForce*>(def.site)) {
        return force->GetLeft();
    }
    return nullptr;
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

// 为 RD 计算每个基本块的 GEN/KILL
inline void computeGenRD(BasicBlock& bb, typename Solver<Def,DefHash>::State& S) {
    // 1) 扫本块语句，按顺序遇到定义：GEN 加入新定义
    //    处理所有赋值语句类型：阻塞赋值、非阻塞赋值、过程连续赋值、强制赋值
    for (auto& sref : bb.stmts) {
        if (auto *ba = dynamic_cast<XCBlockingAssign*>(sref.stmt)) {
            auto* lv = ba->GetLeft();
            auto defVar = pickDefinedVar(lv);
            if (!defVar) continue;
            S.GEN.insert({defVar, ba});
        } else if (auto *nba = dynamic_cast<XCNonBlockingAssign*>(sref.stmt)) {
            auto* lv = nba->GetLeft();
            auto defVar = pickDefinedVar(lv);
            if (!defVar) continue;
            S.GEN.insert({defVar, nba});
        } else if (auto *ca = dynamic_cast<XCAssign*>(sref.stmt)) {
            auto* lv = ca->GetLeft();
            auto defVar = pickDefinedVar(lv);
            if (!defVar) continue;
            S.GEN.insert({defVar, ca});
        } else if (auto *force = dynamic_cast<XCForce*>(sref.stmt)) {
            // 强制赋值语句：force left = right
            auto* lv = force->GetLeft();
            auto defVar = pickDefinedVar(lv);
            if (!defVar) continue;
            S.GEN.insert({defVar, force});
        }
    }
    
}

// 在所有块的 GEN 计算完后，填充所有块的 KILL
// KILL[B] = 所有其他块中对块 B 中定义的变量的定义
inline void computeKillRD(const CFG& cfg, 
                           std::unordered_map<int, typename Solver<Def,DefHash>::State>& states) {
    // 第一步：收集所有定义：变量 -> 所有定义该变量的 (block_id, Def) 对
    std::unordered_map<const void*, std::vector<std::pair<int, Def>>> varToDefs;
    for (auto& uptr : cfg.blocks) {
        auto& bb = *uptr;
        auto& S = states[bb.id];
        for (const auto& def : S.GEN) {
            varToDefs[def.var].push_back({bb.id, def});
        }
    }
    
    // 第二步：对于每个块 B，计算 KILL[B]：所有其他块中对 B 中定义的变量的定义
    for (auto& uptr : cfg.blocks) {
        auto& bb = *uptr;
        auto& S = states[bb.id];
        S.KILL.clear();
        
        // 对于块 B 中定义的每个变量
        for (const auto& def : S.GEN) {
            // 找到所有其他块中对这个变量的定义
            auto it = varToDefs.find(def.var);
            if (it != varToDefs.end()) {
                for (const auto& [otherBlockId, otherDef] : it->second) {
                    // 排除本块自己的定义（本块的定义在 GEN 中，不在 KILL 中）
                    if (otherBlockId != bb.id) {
                        S.KILL.insert(otherDef);
                    }
                }
            }
        }
    }
}

// —— 自定义转移：OUT = GEN ∪ (IN - KILL(varEq))
// 改进：对于数组元素赋值，不将其视为 KILL 其他数组元素赋值
// 进一步改进：区分常量索引和变量索引
//   - 常量索引（如 h[0]）：可以精确匹配，h[0] 只 KILL h[0]，不 KILL h[1]
//   - 变量索引（如 h[i]）：保守处理，h[i] 不 KILL 其他数组元素赋值
inline std::unordered_set<Def,DefHash>
transferRD(const std::unordered_set<Def,DefHash>& IN,
           const std::unordered_set<Def,DefHash>& GEN,
           const std::unordered_set<Def,DefHash>& /*KILL placeholder*/) {
    auto OUT = GEN; // 先放入本块最新定义
    
    // 检查 GEN 中的定义是否为数组元素赋值，以及是否为常量索引
    std::unordered_set<const void*> genVars;
    std::unordered_map<const void*, bool> genIsArrayElement; // 记录每个变量在 GEN 中是否为数组元素赋值
    std::unordered_map<const void*, bool> genHasConstantIndex; // 记录是否为常量索引
    
    for (const auto &g : GEN) {
        genVars.insert(g.var);
        const XCExpr* lval = getDefLValue(g);
        bool isArrayElem = isArrayElementWrite(lval);
        genIsArrayElement[g.var] = isArrayElem;
        if (isArrayElem) {
            genHasConstantIndex[g.var] = hasConstantIndex(lval);
        }
    }
    
    // 删除同变量旧定义，再加上其它 IN
    // 对于数组元素赋值，区分常量索引和变量索引的处理
    auto isKilledByGen = [&](const Def& dIn) -> bool {
        if (genVars.find(dIn.var) == genVars.end()) return false;
        
        // 如果 GEN 中对该变量的定义是完整赋值（非数组元素），则 KILL IN 中的所有定义
        if (!genIsArrayElement[dIn.var]) {
            return true;
        }
        
        // 如果 GEN 中是数组元素赋值
        const XCExpr* inLval = getDefLValue(dIn);
        bool inIsArrayElem = isArrayElementWrite(inLval);
        
        if (!inIsArrayElem) {
            // IN 中是完整赋值，但 GEN 中是数组元素赋值，则不 KILL（部分写不影响完整写）
            return false;
        }
        
        // IN 和 GEN 都是数组元素赋值
        bool genIsConst = genHasConstantIndex[dIn.var];
        bool inIsConst = hasConstantIndex(inLval);
        
        if (genIsConst && inIsConst) {
            // 两者都是常量索引：需要精确匹配索引表达式
            // 找到 GEN 中对应的定义
            const XCExpr* genLval = nullptr;
            for (const auto& g : GEN) {
                if (g.var == dIn.var) {
                    genLval = getDefLValue(g);
                    break;
                }
            }
            
            if (genLval) {
                // 比较索引表达式的字符串表示（简化方法）
                // 更精确的方法是解析并比较索引值，但这里先使用字符串比较
                XCString genStr = genLval->GetPrettyPrintedString();
                XCString inStr = inLval->GetPrettyPrintedString();
                return genStr == inStr; // 索引相同才 KILL
            }
        } else {
            // 至少有一个是变量索引：检查索引变量是否在 GEN 中被重新定义
            // 找到 GEN 中对应的定义
            const XCExpr* genLval = nullptr;
            for (const auto& g : GEN) {
                if (g.var == dIn.var) {
                    genLval = getDefLValue(g);
                    break;
                }
            }
            
            if (genLval) {
                // 提取 IN 和 GEN 中的索引变量
                std::unordered_set<const void*> inIndexVars, genIndexVars;
                extractIndexVars(inLval, inIndexVars);
                extractIndexVars(genLval, genIndexVars);
                
                // 如果索引变量集合不同，不 KILL（如 h[i] vs h[j]）
                if (inIndexVars != genIndexVars) {
                    return false;
                }
                
                // 如果索引变量集合相同（如 h[i] vs h[i]），检查这些索引变量是否在 GEN 中被重新定义
                // 如果索引变量被重新定义，则不 KILL（因为 i 可能变化，h[i] 可能访问不同元素）
                // 如果索引变量没有被重新定义，则可以 KILL（因为 i 不变，h[i] 访问同一元素）
                bool indexVarsRedefined = areIndexVarsRedefined(inLval, GEN);
                if (indexVarsRedefined) {
                    return false; // 索引变量被重新定义，不 KILL
                }
                
                // 索引变量没有被重新定义，且索引表达式相同，可以 KILL
                // 比较索引表达式的字符串表示以确认
                XCString genStr = genLval->GetPrettyPrintedString();
                XCString inStr = inLval->GetPrettyPrintedString();
                return genStr == inStr; // 索引表达式相同且索引变量未重新定义，则 KILL
            }
        }
        
        // 如果无法找到 GEN 中对应的定义，保守处理：不 KILL
        return false;
    };
    
    for (const auto &d : IN) {
        if (!isKilledByGen(d)) {
            OUT.insert(d);
        }
    }
    
    return OUT;
}

} // namespace df
