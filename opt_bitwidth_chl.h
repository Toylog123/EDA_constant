#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_builder.h"
#include "ast/node/xc_number.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_scope.h"
#include "util.h"
#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <climits>
#include <string>

using namespace frontend::xcdb;

// ==================== 位宽优化功能 ====================


struct LoopInfo {
    XCStmt* loopStmt;
    const void* loopVar;
    int initValue;
    int exitValue;
    bool isValid;
    XCStmt* body;
};

// 从表达式提取常量整数值
inline bool extractConstIntValue(XCExpr* expr, int& value) {
    if (!expr || !expr->IsConstExpr(nullptr)) return false;
    
    if (auto* val = expr->ConstVal(0, nullptr)) {
        if (auto* intVal = dynamic_cast<XCIntVal*>(val)) {
            value = intVal->GetIntValue();
            return true;
        } else if (auto* radixVal = dynamic_cast<XCRadixVal*>(val)) {
            value = radixVal->GetIntValue();
            return true;
        }
    }
    return false;
}

// 收集所有数组变量
inline std::unordered_set<const void*> collectArrayVariables(XCModule* mod) {
    std::unordered_set<const void*> arrayVars;
    if (!mod) return arrayVars;
    
    const auto& sigs = mod->GetSigs();
    for (auto* sig : sigs) {
        if (!sig) continue;
        
        XCBaseSig* baseSig = dynamic_cast<XCBaseSig*>(sig);
        if (!baseSig) continue;
        
        XCType* varType = baseSig->GetSigXCType();
        if (!varType) continue;
        
        // 检查是否是数组类型
        if (dynamic_cast<XCUnpackedArrayType*>(varType) || 
            dynamic_cast<XCPackedArrayType*>(varType)) {
            arrayVars.insert(baseSig);
        }
    }
    
    return arrayVars;
}

// 收集循环信息（用于排除循环内的索引）

class LoopCollectorForBitWidth : public XCVisitor {
private:
    std::vector<LoopInfo> loops_;
    
    // 分析 for 循环的辅助函数（简化版，只用于收集循环信息）
    bool analyzeForLoopSimple(XCFor* forStmt, LoopInfo& info) {
        if (!forStmt) return false;
        
        info.loopStmt = forStmt;
        info.body = forStmt->GetBody();
        
        const auto& inits = forStmt->GetInits();
        if (inits.size() != 1) return false;
        
        XCStmt* init = *inits.begin();
        XCExpr* initLeft = df::getLeftExpr(init);
        if (!initLeft) return false;
        
        const void* loopVar = df::pickDefinedVar(initLeft);
        if (!loopVar) return false;
        info.loopVar = loopVar;
        
        XCExpr* initRight = df::getRightExpr(init);
        if (!initRight || !extractConstIntValue(initRight, info.initValue)) {
            return false;
        }
        
        XCExpr* cond = forStmt->GetCondition();
        if (!cond) return false;
        
        if (auto* bin = dynamic_cast<XCBinary*>(cond)) {
            token_type op = bin->GetOperator();
            if (op != kTK_LT && op != kTK_LEQ) return false;
            
            XCExpr* leftOp = bin->GetLeft();
            XCExpr* rightOp = bin->GetRight();
            
            if (df::pickDefinedVar(leftOp) != loopVar) return false;
            
            if (!extractConstIntValue(rightOp, info.exitValue)) {
                return false;
            }
            
            if (op == kTK_LEQ) {
                info.exitValue++;
            }
        } else {
            return false;
        }
        
        info.isValid = true;
        return true;
    }
    
public:
    void VisitXCFor(XCFor* forStmt) override {
        if (!forStmt) {
            TraverseXCFor(forStmt);
            return;
        }
        
        LoopInfo info;
        if (analyzeForLoopSimple(forStmt, info)) {
            loops_.push_back(info);
        }
        
        TraverseXCFor(forStmt);
    }
    
    void VisitXCWhile(XCWhile* whileStmt) override {
        // while 循环需要更复杂的分析，暂时跳过
        TraverseXCWhile(whileStmt);
    }
    
    void VisitXCForeach(XCForeach* foreachStmt) override {
        // foreach 循环暂时跳过
        TraverseXCForeach(foreachStmt);
    }
    
    const std::vector<LoopInfo>& getLoops() const {
        return loops_;
    }
};

inline std::vector<LoopInfo> collectAllLoops(XCModule* mod) {
    std::vector<LoopInfo> allLoops;
    if (!mod) return allLoops;
    
    LoopCollectorForBitWidth loopCollector;
    const auto& processes = mod->GetProcesses();
    for (auto* proc : processes) {
        if (proc) proc->Accept(loopCollector);
    }
    
    return loopCollector.getLoops();
}

// 检查语句是否在循环内
inline bool isStmtInLoop(XCStmt* stmt, const std::vector<LoopInfo>& loops) {
    if (!stmt) return false;
    
    XCScope* stmtScope = stmt->GetUpperScope();
    if (!stmtScope) return false;
    
    // 检查stmt是否在任何循环的body中
    for (const auto& loop : loops) {
        if (!loop.body) continue;
        
        // 检查stmtScope是否在loop.body的scope中
        XCScope* current = stmtScope;
        while (current) {
            // 检查是否是循环体或循环语句
            if (auto* be = dynamic_cast<XCBeginEnd*>(current)) {
                if (be == loop.body) {
                    return true;
                }
            }
            if (auto* loopStmt = dynamic_cast<XCStmt*>(current)) {
                if (loopStmt == loop.body || loopStmt == loop.loopStmt) {
                    return true;
                }
            }
            current = current->GetUpperScope();
        }
    }
    
    return false;
}

// 收集module中除循环外的所有常量索引
class ConstIndexCollector : public XCVisitor {
private:
    const void* targetArray_;
    std::vector<int> constIndices_;
    const std::vector<LoopInfo>& loops_;
    
public:
    ConstIndexCollector(const void* arr, const std::vector<LoopInfo>& loops) 
        : targetArray_(arr), loops_(loops) {}
    
    void VisitXCIndexedExpr(XCIndexedExpr* indexed) override {
        if (!indexed) {
            TraverseXCIndexedExpr(indexed);
            return;
        }
        
        // 检查是否是目标数组
        const void* baseVar = df::pickDefinedVar(indexed);
        if (baseVar != targetArray_) {
            TraverseXCIndexedExpr(indexed);
            return;
        }
        
        // 检查索引维度：只处理一维数组
        const auto& indexes = indexed->GetIndexes();
        if (indexes.size() != 1) {
            TraverseXCIndexedExpr(indexed);
            return;
        }
        
        // 检查索引是否是常量
        XCExpr* indexExpr = *indexes.begin();
        if (!indexExpr || !indexExpr->IsConstExpr(nullptr)) {
            TraverseXCIndexedExpr(indexed);
            return;
        }
        
        // 提取常量索引值
        int indexValue;
        if (extractConstIntValue(indexExpr, indexValue)) {
            // 检查这个索引表达式所在的语句是否在循环内
            // 通过parent_node来检查
            XCNode* parent = parent_node;
            while (parent) {
                if (auto* stmt = dynamic_cast<XCStmt*>(parent)) {
                    if (!isStmtInLoop(stmt, loops_)) {
                        // 不在循环内，记录这个索引
                        constIndices_.push_back(indexValue);
                    }
                    break;
                }
                // 继续向上查找
                XCScope* scope = parent->GetUpperScope();
                if (scope) {
                    parent = dynamic_cast<XCNode*>(scope);
                } else {
                    break;
                }
            }
        }
        
        TraverseXCIndexedExpr(indexed);
    }
    
    XCNode* parent_node = nullptr;
    
    void VisitXCStmt(XCStmt* stmt) override {
        XCNode* saved_parent = parent_node;
        parent_node = stmt;
        TraverseXCStmt(stmt);
        parent_node = saved_parent;
    }
    
    void VisitXCExpr(XCExpr* expr) override {
        XCNode* saved_parent = parent_node;
        parent_node = expr;
        TraverseXCExpr(expr);
        parent_node = saved_parent;
    }
    
    const std::vector<int>& getConstIndices() const {
        return constIndices_;
    }
};

// 修改数组变量的宽度
// 参数：
//   arrayVar: 数组变量的指针（const void*）
//   targetSize: 目标数组大小
// 返回：
//   true 表示成功修改，false 表示失败或跳过
inline bool changeArrayWidth(const void* arrayVar, long long targetSize) {
    if (!arrayVar) return false;
    
    // 获取数组变量
    XCBaseSig* baseSig = nullptr;
    if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(arrayVar))) {
        baseSig = dynamic_cast<XCBaseSig*>(node);
    }
    
    if (!baseSig) return false;
    
    // 获取当前类型
    XCType* oldType = baseSig->GetSigXCType();
    if (!oldType) return false;
    
    // 获取位置信息
    xcu::sourcel::SourceL loc = baseSig->GetLoc();
    
    // 处理 Unpacked 数组类型
    if (auto* unpackedType = dynamic_cast<XCUnpackedArrayType*>(oldType)) {
        // 获取基础类型
        XCType* baseType = unpackedType->BaseType();
        if (!baseType) return false;
        
        // 获取当前维度
        const auto& oldDims = unpackedType->UnpackedDims();
        if (oldDims.empty()) return false;
        
        // 只处理一维数组
        if (oldDims.size() != 1) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth_chl] Skipping multi-dimensional array" << std::endl;
            }
            return false;
        }
        
        // 创建新的维度范围 [0:targetSize-1]
        // 注意：数组索引从0开始，所以范围是[0:targetSize-1]
        // 由于 targetSize 可能超出 int 范围，使用 XCRadixVal 通过字符串创建
        XCIntVal* leftExpr = MakeIntVal(0, loc);
        XCExpr* rightExpr = nullptr;
        if (targetSize - 1 <= INT_MAX) {
            rightExpr = MakeIntVal(static_cast<int>(targetSize - 1), loc);
        } else {
            // 使用字符串创建大整数常量
            std::string rightValueStr = std::to_string(targetSize - 1);
            rightExpr = MakeRadixVal(XCString(rightValueStr), loc);
        }
        if (!rightExpr) return false;
        XCRange* newRange = MakeRange(leftExpr, rightExpr, kTK_UNDEF, loc);
        
        if (!newRange) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth_chl] Failed to create new range" << std::endl;
            }
            return false;
        }
        
        // 复制类型
        XCUnpackedArrayType* newType = unpackedType->Copy(false, false);
        if (!newType) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth_chl] Failed to copy array type" << std::endl;
            }
            return false;
        }
        
        // 清除旧维度并设置新维度
        newType->ClearUnpackedDims(true);
        newType->AppendDim(newRange);
        
        // 设置新类型（会自动删除旧类型）
        baseSig->SetSigXCType(newType, true);
        
        if (df::DF_VERBOSE()) {
            const STRING::StrID& name = baseSig->GetName();
            const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
            std::cout << "[opt_bitwidth_chl] Changed array '" << nameStr 
                      << "' length to [0:" << (targetSize - 1) << "]" << std::endl;
        }
        
        return true;
    }
    // 处理 Packed 数组类型
    else if (auto* packedType = dynamic_cast<XCPackedArrayType*>(oldType)) {
        // packed数组的维度修改类似，但使用PackedDims
        const auto& oldDims = packedType->PackedDims();
        if (oldDims.empty()) return false;
        
        // 只处理一维数组
        if (oldDims.size() != 1) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth_chl] Skipping multi-dimensional packed array" << std::endl;
            }
            return false;
        }
        
        // 创建新的维度范围
        XCIntVal* leftExpr = MakeIntVal(0, loc);
        XCExpr* rightExpr = nullptr;
        if (targetSize - 1 <= INT_MAX) {
            rightExpr = MakeIntVal(static_cast<int>(targetSize - 1), loc);
        } else {
            // 使用字符串创建大整数常量
            std::string rightValueStr = std::to_string(targetSize - 1);
            rightExpr = MakeRadixVal(XCString(rightValueStr), loc);
        }
        if (!rightExpr) return false;
        XCRange* newRange = MakeRange(leftExpr, rightExpr, kTK_UNDEF, loc);
        
        if (!newRange) return false;
        
        // 复制类型
        XCPackedArrayType* newType = packedType->Copy(false, false);
        if (!newType) return false;
        
        // 清除旧维度并设置新维度
        newType->ClearPackedDims(true);
        newType->AppendDim(newRange);
        
        // 设置新类型
        baseSig->SetSigXCType(newType, true);
        
        if (df::DF_VERBOSE()) {
            const STRING::StrID& name = baseSig->GetName();
            const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
            std::cout << "[opt_bitwidth_chl] Changed packed array '" << nameStr 
                      << "' length to [0:" << (targetSize - 1) << "]" << std::endl;
        }
        
    return true;
}

    return false;
}

// 优化数组位宽
inline bool optimizeArrayBitWidth(XCModule* mod) {
    if (!mod) return false;
    
    // 第一步：收集所有数组变量
    std::unordered_set<const void*> arrayVars = collectArrayVariables(mod);
    if (arrayVars.empty()) {
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_bitwidth_chl] No array variables found" << std::endl;
        }
        return false;
    }

    // 这里打印一下收集的数组变量信息
    if (df::DF_VERBOSE()) {
        std::cout << "[opt_bitwidth_chl] Collected array variables:" << std::endl;
        int idx = 0;
        for (const void* arrayVar : arrayVars) {
            std::cout << "  [" << idx++ << "] arrayVar ptr=" << arrayVar;
            // 如果可以获得名称
            if (auto* baseSig = dynamic_cast<const XCBaseSig*>(static_cast<const XCNode*>(arrayVar))) {
                const STRING::StrID& name = baseSig->GetName();
                const XCString& nameStr = XCNode::PrintVerilogIdentifier(name);
                if (!nameStr.empty()) {
                    std::cout << ", name=" << nameStr;
                }
            }
            std::cout << std::endl;
        }
    }

    // 第二步：将所有数组宽度调整至5000000000
    const long long TARGET_ARRAY_SIZE = 5000000000LL;
    bool changed = false;
    
    for (const void* arrayVar : arrayVars) {
        if (changeArrayWidth(arrayVar, TARGET_ARRAY_SIZE)) {
            changed = true;
        }
    }
    
    return changed;
}

// 主优化函数
inline void opt_bitwidth_chl(XCModule* mod) {
    if (!mod) return;
    
    if (df::DF_VERBOSE()) {
        std::cout << "[opt_bitwidth_chl] Starting bitwidth optimization" << std::endl;
    }
    
    // 执行位宽优化
    optimizeArrayBitWidth(mod);
    
    if (df::DF_VERBOSE()) {
        std::cout << "[opt_bitwidth_chl] Bitwidth optimization completed" << std::endl;
    }
}

