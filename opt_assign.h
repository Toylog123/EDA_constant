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

// 调试开关
inline bool DF_VERBOSE_ASSIGN() {
    const char* env = std::getenv("DF_DEBUG");
    if (env) {
        return std::string(env) == "1";
    }
    return false;
}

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
            if (DF_VERBOSE_ASSIGN()) {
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
        if (DF_VERBOSE_ASSIGN()) {
            std::cout << "[opt_assign] No array assignments found" << std::endl;
        }
        return;
    }
    
    if (DF_VERBOSE_ASSIGN()) {
        std::cout << "[opt_assign] Found " << arrayAssignsMap.size() 
                  << " arrays with assignments" << std::endl;
    }
    
    // 获取位置信息
    xcu::sourcel::SourceL loc = arrayAssignsMap.begin()->second[0].assign->GetLoc();
    
    // 为每个数组创建优化函数
    static int funcCounter = 0;
    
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
        
        // 创建函数名
        std::string funcName = "__opt_assign_array_" + std::to_string(funcCounter++);
        
        // 创建函数（返回类型为数组类型）
        XCFunc* assignFunc = mod->MakeFunc(STRING::StrID(funcName), false, loc);
        if (!assignFunc) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create function" << std::endl;
            }
            continue;
        }
        
        // 设置函数的上层作用域为module
        assignFunc->SetUpperScope(mod);
        
        // 设置函数返回类型为数组类型
        XCType* retType = nullptr;
        if (auto* unpackedType = dynamic_cast<XCUnpackedArrayType*>(arrayType)) {
            retType = unpackedType->Copy(false, false);
        } else if (auto* packedType = dynamic_cast<XCPackedArrayType*>(arrayType)) {
            retType = packedType->Copy(false, false);
        }
        if (retType) {
            assignFunc->SetRetType(retType, true);
        }
        
        // 创建函数体的begin-end块
        XCBlock* funcBlock = mod->MakeBlock(STRING::StrID(), loc);
        if (!funcBlock) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create function block" << std::endl;
            }
            continue;
        }
        funcBlock->SetUpperScope(assignFunc);
        
        XCBeginEnd* funcBody = MakeBeginEnd(funcBlock, loc);
        if (!funcBody) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create function body" << std::endl;
            }
            continue;
        }
        funcBody->SetBlockScope(funcBlock);
        
        // 创建函数内部临时数组变量（用于返回）
        std::string tempArrayName = "__opt_assign_temp_array_" + std::to_string(funcCounter);
        
        // 复制数组类型
        XCType* tempArrayType = nullptr;
        if (auto* unpackedType = dynamic_cast<XCUnpackedArrayType*>(arrayType)) {
            tempArrayType = unpackedType->Copy(false, false);
        } else if (auto* packedType = dynamic_cast<XCPackedArrayType*>(arrayType)) {
            tempArrayType = packedType->Copy(false, false);
        }
        
        if (!tempArrayType) continue;
        
        // 创建临时数组变量
        XCVar* tempArrayVar = funcBlock->MakeVar(tempArrayType, STRING::StrID(tempArrayName), loc, 0);
        if (!tempArrayVar) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create temp array variable" << std::endl;
            }
            continue;
        }
        
        // 在函数体中：将所有赋值转换为阻塞赋值语句
        // 按照排序后的顺序执行赋值
        for (auto& info : assigns) {
            // 复制左值表达式（使用临时数组）
            XCRefExpr* tempArrayRef = MakeRefExpr(tempArrayVar, loc);
            if (!tempArrayRef) continue;
            
            // 创建索引表达式：tempArray[indices...]
            XCIndexedExpr* tempIndexedExpr = MakeIndexedExpr(loc);
            if (!tempIndexedExpr) continue;
            
            // 设置前缀
            tempIndexedExpr->SetPrefix(tempArrayRef);
            
            // 添加索引（使用常量值）
            for (int idx : info.indices) {
                XCIntVal* idxVal = MakeIntVal(idx, loc);
                if (idxVal) {
                    tempIndexedExpr->AppendIndex(idxVal);
                }
            }
            
            // 复制右值表达式
            XCExpr* rightCopy = static_cast<XCExpr*>(info.rightExpr->Copy(false, false));
            if (!rightCopy) continue;
            
            // 创建阻塞赋值语句
            XCBlockingAssign* blockingAssign = MakeBlockingAssign(
                tempIndexedExpr,
                nullptr,  // control
                rightCopy,
                kTK_EQUAL,  // op_type
                info.assign->GetLoc()
            );
            
            if (blockingAssign) {
                funcBody->AddStmt(blockingAssign);
            }
        }
        
        // 添加return语句（返回临时数组）
        XCRefExpr* returnRef = MakeRefExpr(tempArrayVar, loc);
        if (returnRef) {
            XCReturn* returnStmt = MakeReturn(returnRef, loc);
            if (returnStmt) {
                funcBody->AddStmt(returnStmt);
            }
        }
        
        // 将函数体设置为函数的语句
        XCEmpty* emptyStmt = MakeEmptyStmt(loc);
        if (emptyStmt) {
            assignFunc->ReplaceStmt(emptyStmt, funcBody, true);
        }
        
        if (DF_VERBOSE_ASSIGN()) {
            std::cout << "[opt_assign] Created function " << funcName << " with " 
                      << funcBody->GetStmts().size() << " statements" << std::endl;
        }
        
        // 创建函数调用表达式：Func()
        XCFunctionCall* funcCall = MakeFuncCall(loc);
        if (!funcCall) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create function call" << std::endl;
            }
            continue;
        }
        
        // 设置函数调用的目标函数
        funcCall->SetFunction(assignFunc, true);
        
        // 创建基变量的引用表达式
        XCRefExpr* baseVarRef = MakeRefExpr(baseSig, loc);
        if (!baseVarRef) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create base variable reference" << std::endl;
            }
            continue;
        }
        
        // 创建新的assign语句：assign baseArray = Func()
        XCContAssign* newAssign = mod->MakeContAssign(baseVarRef, funcCall, loc);
        if (!newAssign) {
            if (DF_VERBOSE_ASSIGN()) {
                std::cout << "[opt_assign] Failed to create new assign statement" << std::endl;
            }
            continue;
        }
        
        // 删除原来的assign语句
        for (auto& info : assigns) {
            if (info.assign) {
                mod->RemoveContAssign(info.assign, true);
            }
        }
        
        if (DF_VERBOSE_ASSIGN()) {
            std::cout << "[opt_assign] Optimization completed for array. Created assign " 
                      << funcName << "()" << std::endl;
        }
    }
}

}