#include <cstdio>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <string>
#include <typeinfo>
#include <cstdlib>
#include <fstream>

#include "opt_concat.h"
#include "opt_one_or_zero_expr.h"
#include "opt_constant.h"
#include "opt_copy_propagate.h"
#include "opt_deadcode_eliminate.h"
#include "opt_loop_motion.h"
#include "opt_alway.h"
#include "opt_assign.h"

#include "df_framework.h"
#include "df_cfg_build.h"
#include "df_reaching_defs.h"
#include "df_live_vars.h"
#include "df_avail_exprs.h"
// #include "df_optimizer_impl.h"
#include "ast/node/xc_design.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_scope.h"
#include "util.h"

using namespace frontend::xcdb;
using namespace df;

// =======================================================
// ① 编译期默认调试开关（你可以在源文件里直接改 0/1）
//    0 = 默认安静
//    1 = 默认啰嗦
// =======================================================
#ifndef DF_DEBUG_DEFAULT
#define DF_DEBUG_DEFAULT 1
#endif

// =======================================================
// ② 运行时开关：DF_DEBUG=1 会覆盖编译期的默认值
//    注意：这不会改 galaxsim 的命令行，只是你在 shell 里先 export 一下
// =======================================================
inline bool DF_VERBOSE() {
    const char* env = std::getenv("DF_DEBUG");
    if (env) {
        // 只要设置了 DF_DEBUG，就按环境变量来
        return std::string(env) == "1";
    }
    // 否则按编译期默认值
    return DF_DEBUG_DEFAULT != 0;
}



// =======================================================
// 主遍历 + 优化
// =======================================================
class DesignWalker : public XCVisitor {
    int stepCount = 0;
    int lib_num=0;
    int mod_num=0;
    int proc_num=0;
    std::unordered_set<const void*> currentGlobalVars;  // 当前module的全局变量集合
public:
    void VisitXCDesign(XCDesign* d) override {
        // if (DF_VERBOSE()) {
        //     std::cout << "[DesignWalker] VisitXCDesign" << std::endl;
        // }
        for (auto lib : d->GetLibraries()) {
            if(DF_VERBOSE())
                std::cout<<"\t\t XCLibrary ID: "<<lib_num++<<std::endl;
            for (auto mod : lib->GetModules()) {
                if(DF_VERBOSE())
                    std::cout<<"\t\t XCModule ID: "<<mod_num++<<std::endl;
                
            // mod->Accept(pass);
                // std::cout<<"mod::::"<<mod->GetPrettyPrintedString()<<std::endl;
                // 在module级别收集全局变量
                currentGlobalVars.clear();
                collectGlobalVars(mod, currentGlobalVars);
                
                // 调用优化函数，传入全局变量集合
                opt_always(mod, currentGlobalVars);
                // continue;
                opt_assign(mod);
                continue;
                
                if(DF_VERBOSE()) {
                    std::cout << "\t\t\t Global variables count: " << currentGlobalVars.size() << std::endl;
                }
                
                for (auto proc : mod->GetProcesses()) {
                    if(DF_VERBOSE())
                        std::cout<<"\t\t XCProcess ID: "<<proc_num++<<std::endl;
                    // if (DF_VERBOSE())
                    //     std::cout << "  -> process @" << (void*)proc << std::endl;
                    VisitXCProcess(proc);
                    // proc->Accept(pass);                    
                }
                
            }
        }
    }


    void VisitXCProcess(XCProcess* p) override {
        // std::cout<<"VisitXCProcess:-"<<p->GetPrettyPrintedString()<<std::endl;
        
        // return;
        if (!p) return;
        
        // 检查process是否在函数内部，如果是则跳过优化
        XCScope* upperScope = p->GetUpperScope();
        while (upperScope) {
            if (dynamic_cast<XCFunc*>(upperScope)) {
                // 在函数内部，跳过优化
                if (DF_VERBOSE()) {
                    std::cout << "\t\t\t Skipping process in function" << std::endl;
                }
                return;
            }
            upperScope = upperScope->GetUpperScope();
        }

        opt_concat(p);
        opt_one_or_zero_expr(p);
        // return;

        const int MAX_PASSES = 10;
        bool changed;
        bool one_circle_changed=true;
        int passNum = 0;
        CFG g;
        

        while (one_circle_changed && passNum < MAX_PASSES) {
            passNum++;
            changed = false;
            one_circle_changed=false;

            if (DF_VERBOSE()) {
                std::cout << "[Round " << passNum<<"]" << std::endl;
            }

            // 1) 每次优化后重新构建 CFG（因为AST可能已被修改）
            
            if (!buildCFG(p, g)) {
                // CFG为空，无法继续优化
                break;
            }
            
            if (DF_VERBOSE()) {
                std::ofstream ofs("./cfg.step." + std::to_string(++stepCount));
                g.dump_to_file(ofs);
                ofs.flush();
                ofs.close();
            }
            
            // 输出CFG到控制台，统计结果。
            if(DF_VERBOSE())
                g.dump_to_console();

            // if(DF_VERBOSE()){
            //     // rd.dump(std::cout);
            //     // lv.dump(std::cout);
            //     // ae.dump(std::cout);
            // }
            

            //////////////////////////////////////////////////////构建RD流图///////////////////////////////////////////////////////////
            Solver<Def,DefHash> rd(g, Direction::Forward,  MeetOp::Union);
            rd.initialize([&](BasicBlock& bb, Solver<Def,DefHash>::State& S){
                computeGenRD(bb, S);
            });
            // 在所有 GEN 计算完后，计算所有块的 KILL
            computeKillRD(g, rd.states);
            rd.solve();

            //***************************基于RD流图的优化**********************************
            changed= ConstantOptimizer::optimize(p, g, rd.states, currentGlobalVars);
            // changed= CopyPropagator::propagate(p, g, rd.states) || changed;

            // 如果常量传播修改了AST，需要重新生成CFG
            if (changed) {
                one_circle_changed=true;
                // if (DF_VERBOSE()) {
                //     std::cout << "[Pass " << passNum << "] Constant propagation changed AST, rebuilding CFG...\n";
                // }
                // if (!buildCFG(p, g)) {
                //     break;
                // }
                // changed=false;
            }

            

            //////////////////////////////////////////////////////构建LV流图///////////////////////////////////////////////////////////
            Solver<VarRef,VarHash> lv(g, Direction::Backward, MeetOp::Union);
            lv.initialize([&](BasicBlock& bb, Solver<VarRef,VarHash>::State& S){
                computeGenKillLV(bb, S);
            });
            lv.solve();

            /*****************************基于LV流图的优化********************************** */
            bool lv_all_empty = true;
            for (auto &up : g.blocks) {
                auto &S = lv.states[up->id];
                if (!S.IN.empty() || !S.OUT.empty()) {
                    lv_all_empty = false;
                    break;
                }
            }
            
            if (!lv_all_empty) {
                changed = DeadCodeEliminator::eliminate(p, g, lv.states, currentGlobalVars);
            } else if (DF_VERBOSE()) {
                std::cout << "[Pass " << passNum << "] LV is empty → skip DCE.\n";
            }

            // 如果死代码消除修改了AST，需要重新生成CFG
            if (changed) {
                one_circle_changed=true;
                if (DF_VERBOSE()) {
                    std::cout << "[Pass " << passNum << "] Dead code elimination changed AST, rebuilding CFG...\n";
                }
                if (!buildCFG(p, g)) {
                    break;
                }
                changed=false;
            }

            ////////////////////////////////////////////////////构建AE流图///////////////////////////////////////////////////////////

            // 第一步：收集所有表达式（ALL_EXPR）
            std::unordered_set<ExprKey, ExprKeyHash> allExprs;
            collectAllExprs(g, allExprs);
            
            // 第二步：构建可用表达式流图
            Solver<ExprKey,ExprKeyHash> ae(g, Direction::Forward, MeetOp::Intersection);
            ae.initialize([&](BasicBlock& bb, Solver<ExprKey,ExprKeyHash>::State& S){
                computeGenKillAE(bb, S, allExprs);
            });
            ae.solve();

            // 
            
            /*****************************基于AE流图的优化********************************** */
            
            if (passNum == 1) {
                // 重新构建 RD 流图，用于循环不变量外提
                Solver<Def,DefHash> rd_for_loop(g, Direction::Forward,  MeetOp::Union);
                rd_for_loop.initialize([&](BasicBlock& bb, Solver<Def,DefHash>::State& S){
                    computeGenRD(bb, S);
                });
                // 在所有 GEN 计算完后，计算所有块的 KILL
                computeKillRD(g, rd_for_loop.states);
                rd_for_loop.solve();

                changed = LoopInvariantMotion::hoist(p, g, ae.states, rd_for_loop.states, currentGlobalVars);
                if (changed){
                    one_circle_changed=true;
                }
            }

            // std::cout<<"--------------------------------"<<std::endl;

        }

        




    }
};

// =======================================================
// 入口：赛方会来调，不要改签名
// =======================================================
extern "C" void CTOptimizations(frontend::xcdb::XCDesign* design) {
    // return;
    if (DF_VERBOSE())
        std::cout << "[CTOptimizations] entry, design=" <<std::endl;


    if (!design) {
        if (DF_VERBOSE())
            std::cout << "\t\t design is null.\n";
        return;
    }

    
    DesignWalker w;
    w.VisitXCDesign(design);

    if(DF_VERBOSE())
        std::cout << "[version 2.0.0 CTOptimizations] done.\n";
}

struct Pass : XCListener {
    // void PostAction(XCModule* node) override { 
    //         std::cout<<node->GetXCClassName()<<"-:-"<<node->GetPrettyPrintedString()<<std::endl;
    // }

    void PostAction(XCProcess* node) override { 
            // std::cout<<node->GetXCClassName()<<"-:-"<<node->GetPrettyPrintedString()<<std::endl;
            std::cout<<node->GetXCClassName()<<"(with GetStmt):-"<<node->GetStmt()->GetPrettyPrintedString()<<std::endl;
            if(node->GetStmt()->IsBeginEndStmt()){
                for(auto* s_stmt:node->GetStmt()->AsBeginEndStmt()->GetBlockScope()->GetSigs()){
                std::cout<<"with process->GetStmt()->GetStmts():-"<<s_stmt->GetPrettyPrintedString()<<std::endl;
            }
            }
            
            // std::cout<<"GetLabelScope:\t"<<node->GetStmt()->GetLabelScope() ->GetPrettyPrintedString()<<std::endl;
    }
    // void PostAction(XCExpr* node) override { 
    //     std::cout<<node->GetXCClassName()<<"-:\t"<<node->GetPrettyPrintedString()<<std::endl;
    // }
    // void PostAction(XCStmt* node) override { 
    //     std::cout<<node->GetXCClassName()<<"::\t"<<node->GetPrettyPrintedString()<<std::endl;
    // }

//     // void PostAction(XCLibrary* node) override { 
//     //     std::cout<<node->GetXCClassName()<<"::\t"<<node->GetPrettyPrintedString()<<std::endl;
//     // }


//     // void PostAction(XCRefExpr* node) override { 
//     //     std::cout<<node->GetPrettyPrintedString()<<":"<<node->GetXCClassName()<<":"<<node->IsConstExpr()<<":"<<node->GetOrigName()<<":"<<node->GetName()<<std::endl;
//     //     // MakeEmptyStmt();
//     // }

        // void PostAction(XCScope* node) override { 
        // std::cout<<node->GetXCClassName()<<"-:\t"<<node->GetPrettyPrintedString()<<std::endl;
        // }

        // void PostAction(XCBlock* node) override {
        //     std::cout<<node->GetXCClassName()<<std::endl; 
        //     for(auto* xcp:node->GetSigs()){
        //         std::cout<<"\t"<<xcp->GetPrettyPrintedString();
        //     }
        //     std::cout<<std::endl;
        // }

//     void PostAction(XCBlock* node) override { 
//         int random_num = 100 + rand() % 900;
//         // std::cout << "[RANDOM] 三位随机数: " << random_num << std::endl;

//         std::cout<<"000"<<random_num<<"\t"<<node->GetXCClassName()<<"\tchlout:\t"<<node->GetPrettyPrintedString()<<random_num<<"\t111"<<std::endl;
        
    
} pass;


// if (DF_VERBOSE()) {
            //     std::cout << "[Pass " << passNum << "] Const=" << constChanged
            //             //   << " Copy=" << copyChanged
            //             //   << " DCE="  << deadChanged
            //             //   << " Loop=" << loopChanged
            //               << " → changed=" << changed << std::endl;
            //     std::cout << "[Pass " << passNum << "] --- final states ---\n";
            //     rd.dump(std::cout);
            //     // lv.dump(std::cout);
            //     // ae.dump(std::cout);
            //     // reportRD(p, g, rd.states);
            //     // reportLV(p, g, lv.states);
            //     // reportAE(p, g, ae.states);
            // }
            
// void reportLV(XCProcess* p,
    //               CFG& g,
    //               std::unordered_map<int, Solver<VarRef,VarHash>::State>& st) {
    //     std::printf("[LV] process @%p blocks=%zu\n", (void*)p, g.blocks.size());
    //     for (auto &up : g.blocks) {
    //         auto &S = st[up->id];
    //         std::printf("  [BB#%d]\n", up->id);
    //         dumpSetDetailed("IN",  S.IN);
    //         dumpSetDetailed("OUT", S.OUT);
    //     }
    // }

    // void reportRD(XCProcess* p,
    //               CFG& g,
    //               std::unordered_map<int, Solver<Def,DefHash>::State>& st) {
    //     std::printf("[RD] process @%p blocks=%zu\n", (void*)p, g.blocks.size());
    //     for (auto &up : g.blocks) {
    //         auto &S = st[up->id];
    //         std::printf("  [BB#%d]\n", up->id);
    //         dumpSetDetailed("IN",  S.IN);
    //         dumpSetDetailed("OUT", S.OUT);
    //     }
    // }

    // void reportAE(XCProcess* p,
    //               CFG& g,
    //               std::unordered_map<int, Solver<ExprKey,ExprKeyHash>::State>& st) {
    //     std::printf("[AE] process @%p blocks=%zu\n", (void*)p, g.blocks.size());
    //     for (auto &up : g.blocks) {
    //         auto &S = st[up->id];
    //         std::printf("  [BB#%d]\n", up->id);
    //         dumpSetDetailed("IN",  S.IN);
    //         dumpSetDetailed("OUT", S.OUT);
    //     }
    // }

    // =======================================================
// 打印集合的小工具
// =======================================================
// template <class T>
// inline void print_one_elem(const T &e, int idx) {
//     // 针对不同类型分别处理
//     // 1. ExprKey
//     if constexpr (std::is_same<T, ExprKey>::value) {
        // std::printf("      [%d] ExprKey: shape @%p, operands=[", idx, e.shape);
        // for (size_t i = 0; i < e.operands.size(); ++i) {
        //     std::printf("%p", e.operands[i]);
        //     if (i + 1 != e.operands.size())
        //         std::printf(", ");
        // }
        // std::printf("]\n");

        // std::printf("      [%d] ExprKey: shape @%s, ", idx, e->GetPrettyPrintedString());
//     }
//     // 2. VarRef
//     else if constexpr (std::is_same<T, VarRef>::value) {
//         std::printf("      [%d] VarRef: var @%p\n", idx, e.var);
//     }
//     // 3. Def
//     else if constexpr (std::is_same<T, Def>::value) {
//         std::printf("      [%d] Def: var @%p, site @%p\n", idx, e.var, (const void*)e.site);
//     }
//     // 4. Fallback
//     else {
//         std::printf("      [%d] @%p (type=%s)\n", idx, (const void*)&e, typeid(T).name());
//     }
// }
    // if(ExprKey* expr_key = dynamic_cast<ExprKey*>(e)) {
    //     std::printf("      [%d] @%s (type=%s)\n", idx, expr_key->shape->GetPrettyPrintedString(), expr_key->shape->GetXCClassName());
    // }
    // else if(VarRef* var_ref = dynamic_cast<VarRef*>(e)) {
    //     std::printf("      [%d] @%s (type=%s)\n", idx, var_ref->var->GetPrettyPrintedString(), var_ref->var->GetXCClassName());
    // }
    // else {
    //     std::printf("      [%d] @%s (type=%s)\n", idx, e.GetPrettyPrintedString(), e.GetClassID());
    // }


// template <class Elem, class Hash>
// void dumpSetDetailed(const char *tag, const std::unordered_set<Elem, Hash> &S, int limit = 6) {
//     std::printf("    %s: size=%zu\n", tag, S.size());
//     int c = 0;
//     for (auto &e : S) {
//         if (c >= limit) {
//             std::printf("      ... (%zu more)\n", S.size() - c);
//             break;
//         }
//         print_one_elem(e, c++);
//     }
// }