#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_builder.h"
#include "util.h"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <unordered_map>
#include <algorithm>

namespace df {
using namespace frontend::xcdb;

// 辅助结构：存储数组赋值信息
struct ArrayAssignInfo {
    XCContAssign* assign;
    XCIndexedExpr* indexedExpr;  // 左值的索引表达式
    const void* baseVar;         // 基变量
    std::vector<int> indices;    // 索引值（常量索引）
    XCExpr* rightExpr;            // 右值表达式
};

// 提取索引表达式的常量索引值
inline bool extractConstIndices(XCIndexedExpr* indexedExpr, std::vector<int>& indices) {
    if (!indexedExpr) return false;
    
    indices.clear();
    const auto& indexExprs = indexedExpr->GetIndexes();
    
    for (auto* indexExpr : indexExprs) {
        if (!indexExpr) return false;
        
        // 检查是否为常量表达式
        if (!indexExpr->IsConstExpr(nullptr)) return false;
        
        // 获取常量值
        if (auto* val = indexExpr->ConstVal(0, nullptr)) {
            if (auto* intVal = dynamic_cast<XCIntVal*>(val)) {
                indices.push_back(intVal->GetIntValue());
            } else if (auto* radixVal = dynamic_cast<XCRadixVal*>(val)) {
                indices.push_back(radixVal->GetIntValue());
            } else {
                return false;  // 不是整数常量
            }
        } else {
            return false;
        }
    }
    
    return true;
}

// 合并索引范围：将 [3,2,1] 转换为 [1:3] 这样的范围表示
// 这里简化处理，只对一维数组进行范围合并
inline void optimizeIndexRanges(std::vector<ArrayAssignInfo>& assigns) {
    // 按索引值排序
    std::sort(assigns.begin(), assigns.end(), 
        [](const ArrayAssignInfo& a, const ArrayAssignInfo& b) {
            if (a.indices.size() != b.indices.size()) {
                return a.indices.size() < b.indices.size();
            }
            for (size_t i = 0; i < a.indices.size(); ++i) {
                if (a.indices[i] != b.indices[i]) {
                    return a.indices[i] < b.indices[i];
                }
    }
    return false;
        });
}




inline void opt_assign(XCModule* mod) {

    if (!mod) return;
    
    // 只处理 XCContAssign（module 级别的连续赋值，目标一定是全局变量）
    const auto& contAssigns = mod->GetContAssigns();
    
    // 收集给数组类型变量的赋值
    std::unordered_map<const void*, std::vector<ArrayAssignInfo>> arrayAssignsMap;
    
    for (auto* contAssign : contAssigns) {
        if (!contAssign) continue;
        
        XCExpr* left = contAssign->GetLeft();
        XCExpr* right = contAssign->GetRight();
        
        if (!left || !right) continue;
        
        // 检查左值是否为数组索引表达式
        XCIndexedExpr* indexedExpr = dynamic_cast<XCIndexedExpr*>(left);
        if (!indexedExpr) continue;
        
        // 提取基变量
        const void* baseVar = pickDefinedVar(left);
        if (!baseVar) continue;
        
        // 检查是否为数组类型（XCContAssign 的目标一定是全局变量）
        XCBaseSig* baseSig = nullptr;
        if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(baseVar))) {
            baseSig = dynamic_cast<XCBaseSig*>(node);
        }
        
        if (!baseSig) continue;
        
        XCType* varType = baseSig->GetSigXCType();
        if (!varType) continue;
        
        // 检查是否为数组类型
        if (!dynamic_cast<XCUnpackedArrayType*>(varType) && 
            !dynamic_cast<XCPackedArrayType*>(varType)) {
            continue;  // 不是数组类型，跳过
        }
        
        // 提取常量索引
        std::vector<int> indices;
        if (!extractConstIndices(indexedExpr, indices)) {
            // 如果不是常量索引，跳过（只处理常量索引的情况）
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Skipping non-const index assignment" << std::endl;
            }
            continue;
        }
        
        // 添加到对应数组的赋值列表
        ArrayAssignInfo info;
        info.assign = contAssign;
        info.indexedExpr = indexedExpr;
        info.baseVar = baseVar;
        info.indices = indices;
        info.rightExpr = right;
        
        arrayAssignsMap[baseVar].push_back(info);
    }
    
    // 如果没有数组赋值，直接返回
    if (arrayAssignsMap.empty()) {
        if (DF_VERBOSE()) {
            std::cout << "[opt_assign] No array assignments found" << std::endl;
        }
        return;
    }
    
    if (DF_VERBOSE()) {
        std::cout << "[opt_assign] Found " << arrayAssignsMap.size() 
                  << " arrays with assignments" << std::endl;
    }
    
    // 获取位置信息
    xcu::sourcel::SourceL loc = arrayAssignsMap.begin()->second[0].assign->GetLoc();
    
    // 为每个数组创建优化函数
    for (auto& entry : arrayAssignsMap) {
        const void* baseVar = entry.first;
        std::vector<ArrayAssignInfo>& assigns = entry.second;
        
        if (assigns.empty()) continue;
        
        // 优化索引范围（排序）
        optimizeIndexRanges(assigns);
        
        // 获取数组类型（用于函数返回类型）
        XCBaseSig* baseSig = nullptr;
        if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(baseVar))) {
            baseSig = dynamic_cast<XCBaseSig*>(node);
        }
        
        if (!baseSig) continue;
        
        XCType* arrayType = baseSig->GetSigXCType();
        if (!arrayType) continue;
        
        // 生成唯一符号名
        STRING::StrID funcId = mod->GenerateUniqueSymbolName("Func_temp");
        
        // 创建函数（返回类型为数组类型）
        XCFunc* assignFunc = mod->MakeFunc(funcId, false, loc);
        if (!assignFunc) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create function" << std::endl;
            }
            continue;
        }
        
        // 设置函数的上层作用域为module
        assignFunc->SetUpperScope(mod);
        
        // 设置函数生命周期
        assignFunc->SetLifetime(frontend::xcdb::kTK_AUTOMATIC);
        
        // 设置函数返回类型为数组类型
        XCType* retType = nullptr;
        if (auto* unpackedType = dynamic_cast<XCUnpackedArrayType*>(arrayType)) {
            retType = unpackedType->Copy();
        } else if (auto* packedType = dynamic_cast<XCPackedArrayType*>(arrayType)) {
            retType = packedType->Copy();
        }
        if (!retType) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create return type" << std::endl;
            }
            continue;
        }
        assignFunc->SetRetType(retType, true);
        
        // 获取函数的返回变量（如果不存在则创建）
        XCBaseSig* returnVar = assignFunc->GetReturnVar();
        if (!returnVar) {
            // 如果 GetReturnVar 返回 nullptr，手动创建返回变量
            XCVar* newReturnVar = assignFunc->MakeVar(assignFunc->GetRetType()->Copy(), 
                                                      assignFunc->GetName(), loc);
            if (!newReturnVar) {
                if (DF_VERBOSE()) {
                    std::cout << "[opt_assign] Failed to create function return variable" << std::endl;
                }
                continue;
            }
            // 标记为函数返回变量
            newReturnVar->SetFuncRetVariable(true);
            // 确保返回变量的作用域正确设置
            newReturnVar->SetUpperScope(assignFunc);
            returnVar = newReturnVar;
        }
        
        if (!returnVar) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to get or create function return variable" << std::endl;
            }
            continue;
        }
        
        // 收集所有assign语句右值表达式中引用的变量（使用set自动去重）
        std::unordered_set<const void*> referencedVars;
        for (auto& info : assigns) {
            if (info.rightExpr) {
                collectVarRefs(info.rightExpr, referencedVars);
            }
        }
        
        // 保持参数顺序（原始变量，用于函数调用时传递参数）
        std::vector<const void*> paramOrder;
        
        // 为每个引用的变量创建函数参数
        for (const void* var : referencedVars) {
            if (!var) continue;
            
            // 获取变量的类型和名称
            XCBaseSig* baseSig = nullptr;
            if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(var))) {
                baseSig = dynamic_cast<XCBaseSig*>(node);
            }
            
            if (!baseSig) continue;
            
            XCType* varType = baseSig->GetSigXCType();
            if (!varType) continue;
            
            // 生成参数名
            STRING::StrID paramId = assignFunc->GenerateUniqueSymbolName("__param_");
            
            // 创建参数类型（复制变量类型）
            XCType* paramType = varType->Copy();
            if (!paramType) {
                if (DF_VERBOSE()) {
                    std::cout << "[opt_assign] Failed to copy parameter type" << std::endl;
                }
                continue;
            }
            
            // 使用 MakeParam 创建函数参数
            XCBaseSig* in_sig = assignFunc->MakeVar(paramType, paramId, loc);
            if (!in_sig) {
                if (DF_VERBOSE()) {
                    std::cout << "[opt_assign] Failed to create param for variable" << std::endl;
                }
                continue;
            }
            in_sig->SetDir(kTK_INPUT);
           
            
            // 创建端口并关联到参数
            XCPort* port = assignFunc->MakePort(in_sig->GetName(), loc);
            if (port) {
                // 设置端口方向
                port->SetDir(kTK_INPUT);
                
                // 创建参数引用表达式作为端口的低连接（low connection）
                // 对于函数/任务，端口名和低连接名相同
                XCRefExpr* paramRef = MakeRefExpr(in_sig, loc);
                if (paramRef) {
                    port->SetLowConn(paramRef);
                }
                
            }
            
            // 保存原始变量以保持顺序（用于函数调用时传递参数）
            paramOrder.push_back(var);
        }
        
        // 创建函数体的begin-end块
        XCBlock* funcBlock = mod->MakeBlock(STRING::StrID(), loc);
        if (!funcBlock) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create function block" << std::endl;
            }
            continue;
        }
        funcBlock->SetUpperScope(assignFunc);
        
        XCBeginEnd* funcBody = MakeBeginEnd(funcBlock, loc);
        if (!funcBody) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create function body" << std::endl;
            }
            continue;
        }
        funcBody->SetBlockScope(funcBlock);
        
        // 在函数体中：将所有赋值转换为阻塞赋值语句
        // 按照排序后的顺序执行赋值，直接赋值给函数名（隐式返回变量）
        for (auto& info : assigns) {
            // 创建函数返回变量的引用表达式（函数名作为返回变量）
            XCRefExpr* funcNameRef = MakeRefExpr(returnVar, loc);
            if (!funcNameRef) continue;
            
            // 创建索引表达式：funcName[indices...]
            XCIndexedExpr* funcIndexedExpr = MakeIndexedExpr(loc);
            if (!funcIndexedExpr) continue;
            
            // 设置前缀为函数名引用
            funcIndexedExpr->SetPrefix(funcNameRef);
            
            // 添加索引（使用常量值）
            for (int idx : info.indices) {
                XCIntVal* idxVal = MakeIntVal(idx, loc);
                if (idxVal) {
                    funcIndexedExpr->AppendIndex(idxVal);
                }
            }
            
            // 复制右值表达式（直接使用原始变量，不替换为参数）
            XCExpr* rightCopy = static_cast<XCExpr*>(info.rightExpr->Copy());
            if (!rightCopy) continue;
            
            // 创建阻塞赋值语句：funcName[indices] = rightExpr
        XCBlockingAssign* blockingAssign = MakeBlockingAssign(
                funcIndexedExpr,
            nullptr,  // control
            rightCopy,
            kTK_EQUAL,  // op_type
                info.assign->GetLoc()
        );
        
        if (blockingAssign) {
                funcBody->AddStmt(blockingAssign);
            }
        }
        
        // std::cout<<"funcBody size: "<<funcBody->GetStmts().size()<<std::endl;
    
        // 将函数体设置为函数的语句
        assignFunc->InsertStmt(funcBody);
        if (DF_VERBOSE()) {
            std::cout << "[opt_assign] Created function " << assignFunc->GetPrettyPrintedString() << " with " 
                      << funcBody->GetStmts().size() << " statements" << std::endl;
        }
       
        // 创建函数调用表达式：Func()
        XCFunctionCall* funcCall = MakeFuncCall(loc);
        if (!funcCall) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create function call" << std::endl;
            }
            continue;
        }
        
        // 设置函数调用的目标函数
        funcCall->SetFunction(assignFunc, true);
        
        // 验证参数数量是否一致
        const auto& funcParams = assignFunc->GetParameters();
        if (DF_VERBOSE()) {
            std::cout << "[opt_assign] Function has " << funcParams.size() 
                      << " parameters, will pass " << paramOrder.size() << " arguments" << std::endl;
        }
        
        // 添加函数调用参数：按照参数顺序添加原始变量的引用
        // 注意：paramOrder 的顺序必须与参数创建时的顺序一致
        for (const void* var : paramOrder) {
            if (!var) continue;
            
            // 获取原始变量
            XCBaseSig* origVar = nullptr;
            if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(var))) {
                origVar = dynamic_cast<XCBaseSig*>(node);
            }
            
            if (!origVar) continue;
            
            // 创建原始变量的引用表达式作为参数
            XCRefExpr* argRef = MakeRefExpr(origVar, loc);
            if (argRef) {
                funcCall->AppendArg(argRef);
            }
        }
        
        
        // 创建基变量的引用表达式
        XCRefExpr* baseVarRef = MakeRefExpr(baseSig, loc);
        if (!baseVarRef) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create base variable reference" << std::endl;
            }
            continue;
        }
        
        // 创建新的assign语句：assign baseArray = Func()
        XCContAssign* newAssign = mod->MakeContAssign(baseVarRef, funcCall, loc);
        if (!newAssign) {
            if (DF_VERBOSE()) {
                std::cout << "[opt_assign] Failed to create new assign statement" << std::endl;
            }
            continue;
        }
            
        // 删除原来的assign语句
        for (auto& info : assigns) {
            if (info.assign) {
                mod->RemoveContAssign(info.assign, false);
            }
        }
        
        if (DF_VERBOSE()) {
            std::cout << "[opt_assign] Optimization completed for array. Created assign " 
                      << assignFunc->GetPrettyPrintedString() << "()" << std::endl;
        }
    }






}

}