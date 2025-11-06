/* Copyright (c) 2020 XEPIC Corporation Limited */
#include <vector>
#include <iostream>
#include <stack>
#include "ast/node/xc_design.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_misc.h"
#include "ast/node/xc_expr.h"
#include "ast/api/xc_listener.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_node.h"
using namespace frontend::xcdb;



void ReplaceAlsWithCa(XCModule* mod);
// 小工具：判断“保留边界”的几类表达式
static inline bool IsStreamingConcat(XCExpr* e) { return dynamic_cast<XCStreamingConcat*>(e) != nullptr; }
static inline bool IsAssignPattern(XCExpr* e) { return dynamic_cast<XCAssignmentPattern*>(e) != nullptr
                                                || dynamic_cast<XCMultiAssignmentPattern*>(e) != nullptr; }
static inline bool IsReplicateConcat(XCExpr* e) { return dynamic_cast<XCMultiConcat*>(e) != nullptr; }


// 扁平化拼接：返回“应当替换成”的表达式指针；如不需变更，返回原指针
static XCExpr* FlattenConcatExpr(XCExpr* expr, XCNode* parent_for_replace) {
    if (!expr) return expr;

    // 遇到边界结构，内部递归规约但不跨边界“内联展开”
    if (IsStreamingConcat(expr) || IsAssignPattern(expr) || IsReplicateConcat(expr)) {
        return expr;
    }

    if (auto* concat = dynamic_cast<XCConcat*>(expr)) {
        // 递归收集所有叶子（跳过 concat 的多层嵌套）
        XCList<XCExpr*> children=concat->GetElements();
        std::vector<XCExpr*> flat;
        flat.reserve(children.size());
        for (auto* ch : children) {
            ch = FlattenConcatExpr(ch, concat); // 先对每个子项做内部规约（例如去掉 {x} 的壳）
            if (auto* inner = dynamic_cast<XCConcat*>(ch)) {
                // 把内层 concat 展开进来
                XCList<XCExpr*> innerElems=inner->GetElements();
                // std::cout<<"flat.insert(flat.end(), innerElems.begin(), innerElems.end());"<<std::endl;
                flat.insert(flat.end(), innerElems.begin(), innerElems.end());
            } else {
                // std::cout<<"flat.push_back(ch);"<<std::endl;
                flat.push_back(ch);
            }
        }

        if (flat.empty()) {
            // 理论上不会出现；保守返回原节点
            return expr;
        }

        if (flat.size() == 1) {
            // {x} => x：让上层把 expr 替换为 flat[0]
            XCExpr* only = flat.front();
            parent_for_replace->ReplaceExpr(expr, only, false);
            return only;
        }

        // 多元素：就地重置为扁平子项
        XCList<XCExpr*> empty;     // 空列表
        concat->SetElements(empty);   // 直接把元素列表置空
        
        for (auto* e : flat){
            concat->AppendElement(e);
        } 
        return concat;
    }

    // 非 concat：无需变更
    return expr;
}

// 小工具：拿到赋值语句的 RHS（不是赋值就返回 nullptr）
static inline XCExpr* GetAssignRHS(XCStmt* s) {
    if (!s) return nullptr;
    if (s->IsBlockingAssignStmt())      return s->AsBlockingAssignStmt()->GetRight();
    if (s->IsNonBlockingAssignStmt())   return s->AsNonBlockingAssignStmt()->GetRight();
    if (s->IsAssignStmt())              return s->AsAssignStmt()->GetRight();
    return nullptr;
}

// 规约工具：从赋值语句里取得“右值表达式”的指针，并执行扁平化
static void SimplifyAssignRHS(XCStmt* owner_stmt) {
    
    if (!owner_stmt) return;

    XCExpr* rhs = GetAssignRHS(owner_stmt);
    if (!rhs || !rhs->IsConcat()) return;

    XCExpr* new_rhs = FlattenConcatExpr(rhs, owner_stmt);
    if (new_rhs != rhs) {
        owner_stmt->ReplaceExpr(rhs, new_rhs, /*delete_old=*/true);
    }


    // if (owner_stmt->IsBlockingAssignStmt()) {
    //     auto* s = dynamic_cast<XCBlockingAssign*>(owner_stmt);
    //     // TODO[API]: 替换为实际 GetRight()/SetRight() 接口；或者仅用 ReplaceExpr
    //     rhs = s->GetRight();
    //     if (rhs && rhs->IsConcat()) {
    //         auto* new_rhs = FlattenConcatExpr(rhs, s);
    //         if (new_rhs != rhs) s->ReplaceExpr(rhs, new_rhs, /*delete_old=*/true);
    //     }
        
    // } else if (owner_stmt->IsNonBlockingAssignStmt()) {
    //     auto* s = dynamic_cast<XCNonBlockingAssign*>(owner_stmt);
    //     rhs = s->GetRight();
    //     if (rhs && rhs->IsConcat()) {
    //         auto* new_rhs = FlattenConcatExpr(rhs, s);
    //         if (new_rhs != rhs) s->ReplaceExpr(rhs, new_rhs, /*delete_old=*/true);
    //     }
    //     // 同上 TODO[API]
    // } else if (owner_stmt->IsAssignStmt()) {
    //     auto* s = dynamic_cast<XCAssign*>(owner_stmt);
    //     // 同上 TODO[API]
    //     rhs = s->GetRight();
    //     if (rhs && rhs->IsConcat()) {
    //         auto* new_rhs = FlattenConcatExpr(rhs, s);
    //         if (new_rhs != rhs) s->ReplaceExpr(rhs, new_rhs, /*delete_old=*/true);
    //     }
    // } else {
    //     return;
    // }
    

}

// 全模块 pass：遍历所有进程、语句并规约
void ClearRedundantConcat(XCProcess* mod){
    // std::cout << "start ClearRedundantConnections.." << std::endl;
    if (!mod) return;

    // 更稳妥的做法：直接 Visitor 走全模块
    struct Pass : XCListener {
        void PostAction(XCBlockingAssign* s) override { SimplifyAssignRHS(s); }
        void PostAction(XCNonBlockingAssign* s) override { SimplifyAssignRHS(s); }
        void PostAction(XCAssign* s) override { SimplifyAssignRHS(s); }
    } pass;

    mod->Accept(pass);
}

