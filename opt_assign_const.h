#pragma once
#include "ast/node/xc_misc.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_builder.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_scope.h"
#include "util.h"
#include <iostream>
#include <vector>

using namespace frontend::xcdb;

// 优化函数：在 module 层面查找 assign 语句，如果右值为常量，改为阻塞赋值并放到 initial 块中
inline void opt_assign_const(XCModule* mod) {
    if (!mod) return;
    
    // 收集需要优化的连续赋值语句（遍历 module 级别的 XCContAssign）
    std::vector<XCContAssign*> assignsToOptimize;
    
    const auto& contAssigns = mod->GetContAssigns();
    for (auto* contAssign : contAssigns) {
        if (!contAssign) continue;
        
        // 检查右值是否为常量
        XCExpr* right = contAssign->GetRight();
        if (right && right->IsConstExpr(nullptr)) {
            assignsToOptimize.push_back(contAssign);
        }
    }
    
    if (assignsToOptimize.empty()) {
        return;  // 没有需要优化的赋值语句
    }
    
    // 查找已有的 initial 块
    XCProcess* initialProc = nullptr;
    XCBeginEnd* initialBeginEnd = nullptr;
    
    const auto& processes = mod->GetProcesses();
    for (auto* proc : processes) {
        if (!proc) continue;
        if (proc->GetType() == kTK_INITIAL) {
            initialProc = proc;
            if (auto* stmt = proc->GetStmt()) {
                initialBeginEnd = dynamic_cast<XCBeginEnd*>(stmt);
            }
            break;
        }
    }
    
    // 如果没有找到 initial 块，创建一个新的
    if (!initialProc || !initialBeginEnd) {
        xcu::sourcel::SourceL initLoc;
        if (!assignsToOptimize.empty() && assignsToOptimize[0]) {
            initLoc = assignsToOptimize[0]->GetLoc();
        } else if (mod) {
            initLoc = mod->GetLoc();
        }
        
        // 创建 block 和 begin-end
        XCBlock* newBlock = mod->MakeBlock(STRING::StrID(), initLoc);
        if (!newBlock) return;
        newBlock->SetUpperScope(mod);
        
        initialBeginEnd = MakeBeginEnd(newBlock, initLoc);
        if (!initialBeginEnd) return;
        initialBeginEnd->SetBlockScope(newBlock);
        
        // 创建 initial process
        initialProc = mod->MakeProcess(kTK_INITIAL, initialBeginEnd, initLoc);
        if (!initialProc) return;
        
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_assign_const] Created new initial block" << std::endl;
        }
    }
    
    // 将每个需要优化的连续赋值改为阻塞赋值，并添加到 initial 块
    for (auto* contAssign : assignsToOptimize) {
        if (!contAssign) continue;
        
        // 复制左值和右值表达式
        XCExpr* leftCopy = static_cast<XCExpr*>(contAssign->GetLeft()->Copy());
        XCExpr* rightCopy = static_cast<XCExpr*>(contAssign->GetRight()->Copy());
        
        if (!leftCopy || !rightCopy) continue;
        
        // 创建阻塞赋值语句
        XCBlockingAssign* blockingAssign = MakeBlockingAssign(
            leftCopy,
            nullptr,  // control
            rightCopy,
            kTK_EQUAL,  // 使用 = 操作符
            contAssign->GetLoc()
        );
        
        if (blockingAssign) {
            // 添加到 initial 块的 begin-end 的前面
            const auto& stmts = initialBeginEnd->GetStmts();
            if (stmts.empty()) {
                // 如果为空，直接添加
                initialBeginEnd->AddStmt(blockingAssign);
            } else {
                // 在第一个位置插入
                initialBeginEnd->InsertStmt(stmts.begin(), blockingAssign);
            }
            
            // 从 module 中删除连续赋值语句
            mod->RemoveContAssign(contAssign, true);
            
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_assign_const] Moved constant assign to initial block: "
                          << contAssign->GetPrettyPrintedString() << std::endl;
            }
        }
    }
    
    if (df::DF_VERBOSE() && !assignsToOptimize.empty()) {
        std::cout << "[opt_assign_const] Optimization completed: moved " 
                  << assignsToOptimize.size() << " constant assigns to initial block" << std::endl;
    }
}
