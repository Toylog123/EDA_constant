#pragma once
#include "df_framework.h"

namespace df {
using namespace frontend::xcdb;

// =======================================================
// 前向声明
// =======================================================
class ProcCFGBuilder;

// =======================================================
// 偷 ProcCFGBuilder::TraverseNode
// =======================================================
using foo = void (XCVisitor::*)(XCNode*);
template <foo Member>
class theft {
public:
    friend void steal(XCVisitor& _t, XCNode* node) {
        (_t.*Member)(node);
    }
};
void steal(XCVisitor& _t, XCNode* node);







// 一个 Listener：把一个过程块里的语句串成基本块，条件/循环建分支与回边
class ProcCFGBuilder : public XCListener {
public:
    explicit ProcCFGBuilder(CFG& g) : G(g) {
        cur = G.newBlock();
        G.entry = cur;
    }
    CFG& G;
    BasicBlock* cur{};
    BasicBlock* last{}; // 用于构建 exit

    // 过程块入口
    void VisitXCProcess(XCProcess* node) {
        // 下潜到其语句块
        // XCListener::PreAction(node);
        
        TraverseNode(node->GetStmt());  // 假设 XCProcess 有 GetStmt()（常见模式）
        // XCListener::PostAction(node);
        last = cur;
    }

    // 顺序块
    void VisitXCBeginEnd(XCBeginEnd* be) {
        
        for(auto* sig:be->GetBlockScope()->GetSigs()){
            addStmt(sig);
        }
        
        for (auto s : be->GetStmts()) { // 假设存在枚举函数（接口可按你代码适配）
            TraverseNode(s);
        }
    }

    // 基本的赋值语句都归入当前基本块
    void VisitXCBlockingAssign(XCBlockingAssign* s) { addStmt(s); }
    void VisitXCNonBlockingAssign(XCNonBlockingAssign* s) { addStmt(s); }
    void VisitXCAssign(XCAssign* s) { addStmt(s); }
    void VisitXCArrayMethodCall(XCArrayMethodCall* s) { addStmt(s); }
    void VisitXCSysTaskCall(XCSysTaskCall* s) { addStmt(s); }

    // if-else 分支
    void VisitXCIfElse(XCIfElse* s) {
        addStmt(s); // 把条件也留在块尾（便于诊断）
        auto curHead = cur;

        auto thenBB = G.newBlock();
        link(curHead, thenBB);
        cur = thenBB;
        TraverseNode(s->GetThenStmt());
        auto thenTail = cur;

        auto elseBB = G.newBlock();
        link(curHead, elseBB);
        cur = elseBB;
        if (auto e = s->GetElseStmt()) TraverseNode(e);
        auto elseTail = cur;

        auto join = G.newBlock();
        link(thenTail, join);
        link(elseTail, join);
        cur = join;
    }

    // while(cond) body
    void VisitXCWhile(XCWhile* s) {
        // 保存前面的顺序语句块，创建一个新的循环头块
        auto prev = cur;
        auto head = G.newBlock();
        link(prev, head);  // 前面的块连接到循环头
        cur = head;
        addStmt(s); // 条件判断放在循环头块
        auto body = G.newBlock();
        link(head, body);
        cur = body;
        TraverseNode(s->GetBody());
        link(cur, head); // 回边

        // false 走向退出
        auto exit = G.newBlock();
        link(head, exit);
        cur = exit;
    }

    // for/init;cond;step body
    void VisitXCFor(XCFor* s) {
        // 保存前面的顺序语句块，创建一个新的循环头块
        auto prev = cur;
        auto head = G.newBlock();
        link(prev, head);  // 前面的块连接到循环头
        cur = head;
        addStmt(s); // 条件判断放在循环头块
        auto body = G.newBlock();
        link(head, body);
        cur = body;
        // 简化模型：init 顺序插入；cond/step 归入循环头
        TraverseNode(s->GetBody());
        link(cur, head); // 回边
        
        // false 走向退出
        auto exit = G.newBlock();
        link(head, exit);
        cur = exit;
    }


    // case(cond) item1: stmt1; item2: stmt2; default: stmt3; endcase
    void VisitXCCase(XCCase* s) {
        addStmt(s); // 把 case 语句本身添加到当前块
        auto curHead = cur;
        
        // 收集所有 case 项的尾部块，用于后续连接到合并块
        std::vector<BasicBlock*> caseTails;
        
        // 遍历所有 case 项
        const auto& caseItems = s->GetCaseItems();
        bool hasDefault = false;
        
        for (auto* caseItem : caseItems) {
            if (!caseItem) continue;
            
            // 检查是否是 default 分支（default 分支的条件列表为空）
            const auto& conditions = caseItem->GetConditions();
            bool isDefault = conditions.empty();
            
            if (isDefault) {
                hasDefault = true;
            }
            
            // 为每个 case 项创建一个基本块，直接从 curHead 连接
            auto caseBB = G.newBlock();
            link(curHead, caseBB);
            cur = caseBB;
            
            // 处理该 case 项的语句
            if (auto* stmt = caseItem->GetStmt()) {
                TraverseNode(stmt);
            }
            
            // 保存该 case 项的尾部块
            caseTails.push_back(cur);
        }
        
        // 创建合并块，所有 case 项块都连接到合并块
        auto join = G.newBlock();
        for (auto* tail : caseTails) {
            link(tail, join);
        }
        
        // 如果没有 default 分支，curHead 也连接到合并块（表示不匹配任何 case 的情况）
        if (!hasDefault) {
            link(curHead, join);
        }
        
        cur = join;
    }

    void finish() {
        G.exit = cur;
    }

private:
    void addStmt(XCNode* s) { cur->stmts.push_back({s}); }
    static void link(BasicBlock* a, BasicBlock* b) {
        a->succ.push_back(b);
        b->pred.push_back(a);
    }
};


// =======================================================
// 模板实例化（需要在类定义之后）
// =======================================================
template class theft<&ProcCFGBuilder::TraverseNode>;

// =======================================================
// 构建CFG的函数
// =======================================================
// 从 XCProcess 构建 CFG，每次优化修改AST后，需要重新生成CFG
inline bool buildCFG(XCProcess* p, CFG& g) {
    if (!p) return false;
    
    // 清空之前的CFG
    g.blocks.clear();
    g.entry = nullptr;
    g.exit = nullptr;
    
    // 构建新的CFG
    ProcCFGBuilder builder(g);
    steal(builder, p);
    builder.finish();
    
    // 如果CFG为空，返回false
    if (g.blocks.empty()) {
        return false;
    }
    
    return true;
}

} // namespace df
// ```

// > 说明：示例里用到的 `GetStmt()/GetThenStmt()/GetElseStmt()/GetInitStmt()` 等存取器名称按常见 AST 习惯写的；你上传的 `XCStmt`/`XCProcess`/`XCIfElse` 等类型与 Visitor 钩子均存在，实际接入时把取子节点的函数名对上即可（Visitor/Listener 体系与类名来源见接口文档）。 

// ------