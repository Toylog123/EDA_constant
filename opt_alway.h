#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_builder.h"
#include "ast/token/xc_token.h"
#include "util.h"
#include <unordered_set>
#include <cstdlib>
#include <ctime>
#include <random>
#include <vector>
#include <cctype>

using namespace frontend::xcdb;

// 收集语句中引用的所有变量（不包含被赋值的变量）（需要修改）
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

inline void opt_always(XCModule* mod, const std::unordered_set<const void*>& globalVars){
    if (!mod) return;
    // std::cout<<"mod::::"<<mod->GetPrettyPrintedString()<<std::endl;
    // 遍历所有一级子语句（process）
    auto& processes = const_cast<XCList<XCProcess*>&>(mod->GetProcesses());
    std::vector<std::pair<XCProcess*, XCIter<XCProcess*>>> toProcess;
    if (processes.size() > 10){
        return;
    }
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
        
        // 检查 always 下直接是否是 if 语句，如果是则跳过
        XCStmt* bodyStmt = eventCtrl->GetStmt();
        if (bodyStmt && bodyStmt->IsIfElseStmt()) {
            continue;  // 如果直接是 if 语句，跳过处理
        }
        
        // std::cout<<"eventCtrl::"<<eventCtrl->GetXCClassName()<<"\t"<<eventCtrl->GetPrettyPrintedString()<<std::endl;
        // 检查事件列表是否包含 posedge 或 negedge，且信号名称包含 "clk"
        bool hasEdge = false;
        const auto& sens = eventCtrl->GetSens();
        for (XCExpr* sensExpr : sens) {
            // std::cout<<"sensExpr=="<<sensExpr->GetXCClassName()<<"\t"<<sensExpr->GetPrettyPrintedString()<<std::endl;
 
            if (auto* eventExpr = dynamic_cast<XCEventExpr*>(sensExpr)) {
                token_type edge = eventExpr->GetEdge();

                // std::cout<<"edge:::"<<edge<<"\ttype::"<<eventExpr->GetTypeToken();
                // std::cout<<std::endl;
                if (edge == kTK_POSEDGE || edge == kTK_NEGEDGE) {
                    hasEdge = true;
                }
            }
        }
        
        // 只有当有边沿信号且信号名称包含 "clk" 时才继续检查
        if (!hasEdge) {
            continue;
        }
        
        // 检查 always 语句块内是否存在循环，并统计顶层语句数量
        bool hasLoop = false;
        unsigned stmtCount = 0;
        
        // 递归检查语句中是否包含循环
        struct LoopChecker : public XCVisitor {
            bool& hasLoop;
            LoopChecker(bool& h) : hasLoop(h) {}
            
            void VisitXCWhile(XCWhile* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            void VisitXCFor(XCFor* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            void VisitXCDoWhile(XCDoWhile* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            void VisitXCForeach(XCForeach* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            void VisitXCForever(XCForever* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            void VisitXCRepeat(XCRepeat* node) override {
                hasLoop = true;  // 找到循环，立即返回，不再遍历
            }
            
            // 重写 TraverseXCBeginEnd 以在找到循环后停止遍历
            // void TraverseXCBeginEnd(XCBeginEnd* node) {
            //     if (hasLoop) return;
            //     XCVisitor::TraverseXCBeginEnd(node);
            // }
            
            // // 重写 TraverseXCIfElse 以在找到循环后停止遍历
            // void TraverseXCIfElse(XCIfElse* node) {
            //     if (hasLoop) return;
            //     XCVisitor::TraverseXCIfElse(node);
            // }
            
            // // 重写 TraverseXCStmt 以在找到循环后停止遍历
            // void TraverseXCStmt(XCStmt* node) {
            //     if (hasLoop) return;
            //     XCVisitor::TraverseXCStmt(node);
            // }
        };
        
        // 统计顶层语句数量
        if (auto* be = dynamic_cast<XCBeginEnd*>(bodyStmt)) {
            // 如果是 begin-end 块，统计其中的顶层语句数量
            stmtCount = be->GetStmts().size();
            if (stmtCount < 5) {
                // 检查是否存在循环
                LoopChecker loopChecker(hasLoop);
                bodyStmt->Accept(loopChecker);
            }
        } else {
            // 如果不是 begin-end 块，只有一条语句
            stmtCount = 1;
            // 检查是否存在循环
            LoopChecker loopChecker(hasLoop);
            bodyStmt->Accept(loopChecker);
        }
        
        // 如果不存在循环且语句数量小于5，则跳过
        if (!hasLoop && stmtCount < 5) {
            continue;
        }
        
        // 满足所有条件，添加到处理列表
        toProcess.push_back({proc, it});
    }
    

    XCList<XCVar*> varList;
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
        
        // 过滤出全局变量（只处理全局变量的引用）
        std::unordered_set<const void*> referencedGlobalVars;
        for (const void* var : referencedVars) {
            if (df::isGlobalVariable(var, globalVars)) {
                referencedGlobalVars.insert(var);
            }
        }
        
        if (referencedGlobalVars.empty()) continue; // 如果没有引用的全局变量，跳过
        
        // 生成随机变量名
        std::string regVarName = generateRandomVarName();
        
        // 获取模块的作用域和位置信息
        XCScope* moduleScope = mod;
        xcu::sourcel::SourceL loc = proc->GetLoc();
        
        // 创建 reg 变量类型（1位 reg）
        XCBuiltInType* regType = MakeBuiltInType(kTK_REG, kTK_UNDEF, false, loc);
        if (!regType) continue;
        
        // 创建 reg 变量声明
        XCVar* regVar = moduleScope->MakeVar(regType, STRING::StrID(regVarName), loc, 0);
        if (!regVar) continue;
        
        
        varList.push_back(regVar);
        
        // 创建对 reg 变量的引用表达式
        XCRefExpr* regVarRef = MakeRefExpr(regVar, loc);
        if (!regVarRef) continue;
        
        // ////////////////////////在原始always中，添加判断regVar是否为1的判断语句//////////////////////////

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
            kTK_EQUAL,
            loc
        );
        if (!resetAssign) continue;
        
        // 创建 begin-end 块，包含原始语句和 resetAssign
        XCBlock* thenBlock = moduleScope->MakeBlock(STRING::StrID(), loc);
        if (!thenBlock) continue;
        
        
        // 设置 thenBlock 的上层作用域为 eventCtrl 所在的 scope（即 proc 的 scope）
        // 获取 eventCtrl 的上层作用域
        XCScope* eventCtrlScope = eventCtrl->GetUpperScope();
        if (!eventCtrlScope) {
            // 如果 eventCtrl 没有上层作用域，使用 moduleScope 作为后备
            eventCtrlScope = moduleScope;
        }
        thenBlock->SetUpperScope(eventCtrlScope);
        
        XCBeginEnd* thenBeginEnd = MakeBeginEnd(thenBlock, loc);
        if (!thenBeginEnd) continue;
        
        // 确保 thenBeginEnd 的 BlockScope 正确设置
        // MakeBeginEnd 应该会自动设置 BlockScope，但为了安全起见，我们显式设置
        thenBeginEnd->SetBlockScope(thenBlock);
        
        // 确保 thenBeginEnd 的上层作用域正确设置
        // XCBeginEnd 的上层作用域应该通过其关联的 XCBlock 设置
        // 我们已经设置了 thenBlock 的上层作用域为 eventCtrlScope
        
        // 复制原始语句并添加到 then 块
        // XCStmt* bodyCopy = static_cast<XCStmt*>(bodyStmt->Copy(false, false));
        // if (!bodyCopy) continue;
        
        thenBeginEnd->AddStmt(bodyStmt);
        thenBeginEnd->AddStmt(resetAssign);
        
        // 创建 if 语句：if (regVar == 1) then ... else ...
        XCIfElse* ifStmt = MakeIfElse(condExpr, thenBeginEnd, nullptr, loc);
        if (!ifStmt) continue;
        
        // 确保 ifStmt 的上层作用域正确设置
        // ifStmt 的上层作用域应该通过 SetStmt 自动设置，但为了安全起见，我们确保 eventCtrlScope 已经设置
        if (!eventCtrlScope) {
            // 如果 eventCtrlScope 为空，使用 moduleScope 作为后备
            eventCtrlScope = moduleScope;
        }
        
        // 修改原 always 语句：用 if 语句替换原始语句
        eventCtrl->ReplaceStmt(bodyStmt, ifStmt,false);
        
        
        // continue;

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
            kTK_EQUAL,
            loc
        );
        if (!assignReg) continue;
        
        // 创建 begin-end 块包含赋值语句
        XCBlock* newBlock = moduleScope->MakeBlock(STRING::StrID(), loc);
        if (!newBlock) continue;
        
        // 设置 newBlock 的上层作用域为 moduleScope
        newBlock->SetUpperScope(moduleScope);
        
        XCBeginEnd* newBeginEnd = MakeBeginEnd(newBlock, loc);
        if (!newBeginEnd) continue;
        
        // 确保 newBeginEnd 的 BlockScope 正确设置
        // MakeBeginEnd 应该会自动设置 BlockScope，但为了安全起见，我们显式设置
        newBeginEnd->SetBlockScope(newBlock);
        
        // 确保 newBeginEnd 的上层作用域正确设置
        // XCBeginEnd 的上层作用域应该通过其关联的 XCBlock 设置
        // 我们已经设置了 newBlock 的上层作用域为 moduleScope
        
        newBeginEnd->AddStmt(assignReg);
        
        // 创建事件控制语句：敏感引用的全局变量
        // 为每个全局变量创建事件表达式并添加到敏感列表
        XCList<XCExpr*> sensList;
        for (const void* var : referencedGlobalVars) {
            // 将 void* 转换为 XCVar*
            XCVar* globalVar = const_cast<XCVar*>(static_cast<const XCVar*>(var));
            if (!globalVar) continue;
            
            // 创建变量的引用表达式
            XCRefExpr* varRef = MakeRefExpr(globalVar, loc);
            if (!varRef) continue;
            // std::cout<<"varRef++"<<varRef->GetPrettyPrintedString()<<std::endl;
            // 创建事件表达式（kTK_EVENT 表示敏感变量变化，不需要 edge）kTK_UNDEF
            XCEventExpr* eventExpr = MakeEventExpr(kTK_EVENT, varRef, nullptr, loc)->AsEventExpr();
            // eventExpr->AsEventExpr();
            eventExpr->SetEdge(kTK_UNDEF);
            // std::cout<<"eventExpr++"<<eventExpr->GetXCClassName()<<"\t"<<eventExpr->GetEdge()<<eventExpr->GetTypeToken()<<"\t"<<eventExpr->GetPrettyPrintedString()<<std::endl;
            if (!eventExpr) continue;
            
            sensList.push_back(eventExpr);
        }
        
        XCEventControl* newEventCtrl = MakeEventControl(sensList, newBeginEnd, loc);
        if (!newEventCtrl) continue;
        
        // 确保 newEventCtrl 的上层作用域正确设置
        // newEventCtrl 的上层作用域应该通过 MakeProcess 自动设置
        
        // 创建新的 always 语句
        XCProcess* newProc = moduleScope->MakeProcess(kTK_ALWAYS, newEventCtrl, loc);
        
        if (!newProc) continue;
        
        // std::cout<<"pre_add   mod----"<<mod->GetPrettyPrintedString()<<std::endl;
        // mod->AppendProcess(newProc);
        // 在原 always 语句后面插入新的 always 语句
        // 注意：我们需要在 procIt 之后插入
        // auto nextIt = procIt;
        // ++nextIt;
        // processes.insert(nextIt, newProc);
        // std::cout<<"mod----"<<mod->GetPrettyPrintedString()<<std::endl;
        
    }

    // 创建 begin-end 块包含赋值语句
    // 为 initial 块获取一个合适的 Loc（使用模块的 Loc 或第一个变量的 Loc）
    xcu::sourcel::SourceL initLoc;
    if (!varList.empty() && varList.front()) {
        initLoc = varList.front()->GetLoc();
    } else if (mod) {
        initLoc = mod->GetLoc();
    }
    
    XCBlock* newBlock = mod->MakeBlock(STRING::StrID(), initLoc);
    if (newBlock) {
        // 设置 newBlock 的上层作用域为 mod
        newBlock->SetUpperScope(mod);
    }
    XCBeginEnd* newBeginEnd = MakeBeginEnd(newBlock, initLoc);
    if (!newBeginEnd) {
        // 如果 newBeginEnd 创建失败，跳过后续处理
        return;
    }
    
    // 确保 newBeginEnd 的 BlockScope 正确设置
    // MakeBeginEnd 应该会自动设置 BlockScope，但为了安全起见，我们显式设置
    if (newBlock) {
        newBeginEnd->SetBlockScope(newBlock);
    }
    
    // 确保 newBeginEnd 的上层作用域正确设置
    // XCBeginEnd 的上层作用域应该通过其关联的 XCBlock 设置
    // 我们已经设置了 newBlock 的上层作用域为 mod
    
    for(XCVar* var_t: varList){
        XCIntVal* initVal = MakeIntVal(1, initLoc);
        if (!initVal) continue;
        XCRefExpr* regVarRef = MakeRefExpr(var_t, initLoc);

        XCBlockingAssign* stmt= MakeBlockingAssign(regVarRef,
            nullptr,
            initVal,
            kTK_EQUAL,
            initLoc);
        
        newBeginEnd->AddStmt(stmt);
        // std::cout<<"newBeginEnd--"<<newBeginEnd->GetPrettyPrintedString()<<std::endl;

    }
    XCProcess* newProc_init = mod->MakeProcess(kTK_INITIAL, newBeginEnd, initLoc);


}
