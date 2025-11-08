#pragma once
#include "df_framework.h"
#include "df_reaching_defs.h"
// #include "df_avail_exprs.h"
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

// ========== 辅助函数和结构体 ==========

// 前向声明
struct StmtOrExpr_ToHoist {
    XCNode* hoist_aim;    // 需要外提的表达式
    XCNode* hoist_parent; // 需要外提的表达式的父节点,如果没有父节点，则直接外提整个语句
    BasicBlock* bb;       // 需要外提的表达式所在的基本块
};

// 检查表达式是否是循环不变量
static bool isExprInvariant(XCExpr* expr,
                            const std::unordered_set<const void*>& modifiedVars,
                            const std::unordered_set<const void*>& globalVars) {
    if (!expr) return false;
    
    ExprKey exprKey{};
    if (!toExprKey(expr, exprKey)) {
        // 无法提取表达式key，认为不是不变量
        return false;
    }
    
    // 检查表达式的所有操作数是否在循环中都没有被重新赋值
    // 同时检查操作数是否是全局变量（module 层面的变量）
    // 全局变量可能随时被其他 process 更改，因此不是循环不变量
    for (auto* op : exprKey.operands) {
        // 检查是否是全局变量
        if (isGlobalVariable(op, globalVars)) {
            // 全局变量可能随时被其他 process 更改，不是循环不变量
            return false;
        }
        if (modifiedVars.count(op)) {
            // 操作数在循环中被重新赋值，不是不变量
            return false;
        }
    }
    
    return true;
}

// 检查左值是否是不变量
static bool isLeftInvariant(XCStmt* stmt,
                            XCExpr* left,
                            const std::unordered_set<const void*>& modifiedVars,
                            const std::unordered_set<const void*>& globalVars,
                            const std::unordered_set<BasicBlock*>& loopBody) {
    if (!left) return false;
    
    const void* leftVar = pickDefinedVar(left);
    bool isInvariant = true;
    
    // 如果左值是数组索引表达式（如 arr[i]），需要检查索引变量是否在循环中被修改
    if (auto* indexed = dynamic_cast<XCIndexedExpr*>(left)) {
        // 提取索引表达式中的所有变量
        std::unordered_set<const void*> indexVars;
        extractIndexVars(left, indexVars);
        
        // 检查索引变量是否在循环中被修改，以及是否是全局变量
        for (auto* indexVar : indexVars) {
            // 检查是否是全局变量
            if (isGlobalVariable(indexVar, globalVars)) {
                // 全局变量可能随时被其他 process 更改，不能外提整个语句
                isInvariant = false;
                break;
            }
            if (modifiedVars.count(indexVar)) {
                // 索引变量在循环中被修改，不能外提整个语句
                isInvariant = false;
                break;
            }
        }
    }
    
    // 检查左值变量本身是否是全局变量
    if (isInvariant && leftVar != nullptr) {
        if (isGlobalVariable(leftVar, globalVars)) {
            // 全局变量可能随时被其他 process 更改，不能外提整个语句
            isInvariant = false;
        }
    }
    
    // 检查左值变量本身是否在循环中被其他语句修改（排除当前语句）
    if (isInvariant && leftVar != nullptr) {
        // 如果 modifiedVars 包含左值变量，需要检查是否有其他语句也定义了这个变量
        if (modifiedVars.count(leftVar)) {
            // 检查循环中是否有其他语句也定义了这个变量
            for (auto* bb : loopBody) {
                for (auto& sref : bb->stmts) {
                    if (sref.stmt == stmt) continue;  // 排除当前语句
                    XCStmt* otherStmt = nullptr;
                    if (sref.stmt && sref.stmt->IsStmt()) {
                        otherStmt = sref.stmt->AsStmt();
                    }
                    if (!otherStmt) continue;
                    if (auto* otherLeft = getLeftExpr(otherStmt)) {
                        if (auto* otherDefVar = pickDefinedVar(otherLeft)) {
                            if (otherDefVar == leftVar) {
                                // 左值变量在循环中被其他语句修改
                                isInvariant = false;
                                break;
                            }
                        }
                    }
                }
                if (!isInvariant) break;
            }
        }
    }
    
    return isInvariant;
}

// Visitor用于遍历表达式并找到循环不变量的子表达式（不包括整个表达式）
// 如果发现一个表达式是循环不变量，就记录它，并且不再遍历它的子表达式（避免包含关系）
struct SubExprVisitor : public XCListener {
    const std::unordered_set<const void*>& modifiedVars;
    const std::unordered_set<const void*>& globalVars;
    std::vector<StmtOrExpr_ToHoist>& toHoist;
    XCNode* currentParent;
    BasicBlock* currentBB;
    
    SubExprVisitor(const std::unordered_set<const void*>& mv,
                 const std::unordered_set<const void*>& gv,
                 std::vector<StmtOrExpr_ToHoist>& th,
                 BasicBlock* bb)
        : modifiedVars(mv), globalVars(gv), toHoist(th), currentParent(nullptr), currentBB(bb) {}
    void VisitXCBinary(XCBinary* expr) override {
        // 先检查当前表达式是否是循环不变量
        ExprKey exprKey{};
        if (!toExprKey(expr, exprKey)) {
            // 无法提取表达式key，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCBinary(expr);
            currentParent = savedParent;
            return;
        }
        
        // 检查表达式的所有操作数是否在循环中都没有被重新赋值
        bool isInvariant = true;
        for (auto* op : exprKey.operands) {
            // 检查是否是全局变量
            if (isGlobalVariable(op, globalVars)) {
                // 全局变量可能随时被其他 process 更改，不是循环不变量
                isInvariant = false;
                break;
            }
            if (modifiedVars.count(op)) {
                // 操作数在循环中被重新赋值，不是不变量
                isInvariant = false;
                break;
            }
        }
        
        if (isInvariant) {
            // 当前表达式是循环不变量，记录需要外提
            // 注意：只外提非叶子节点（有子表达式的表达式）
            // 叶子节点（如变量引用、常量）不需要外提
            if (dynamic_cast<XCBinary*>(expr) || 
                dynamic_cast<XCUnary*>(expr) || 
                dynamic_cast<XCTernary*>(expr) ||
                dynamic_cast<XCConcat*>(expr)) {
                toHoist.push_back({expr, currentParent, currentBB});
            }
            // 如果是循环不变量，不需要继续遍历子表达式（避免包含关系）
            // 父节点是循环不变量，优先外提父节点
            return;
        } else {
            // 当前表达式不是不变量，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCBinary(expr);
            currentParent = savedParent;
        }
    }

    void VisitXCUnary(XCUnary* expr) override {
        // 先检查当前表达式是否是循环不变量
        ExprKey exprKey{};
        if (!toExprKey(expr, exprKey)) {
            // 无法提取表达式key，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCUnary(expr);
            currentParent = savedParent;
            return;
        }
        
        // 检查表达式的所有操作数是否在循环中都没有被重新赋值
        bool isInvariant = true;
        for (auto* op : exprKey.operands) {
            // 检查是否是全局变量
            if (isGlobalVariable(op, globalVars)) {
                // 全局变量可能随时被其他 process 更改，不是循环不变量
                isInvariant = false;
                break;
            }
            if (modifiedVars.count(op)) {
                // 操作数在循环中被重新赋值，不是不变量
                isInvariant = false;
                break;
            }
        }
        
        if (isInvariant) {
            // 当前表达式是循环不变量，记录需要外提
            // 注意：只外提非叶子节点（有子表达式的表达式）
            // 叶子节点（如变量引用、常量）不需要外提
            if (dynamic_cast<XCBinary*>(expr) || 
                dynamic_cast<XCUnary*>(expr) || 
                dynamic_cast<XCTernary*>(expr) ||
                dynamic_cast<XCConcat*>(expr)) {
                toHoist.push_back({expr, currentParent, currentBB});
            }
            // 如果是循环不变量，不需要继续遍历子表达式（避免包含关系）
            // 父节点是循环不变量，优先外提父节点
            return;
        } else {
            // 当前表达式不是不变量，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCUnary(expr);
            currentParent = savedParent;
        }
    }

    void VisitXCTernary(XCTernary* expr) override {
        // 先检查当前表达式是否是循环不变量
        ExprKey exprKey{};
        if (!toExprKey(expr, exprKey)) {
            // 无法提取表达式key，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCTernary(expr);
            currentParent = savedParent;
            return;
        }
        
        // 检查表达式的所有操作数是否在循环中都没有被重新赋值
        bool isInvariant = true;
        for (auto* op : exprKey.operands) {
            // 检查是否是全局变量
            if (isGlobalVariable(op, globalVars)) {
                // 全局变量可能随时被其他 process 更改，不是循环不变量
                isInvariant = false;
                break;
            }
            if (modifiedVars.count(op)) {
                // 操作数在循环中被重新赋值，不是不变量
                isInvariant = false;
                break;
            }
        }
        
        if (isInvariant) {
            // 当前表达式是循环不变量，记录需要外提
            // 注意：只外提非叶子节点（有子表达式的表达式）
            // 叶子节点（如变量引用、常量）不需要外提
            if (dynamic_cast<XCBinary*>(expr) || 
                dynamic_cast<XCUnary*>(expr) || 
                dynamic_cast<XCTernary*>(expr) ||
                dynamic_cast<XCConcat*>(expr)) {
                toHoist.push_back({expr, currentParent, currentBB});
            }
            // 如果是循环不变量，不需要继续遍历子表达式（避免包含关系）
            // 父节点是循环不变量，优先外提父节点
            return;
        } else {
            // 当前表达式不是不变量，继续遍历子表达式
            XCNode* savedParent = currentParent;
            currentParent = expr;
            TraverseXCTernary(expr);
            currentParent = savedParent;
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
                         const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates,
                         const std::unordered_set<const void*>& globalVars) {
            bool changed = false;
            
            // 1. 识别循环：查找有回边的基本块（循环头）
            // 循环头：存在一个后继基本块，该后继有一条路径回到循环头
            // 且循环头应该是循环的入口，即存在至少一个前驱块不在循环体内
            std::unordered_set<BasicBlock*> candidateHeaders;
            for (auto& bb : cfg.blocks) {
                // 检查是否有回边：后继指向自己，或者后继有一条路径回到当前块
                for (auto* succ : bb->succ) {
                    if (succ == bb.get()) {
                        // 自环
                        candidateHeaders.insert(bb.get());
                    } else if (hasPath(succ, bb.get(), cfg)) {
                        // 后继有路径回到当前块，形成循环
                        candidateHeaders.insert(bb.get());
                    }
                }
            }
            
            // 2. 过滤候选循环头：只保留真正的循环头（循环的入口）
            // 循环头应该满足以下条件之一：
            // 1. 存在至少一个前驱块不在循环体内（循环的入口）
            // 2. 没有前驱块（entry块，且存在回边，也是循环头）
            std::unordered_set<BasicBlock*> loopHeaders;
            for (auto* candidate : candidateHeaders) {
                // 收集以candidate为循环头的循环体
                std::unordered_set<BasicBlock*> loopBody;
                collectLoopBody(candidate, candidate, loopBody, cfg);
                loopBody.insert(candidate);  // 包含header
                
                // 检查是否存在前驱块不在循环体内
                bool hasExternalPred = false;
                for (auto* pred : candidate->pred) {
                    if (!loopBody.count(pred)) {
                        // 存在前驱块不在循环体内，这是真正的循环头
                        hasExternalPred = true;
                        break;
                    }
                }
                
                // 如果满足以下条件之一，认为是循环头：
                // 1. 没有前驱块（entry块，且存在回边）
                // 2. 有外部前驱块（循环的入口）
                if (candidate->pred.empty() || hasExternalPred) {
                    loopHeaders.insert(candidate);
                }
            }
            
            // 3. 对每个循环头，识别循环体并外提不变量
            for (auto* header : loopHeaders) {
                changed = hoistFromLoop(proc, header, cfg, aeStates, rdStates, globalVars) || changed;
            }
            
            return changed;
        }
        
    private:
        // 检查从 from 到 to 是否存在路径（用于识别循环）
        static bool hasPath(BasicBlock* from, BasicBlock* to, CFG& cfg) {
            std::unordered_set<int> visited;
            return dfsPath(from, to, visited);
        }
        
        // 深度优先搜索查找路径（递归实现）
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
        static bool hoistFromLoop(XCProcess* proc,
                                  BasicBlock* header,
                                  CFG& cfg,
                                  const std::unordered_map<int, Solver<ExprKey,ExprKeyHash>::State>& aeStates,
                                  const std::unordered_map<int, Solver<Def,DefHash>::State>& rdStates,
                                  const std::unordered_set<const void*>& globalVars) {
            bool changed = false;
            int tempVarCounter = 0;  // 用于生成唯一的临时变量名
            
            
            // 1. 识别循环体内的所有基本块（包含header）
            std::unordered_set<BasicBlock*> loopBody;
            collectLoopBody(header, header, loopBody, cfg);
            loopBody.insert(header);  // 包含header
            
            // 2. 收集循环内（包含header）所有被定义的变量
            std::unordered_set<const void*> modifiedVars;
            for (auto* bb : loopBody) {
                collectDefinedVars(bb, modifiedVars);
            }
            
            // 3. 先处理特殊情况：整个表达式可以外提（左值和右值操作数在循环中都没有被修改）
            std::vector<StmtOrExpr_ToHoist> wait_to_hoist_vec;
            
            // 遍历循环体（包含header）中的所有基本块
            for (auto* bb : loopBody) {
                // 遍历基本块中的所有语句
                for (auto& sref : bb->stmts) {
                    XCStmt* stmt = nullptr;
                    if (sref.stmt && sref.stmt->IsStmt()) {
                        stmt = sref.stmt->AsStmt();
                    }
                    if (!stmt) continue;
                    
                    // 只处理赋值语句
                    XCExpr* right = getRightExpr(stmt);
                    if (!right) continue;
                    
                    XCExpr* left = getLeftExpr(stmt);
                    if (!left) continue;
                    // std::cout<<"SubExprVisitor: stmt: "<<stmt->GetPrettyPrintedString()<<std::endl;
                    // 第一步：先判断整个语句是否可以外提
                    // 检查右值表达式是否是循环不变量
                    bool isRightInvariant = isExprInvariant(right, modifiedVars, globalVars);
                    
                    if (isRightInvariant) {
                        // 右值表达式是循环不变量，检查左值是否也是不变量
                        bool isLeftInv = isLeftInvariant(stmt, left, modifiedVars, globalVars, loopBody);
                        
                        if (isLeftInv) {
                            // 整个语句可以外提：左值和右值操作数都没有被修改
                            wait_to_hoist_vec.push_back({stmt, nullptr, bb});
                            // 已经外提整个语句，不需要再检查子表达式
                            continue;
                        } else {
                            // 只能外提右值表达式：右值是不变量，但左值在循环中被修改
                            wait_to_hoist_vec.push_back({right, stmt, bb});
                            // 已经外提整个右值表达式，不需要再检查子表达式
                            continue;
                        }
                    }
                    
                    // 第二步：整个语句不能外提，遍历右值表达式的子表达式
                    // 找到循环不变量的子表达式（不包括整个右值表达式，因为已经检查过了）
                    SubExprVisitor visitor(modifiedVars, globalVars, wait_to_hoist_vec, bb);
                    visitor.currentParent = stmt;  // 设置初始父节点为语句（整个右值表达式的父节点是语句）
                    right->Accept(visitor);
                }
            }
            
            // 4. 处理wait_to_hoist_vec中的所有待外提项
            if (!wait_to_hoist_vec.empty()) {
                // 找到header中的第一句话，并在这句话前插入
                XCStmt* insertBeforeStmt = nullptr;
                XCBlock* blockScope = nullptr;
                
                // 从header获取第一条语句
                if (!header->stmts.empty()) {
                    auto& firstStmtRef = header->stmts.front();
                    if (firstStmtRef.stmt && firstStmtRef.stmt->IsStmt()) {
                        insertBeforeStmt = firstStmtRef.stmt->AsStmt();
                        blockScope = findHeaderBlockScope(insertBeforeStmt);
                    }
                }
                
                if (!blockScope || !insertBeforeStmt) {
                    // 如果无法找到 BlockScope 或插入位置，跳过外提
                    return false;
                }
                
                xcu::sourcel::SourceL varDeclLoc = insertBeforeStmt->GetLoc();
                
                // 遍历所有待外提项
                for (auto& hoistInfo : wait_to_hoist_vec) {
                    XCNode* hoistAim = hoistInfo.hoist_aim;
                    if (!hoistAim) continue;
                    
                    // 判断是外提整个语句还是外提表达式
                    if (auto* stmt = dynamic_cast<XCStmt*>(hoistAim)) {
                        // 外提整个语句（hoist_parent应该为nullptr）
                        if (hoistInfo.hoist_parent != nullptr) {
                            // 这种情况不应该出现，但为了健壮性还是处理一下
                            continue;
                        }
                        
                        // 复制整个语句
                        XCStmt* newStmt = static_cast<XCStmt*>(stmt->Copy(false, false));
                        if (!newStmt) continue;
                        
                        // 将新语句添加到 AST 中：在 insertBeforeStmt 前插入
                        XCScope* parentScope = insertBeforeStmt->GetUpperScope();
                        XCBeginEnd* beginEndBlock = nullptr;
                        
                        // 查找包含该语句的 XCBeginEnd 块
                        if (auto* be = dynamic_cast<XCBeginEnd*>(parentScope)) {
                            beginEndBlock = be;
                        } else if (auto* block = dynamic_cast<XCBlock*>(parentScope)) {
                            beginEndBlock = dynamic_cast<XCBeginEnd*>(block->GetStmt());
                        }
                        
                        if (beginEndBlock) {
                            // 获取 XCBeginEnd 中的语句列表
                            const auto& stmts = beginEndBlock->GetStmts();
                            
                            // 找到 insertBeforeStmt 在列表中的位置
                            auto it = stmts.begin();
                            auto end = stmts.end();
                            
                            for (; it != end; ++it) {
                                if (*it == insertBeforeStmt) {
                                    // 找到位置，在其前插入
                                    beginEndBlock->InsertStmt(it, newStmt);
                                    break;
                                }
                            }
                            
                            // 如果没找到，使用 AddStmt 添加到末尾
                            if (it == end) {
                                beginEndBlock->AddStmt(newStmt);
                            }
                        } else {
                            // 如果找不到 XCBeginEnd，作为备选方案直接添加到 CFG
                            header->stmts.insert(header->stmts.begin(), {newStmt});
                        }
                        
                        // 从循环体中删除原语句（从AST中删除）
                        XCScope* stmtScope = stmt->GetUpperScope();
                        XCBeginEnd* stmtBeginEnd = nullptr;
                        
                        // 查找包含该语句的 XCBeginEnd 块
                        if (auto* be = dynamic_cast<XCBeginEnd*>(stmtScope)) {
                            stmtBeginEnd = be;
                        } else if (auto* block = dynamic_cast<XCBlock*>(stmtScope)) {
                            stmtBeginEnd = dynamic_cast<XCBeginEnd*>(block->GetStmt());
                        }
                        
                        if (stmtBeginEnd) {
                            // 获取 XCBeginEnd 中的语句列表
                            const auto& stmts = stmtBeginEnd->GetStmts();
                            
                            // 找到 stmt 在列表中的位置并删除
                            for (auto it = stmts.begin(); it != stmts.end(); ++it) {
                                if (*it == stmt) {
                                    stmtBeginEnd->EraseStmt(it, true);
                                    break;
                                }
                            }
                        }
                        
                        // 同时从CFG的基本块中删除
                        for (auto it = hoistInfo.bb->stmts.begin(); it != hoistInfo.bb->stmts.end(); ++it) {
                            if (it->stmt == stmt) {
                                hoistInfo.bb->stmts.erase(it);
                                break;
                            }
                        }
                        
                        changed = true;
                    } else if (auto* expr = dynamic_cast<XCExpr*>(hoistAim)) {
                        // 外提表达式（创建临时变量）
                        // hoist_parent应该不为nullptr（表达式的父节点）
                        if (!hoistInfo.hoist_parent) {
                            // 这种情况不应该出现，但为了健壮性还是处理一下
                            continue;
                        }
                        
                        // 获取表达式的位置信息
                        xcu::sourcel::SourceL exprLoc = expr->GetLoc();
                        
                        // 确定临时变量的类型（根据要外提的表达式）
                        XCType* tempVarType = nullptr;
                        auto typeInfo = expr->GetExprTypeInfo(nullptr);
                        if (typeInfo) {
                            // GetExprTypeInfo 返回 XCSharedPtr，需要复制类型
                            XCType* type = typeInfo.get();
                            if (type) {
                                // 复制类型（根据类型的具体类型进行复制）
                                if (auto* unpackedArrayType = dynamic_cast<XCUnpackedArrayType*>(type)) {
                                    tempVarType = unpackedArrayType->Copy(false, false);
                                } else if (auto* packedArrayType = dynamic_cast<XCPackedArrayType*>(type)) {
                                    tempVarType = packedArrayType->Copy(false, false);
                                } else if (auto* builtInType = dynamic_cast<XCBuiltInType*>(type)) {
                                    tempVarType = builtInType->Copy(false, false);
                                } else {
                                    // 对于其他类型，尝试复制
                                    tempVarType = type->Copy(false, false);
                                }
                            }
                        }
                        if (!tempVarType) {
                            // 无法确定类型，跳过
                            continue;
                        }
                        
                        // 创建临时变量（在 blockScope 中）
                        std::string tempVarName = "_temp_" + genRandomTempVarName() + "_" + std::to_string(tempVarCounter++);
                        XCVar* tempVar = blockScope->MakeVar(tempVarType, STRING::StrID(tempVarName), varDeclLoc, 0);
                        if (!tempVar) {
                            // 如果无法创建变量，跳过
                            continue;
                        }
                        
                        // 创建对临时变量的引用表达式
                        XCRefExpr* tempVarRef = MakeRefExpr(tempVar, exprLoc);
                        if (!tempVarRef) {
                            continue;
                        }
                        
                        // 创建新语句：temp = expr（提前计算）
                        XCExpr* exprCopy = static_cast<XCExpr*>(expr->Copy(false, false));
                        if (!exprCopy) {
                            continue;
                        }
                        
                        // 根据原语句类型创建新语句（使用阻塞赋值）
                        XCStmt* newStmt = MakeBlockingAssign(tempVarRef, nullptr, exprCopy, kTK_EQUAL, varDeclLoc);
                        if (!newStmt) {
                            continue;
                        }
                        
                        // 将新语句添加到 AST 中：在 insertBeforeStmt 前插入
                        XCScope* parentScope = insertBeforeStmt->GetUpperScope();
                        XCBeginEnd* beginEndBlock = nullptr;
                        
                        // 查找包含该语句的 XCBeginEnd 块
                        if (auto* be = dynamic_cast<XCBeginEnd*>(parentScope)) {
                            beginEndBlock = be;
                        } else if (auto* block = dynamic_cast<XCBlock*>(parentScope)) {
                            beginEndBlock = dynamic_cast<XCBeginEnd*>(block->GetStmt());
                        }
                        
                        if (beginEndBlock) {
                            // 获取 XCBeginEnd 中的语句列表
                            const auto& stmts = beginEndBlock->GetStmts();
                            
                            // 找到 insertBeforeStmt 在列表中的位置
                            auto it = stmts.begin();
                            auto end = stmts.end();
                            
                            for (; it != end; ++it) {
                                if (*it == insertBeforeStmt) {
                                    // 找到位置，在其前插入
                                    beginEndBlock->InsertStmt(it, newStmt);
                                    break;
                                }
                            }
                            
                            // 如果没找到，使用 AddStmt 添加到末尾
                            if (it == end) {
                                beginEndBlock->AddStmt(newStmt);
                            }
                        } else {
                            // 如果找不到 XCBeginEnd，作为备选方案直接添加到 CFG
                            header->stmts.insert(header->stmts.begin(), {newStmt});
                        }
                        
                        // 在原表达式中，将expr替换为临时变量引用
                        XCRefExpr* tempVarRefForReplace = MakeRefExpr(tempVar, exprLoc);
                        if (!tempVarRefForReplace) {
                            continue;
                        }
                        
                        // 根据hoist_parent的类型进行替换
                        bool replaced = false;
                        if (auto* parentStmt = dynamic_cast<XCStmt*>(hoistInfo.hoist_parent)) {
                            // 如果父节点是语句，说明是整个右值表达式
                            // 根据原语句类型替换右值表达式
                            if (auto* ba = dynamic_cast<XCBlockingAssign*>(parentStmt)) {
                                ba->SetRight(tempVarRefForReplace, false);
                                replaced = true;
                            } else if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(parentStmt)) {
                                nba->SetRight(tempVarRefForReplace, false);
                                replaced = true;
                            } else if (auto* ca = dynamic_cast<XCAssign*>(parentStmt)) {
                                ca->SetRight(tempVarRefForReplace, false);
                                replaced = true;
                            }
                        } else if (auto* parentExpr = dynamic_cast<XCExpr*>(hoistInfo.hoist_parent)) {
                            // 如果父节点是表达式，在父节点中替换子表达式
                            replaced = parentExpr->ReplaceExpr(expr, tempVarRefForReplace, false);
                        }
                        
                        if (replaced) {
                            changed = true;
                        }
                    }
                }
            }
                
            return changed;
        }
    
        // 生成随机临时变量名（5位字母数字组合）
        static std::string genRandomTempVarName() {
            static const char alphanum[] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                "abcdefghijklmnopqrstuvwxyz"
                "0123456789";
            std::string s;
            for (int i = 0; i < 10; ++i) {
                s += alphanum[rand() % (sizeof(alphanum) - 1)];
            }
            return s;
        }
    
        static XCBlock* findBlockScopeFromStmt(XCStmt* stmt) {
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
        }
        
        // 找到 insertBeforeStmt 所在的 XCBlock scope（第一层scope）
        static XCBlock* findHeaderBlockScope(XCStmt* insertBeforeStmt) {
            if (!insertBeforeStmt) return nullptr;
            
            XCScope* scope = nullptr;
            
            // 如果语句是 BeginEndStmt，直接获取其 BlockScope
            if (insertBeforeStmt->IsBeginEndStmt()) {
                scope = insertBeforeStmt->AsBeginEndStmt()->GetBlockScope();
            } else {
                // 对于其他类型的语句，使用 GetUpperScope() 获取其所在的 scope（第一层scope）
                scope = insertBeforeStmt->GetUpperScope();
            }
            
            // 检查第一层scope是否是 XCBlock
            if (auto* be = dynamic_cast<XCBlock*>(scope)) {
                return be;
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
                
                // 处理 for 循环：收集 init 和 step 语句中被赋值的变量
                if (stmt->IsFor()) {
                    XCFor* forStmt = stmt->AsFor();
                    
                    // 收集 step 语句中被赋值的变量
                    for (auto* step : forStmt->GetSteps()) {
                        if (step) {
                            // std::cout<<"收集 step 语句中被赋值的变量: "<<step->GetPrettyPrintedString()<<std::endl;
                            if (auto* left = getLeftExpr(step)) {
                                if (auto* defVar = pickDefinedVar(left)) {
                                    vars.insert(defVar);
                                }
                            }
                        }
                    }
                } else {
                    // 处理普通赋值语句
                    if (auto* left = getLeftExpr(stmt)) {
                        if (auto* defVar = pickDefinedVar(left)) {
                            vars.insert(defVar);
                        }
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


}//namespace df