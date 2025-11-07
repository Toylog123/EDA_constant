#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_builder.h"
#include "ast/token/xc_token.h"
#include <unordered_set>
#include <cstdlib>
#include <ctime>
#include <random>
#include <vector>

using namespace frontend::xcdb;

// 收集语句中引用的所有变量（不包含被赋值的变量）
inline void collectVarRefsInStmt(XCStmt* stmt, std::unordered_set<const void*>& vars) {
    if (!stmt) return;
    
    // 使用 Visitor 模式收集变量引用
    struct VarCollector : public XCVisitor {
        std::unordered_set<const void*>& vars;
        VarCollector(std::unordered_set<const void*>& v) : vars(v) {}
        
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
        
        void VisitXCIndexedExpr(XCIndexedExpr* node) override {
            if (auto* prefix = node->GetPrefix()) {
                if (auto* ref = dynamic_cast<XCRefExpr*>(prefix)) {
                    if (auto* tgt = ref->GetTarget()) {
                        vars.insert(tgt);
                    }
                }
            }
            // 收集索引表达式中的变量
            const auto& indexes = node->GetIndexes();
            for (XCExpr* idx : indexes) {
                if (idx) {
                    idx->Accept(*this);
                }
            }
        }
    };
    
    VarCollector collector(vars);
    stmt->Accept(collector);
}

// 生成随机变量名
inline std::string generateRandomVarName() {
    static int counter = 0;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);
    return "__opt_always_reg_" + std::to_string(dis(gen)) + "_" + std::to_string(counter++);
}

inline void opt_always(XCModule* mod){
    if (!mod) return;

    // 遍历所有一级子语句（process）
    auto& processes = const_cast<XCList<XCProcess*>&>(mod->GetProcesses());
    std::vector<std::pair<XCProcess*, XCIter<XCProcess*>>> toProcess;
    
    // 第一遍：收集需要处理的 always 语句及其迭代器
    for (auto it = processes.begin(); it != processes.end(); ++it) {
        XCProcess* proc = *it;
        if (!proc) continue;
        
        // 检查是否是 always 语句
        token_type procType = proc->GetType();
        if (procType != kTK_ALWAYS) continue;
        
        // 检查触发条件是否为 posedge 或 negedge
        XCStmt* stmt = proc->GetStmt();
        if (!stmt) continue;
        
        // 检查是否是 EventControl 语句
        if (!stmt->IsEventControlStmt()) continue;
        
        XCEventControl* eventCtrl = stmt->AsEventControlStmt();
        if (!eventCtrl) continue;
        
        // 检查事件列表是否包含 posedge 或 negedge
        bool hasEdge = false;
        const auto& sens = eventCtrl->GetSens();
        for (XCExpr* sensExpr : sens) {
            if (auto* eventExpr = dynamic_cast<XCEventExpr*>(sensExpr)) {
                token_type edge = eventExpr->GetEdge();
                if (edge == kTK_POSEDGE || edge == kTK_NEGEDGE) {
                    hasEdge = true;
                    break;
                }
            }
        }
        
        if (hasEdge) {
            toProcess.push_back({proc, it});
        }
    }
    
    // 第二遍：处理每个满足条件的 always 语句
    for (auto& pair : toProcess) {
        XCProcess* proc = pair.first;
        auto procIt = pair.second;
        
        XCStmt* stmt = proc->GetStmt();
        if (!stmt) continue;
        
        XCEventControl* eventCtrl = stmt->AsEventControlStmt();
        if (!eventCtrl) continue;
        
        // 获取 always 语句内部的语句
        XCStmt* bodyStmt = eventCtrl->GetStmt();
        if (!bodyStmt) continue;
        
        // 收集 always 语句内部引用的变量
        std::unordered_set<const void*> referencedVars;
        collectVarRefsInStmt(bodyStmt, referencedVars);
        
        if (referencedVars.empty()) continue; // 如果没有引用的变量，跳过
        
        // 生成随机变量名
        std::string regVarName = generateRandomVarName();
        
        // 获取模块的作用域和位置信息
        XCScope* moduleScope = mod;
        xcu::sourcel::SourceL loc = proc->GetLoc();
        
        // 创建 reg 变量类型（1位 reg）
        XCBuiltInType* regType = MakeBuiltInType(kTK_REG, kTK_UNDEF, false, loc);
        if (!regType) continue;
        
        // 创建 reg 变量声明，初始值为 1
        XCIntVal* initVal = MakeIntVal(1, loc);
        if (!initVal) continue;
        
        XCVar* regVar = moduleScope->MakeVar(regType, STRING::StrID(regVarName), loc, 0);
        if (!regVar) continue;
        
        // 创建对 reg 变量的引用表达式
        XCRefExpr* regVarRef = MakeRefExpr(regVar, loc);
        if (!regVarRef) continue;
        
        // 创建常量 1 的表达式
        XCIntVal* constOne = MakeIntVal(1, loc);
        if (!constOne) continue;
        
        // 创建常量 0 的表达式
        XCIntVal* constZero = MakeIntVal(0, loc);
        if (!constZero) continue;
        
        // 创建比较表达式：regVar == 1
        XCBinary* condExpr = MakeBinary(regVarRef, kTK_LOGEQ, constOne, loc);
        if (!condExpr) continue;
        
        // 创建 regVar = 0 的赋值语句（在 if 内部执行完原始语句后）
        XCRefExpr* regVarRefForReset = MakeRefExpr(regVar, loc);
        if (!regVarRefForReset) continue;
        
        XCBlockingAssign* resetAssign = MakeBlockingAssign(
            regVarRefForReset,
            nullptr,
            constZero,
            kTK_ASSIGN,
            loc
        );
        if (!resetAssign) continue;
        
        // 创建 begin-end 块，包含原始语句和 resetAssign
        XCBlock* thenBlock = moduleScope->MakeBlock(STRING::StrID(), loc);
        if (!thenBlock) continue;
        
        XCBeginEnd* thenBeginEnd = MakeBeginEnd(thenBlock, loc);
        if (!thenBeginEnd) continue;
        
        // 复制原始语句并添加到 then 块
        XCStmt* bodyCopy = static_cast<XCStmt*>(bodyStmt->Copy(false, false));
        if (!bodyCopy) continue;
        
        thenBeginEnd->AddStmt(bodyCopy);
        thenBeginEnd->AddStmt(resetAssign);
        
        // 创建 if 语句：if (regVar == 1) then ... else ...
        XCIfElse* ifStmt = MakeIfElse(condExpr, thenBeginEnd, nullptr, loc);
        if (!ifStmt) continue;
        
        // 修改原 always 语句：用 if 语句替换原始语句
        eventCtrl->SetStmt(ifStmt);
        
        // 创建新的 always 语句 b：触发条件是引用的变量发生改变（@*）
        // 创建赋值语句：regVar = 1
        XCRefExpr* regVarRef2 = MakeRefExpr(regVar, loc);
        if (!regVarRef2) continue;
        
        XCIntVal* constOne2 = MakeIntVal(1, loc);
        if (!constOne2) continue;
        
        XCBlockingAssign* assignReg = MakeBlockingAssign(
            regVarRef2,
            nullptr,
            constOne2,
            kTK_ASSIGN,
            loc
        );
        if (!assignReg) continue;
        
        // 创建 begin-end 块包含赋值语句
        XCBlock* newBlock = moduleScope->MakeBlock(STRING::StrID(), loc);
        if (!newBlock) continue;
        
        XCBeginEnd* newBeginEnd = MakeBeginEnd(newBlock, loc);
        if (!newBeginEnd) continue;
        
        newBeginEnd->AddStmt(assignReg);
        
        // 创建事件控制语句：@*（敏感所有变量）
        // 对于 @*，我们创建一个空的敏感列表，表示 @*
        XCList<XCExpr*> sensList;
        XCEventControl* newEventCtrl = MakeEventControl(sensList, newBeginEnd, loc);
        if (!newEventCtrl) continue;
        
        // 创建新的 always 语句
        XCProcess* newProc = moduleScope->MakeProcess(kTK_ALWAYS, newEventCtrl, loc);
        if (!newProc) continue;
        
        // 在原 always 语句后面插入新的 always 语句
        // 注意：我们需要在 procIt 之后插入
        auto nextIt = procIt;
        ++nextIt;
        processes.insert(nextIt, newProc);
    }
}
