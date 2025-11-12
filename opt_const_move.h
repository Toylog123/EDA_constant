#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_builder.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_scope.h"
#include "util.h"
#include <iostream>
#include <vector>
#include <string>

using namespace frontend::xcdb;

// 从表达式中提取块名（如从 xepic_blk_1.a4 中提取 xepic_blk_1）
inline std::string extractBlockNameFromExpr(XCExpr* expr) {
    if (!expr) return "";
    
    // 处理 XCSelectedName：obj.field 形式
    if (auto* sel = dynamic_cast<XCSelectedName*>(expr)) {
        XCExpr* prefix = sel->GetPrefix();
        if (!prefix) return "";
        
        // prefix 应该是 XCRefExpr，指向块变量
        if (auto* ref = dynamic_cast<XCRefExpr*>(prefix)) {
            const void* target = ref->GetTarget();
            if (!target) return "";
            
            // 获取变量名
            const XCNode* node = static_cast<const XCNode*>(target);
            if (!node) return "";
            
            const STRING::StrID& name = node->GetName();
            STRING::StrID emptyId;
            if (name != emptyId) {
                const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
                return std::string(nameStr);
            }
        }
    }
    
    // 处理 experimental::XCSelectedNameV2
    if (auto* sel2 = dynamic_cast<experimental::XCSelectedNameV2*>(expr)) {
        XCExpr* prefix = sel2->GetPrefix();
        if (!prefix) return "";
        
        if (auto* ref = dynamic_cast<XCRefExpr*>(prefix)) {
            const void* target = ref->GetTarget();
            if (!target) return "";
            
            const XCNode* node = static_cast<const XCNode*>(target);
            if (!node) return "";
            
            const STRING::StrID& name = node->GetName();
            STRING::StrID emptyId;
            if (name != emptyId) {
                const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
                return std::string(nameStr);
            }
        }
    }
    
    return "";
}

// 去掉左值表达式中的块名前缀，只保留成员名
// 例如：xepic_blk_1.a4 -> a4, xepic_blk_1.a4[i] -> a4[i]
inline XCExpr* removeBlockPrefixFromLeft(XCExpr* left, const xcu::sourcel::SourceL& loc) {
    if (!left) return nullptr;
    
    // 处理 XCSelectedName：xepic_blk_1.a4 -> a4
    // std::cout<<"left::::"<<left->GetXCClassName()<<":::"<<left->GetPrettyPrintedString()<<std::endl;


    if (auto* sel = dynamic_cast<XCSelectedName*>(left)) {
        XCNode* target = sel->GetTarget();
        if (!target) return nullptr;
        
        // 创建指向成员变量的引用表达式
        XCRefExpr* memberRef = target->AsRefExpr()->Copy(false, false);    //MakeRefExpr(target, loc);
        return memberRef;
    }
    return nullptr;
    
}

// Visitor 类：查找指定名称的 begin-end 块
class NamedBlockFinder : public XCVisitor {
private:
    STRING::StrID targetName_;
    XCBeginEnd* foundBlock_;
    
public:
    NamedBlockFinder(const std::string& blockName) 
        : targetName_(STRING::StrID(blockName.c_str())), foundBlock_(nullptr) {}
    
    void VisitXCBeginEnd(XCBeginEnd* be) override {
        if (!be || foundBlock_) return;  // 如果已经找到，不再继续查找
        
        // 检查块名
        XCBlock* blockScope = be->GetBlockScope();
        if (blockScope) {
            const STRING::StrID& name = blockScope->GetName();
            STRING::StrID emptyId;
            if (name != emptyId && name == targetName_) {
                foundBlock_ = be;
                return;  // 找到目标块，停止遍历
            }
        }
        
        // 继续遍历子节点
        TraverseXCBeginEnd(be);
    }
    
    XCBeginEnd* getFoundBlock() const {
        return foundBlock_;
    }
};

// 在 module 中查找指定名称的 begin-end 块
inline XCBeginEnd* findNamedBlock(XCModule* mod, const std::string& blockName) {
    if (!mod || blockName.empty()) return nullptr;
    
    // 使用 visitor 查找
    NamedBlockFinder finder(blockName);
    
    // 遍历所有 process
    const auto& processes = mod->GetProcesses();
    for (auto* proc : processes) {
        if (!proc) continue;
        proc->Accept(finder);
        
        if (finder.getFoundBlock()) {
            return finder.getFoundBlock();
        }
    }
    
    return nullptr;
}

// 优化函数：将 __x_init_blk_ 中的块成员常量赋值移动到对应块的开头
inline void opt_const_move(XCModule* mod) {
    if (!mod) return;
    
    // 1. 找到名为 __x_init_blk_ 的 initial 块
    XCProcess* initProc = nullptr;
    XCBeginEnd* initBeginEnd = nullptr;
    
    const auto& processes = mod->GetProcesses();
    for (auto* proc : processes) {
        if (!proc) continue;
        if (proc->GetType() != kTK_INITIAL) continue;
        
        XCStmt* stmt = proc->GetStmt();
        if (!stmt) continue;
        
        XCBeginEnd* be = dynamic_cast<XCBeginEnd*>(stmt);
        if (!be) continue;
        
        // 检查块名
        XCBlock* blockScope = be->GetBlockScope();
        if (blockScope) {
            const STRING::StrID& name = blockScope->GetName();
            STRING::StrID emptyId;
            if (name != emptyId) {
                const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
                if (nameStr == "__x_init_blk_") {
                    initProc = proc;
                    initBeginEnd = be;
                    // std::cout<<"initBeginEnd::::"<<initBeginEnd->GetPrettyPrintedString()<<std::endl;
                    break;
                }
            }
        }
    }
    
    if (!initBeginEnd) {
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_const_move] __x_init_blk_ not found" << std::endl;
        }
        return;
    }
    
    // 2. 收集需要移动的赋值语句（形如 xepic_blk_1.a4 = 1）
    std::vector<std::pair<XCStmt*, std::string>> assignsToMove;
    
    const auto& stmts = initBeginEnd->GetStmts();
    for (auto* stmt : stmts) {
        if (!stmt) continue;
        
        // 检查是否是阻塞赋值
        XCBlockingAssign* blockingAssign = dynamic_cast<XCBlockingAssign*>(stmt);
        if (!blockingAssign) continue;
        
        XCExpr* left = blockingAssign->GetLeft();
        XCExpr* right = blockingAssign->GetRight();
        
        if (!left || !right) continue;
        
        // 检查左值是否是成员访问（XCSelectedName）
        if (!dynamic_cast<XCSelectedName*>(left) && 
            !dynamic_cast<experimental::XCSelectedNameV2*>(left)) {
            continue;
        }
        
        // 检查右值是否是常量
        if (!right->IsConstExpr(nullptr)) continue;
        
        // 提取块名
        std::string blockName = extractBlockNameFromExpr(left);
        if (blockName.empty()) continue;
        
        // std::cout<<"stmt::::"<<stmt->GetPrettyPrintedString()<<std::endl;
        assignsToMove.push_back({stmt, blockName});
    }
    
    if (assignsToMove.empty()) {
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_const_move] No assignments to move" << std::endl;
        }
        return;
    }
    
    // 3. 将每个赋值语句移动到对应块的开头
    for (const auto& pair : assignsToMove) {
        XCStmt* assignStmt = pair.first;
        const std::string& blockName = pair.second;
        
        // 查找目标块
        XCBeginEnd* targetBlock = findNamedBlock(mod, blockName);
        if (!targetBlock) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_const_move] Block '" << blockName << "' not found" << std::endl;
            }
            continue;
        }
        // std::cout<<"targetBlock::::"<<targetBlock->GetPrettyPrintedString()<<std::endl;
        
        // 复制赋值语句
        XCStmt* copiedStmt = static_cast<XCStmt*>(assignStmt->Copy());
        if (!copiedStmt) continue;
        
        // 修改左值表达式：去掉块名前缀
        XCBlockingAssign* copiedAssign = dynamic_cast<XCBlockingAssign*>(copiedStmt);
        if (copiedAssign) {
            XCExpr* oldLeft = copiedAssign->GetLeft();
            if (oldLeft) {
                XCExpr* newLeft = removeBlockPrefixFromLeft(oldLeft, copiedAssign->GetLoc());
                if (newLeft) {
                    copiedAssign->SetLeft(newLeft, false);  // 删除旧的左值表达式
                }
            }
        }
        // std::cout<<"assignStmt::::"<<copiedStmt->GetPrettyPrintedString()<<std::endl;
        
        // 插入到找到的 begin-end 块的开头
        const auto& insertStmts = targetBlock->GetStmts();
        if (insertStmts.empty()) {
            targetBlock->AddStmt(copiedStmt);
        } else {
            targetBlock->InsertStmt(insertStmts.begin(), copiedStmt);
        }
        
        // 从 __x_init_blk_ 中删除原语句
        // auto it = std::find(stmts.begin(), stmts.end(), assignStmt);
        // if (it != stmts.end()) {
        //     initBeginEnd->EraseStmt(it, true);
        // }
        
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_const_move] Moved assignment to block '" << blockName << "'" << std::endl;
        }
    }

    
    
    if (df::DF_VERBOSE() && !assignsToMove.empty()) {
        std::cout << "[opt_const_move] Moved " << assignsToMove.size() << " assignments" << std::endl;
    }
    
    // 最后，从 module 中删除 __x_init_blk_ initial 块
    if (initProc) {
        mod->RemoveProcess(initProc, true);
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_const_move] Removed __x_init_blk_ initial block from module" << std::endl;
        }
    }
}
