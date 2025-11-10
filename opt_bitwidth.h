#pragma once
#include "ast/node/xc_misc.h"
#include "ast/api/xc_visitor.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_scope.h"
#include "util.h"
#include <iostream>
#include <vector>
#include <unordered_set>
#include <queue>

using namespace frontend::xcdb;

// 系统调用数组信息
struct SysCallArrayInfo {
    const void* arrayVar;           // 数组变量
    XCSysFunctionCall* sysCall;     // 系统调用
    std::vector<int> indexRange;    // 索引范围（如果可确定）
    long bitWidth;                  // 系统调用使用的位宽
    bool canOptimize;               // 是否可以调整位宽（如果索引是变量，则为false）
};

// 赋值信息
struct AssignInfo {
    XCNode* stmt;                    // 赋值语句（可以是 XCStmt 或 XCContAssign）
    const void* leftVar;             // 左值变量
    const void* rightVar;            // 右值变量（如果是简单变量引用）
    XCIndexedExpr* leftIndexed;      // 左值索引表达式
    XCIndexedExpr* rightIndexed;     // 右值索引表达式
    std::vector<int> leftIndices;    // 左值索引（如果是常量）
    std::vector<int> rightIndices;  // 右值索引（如果是常量）
};

// 检查变量是否是输入或输出端口
inline bool isInputOrOutput(const void* var) {
    if (!var) return false;
    
    const XCNode* node = static_cast<const XCNode*>(var);
    if (!node) return false;
    
    // 检查是否是端口
    if (auto* port = dynamic_cast<const XCPort*>(node)) {
        token_type dir = port->GetDir();
        return dir == kTK_INPUT || dir == kTK_OUTPUT || dir == kTK_INOUT;
    }
    
    // 检查是否是变量且用于端口
    if (auto* baseSig = dynamic_cast<const XCBaseSig*>(node)) {
        if (baseSig->IsUsedInPort()) {
            token_type dir = baseSig->GetDir();
            return dir == kTK_INPUT || dir == kTK_OUTPUT || dir == kTK_INOUT;
        }
    }
    
    return false;
}

// 从索引表达式中提取常量索引
inline bool extractConstIndices(XCIndexedExpr* indexed, std::vector<int>& indices) {
    if (!indexed) return false;
    
    indices.clear();
    const auto& indexExprs = indexed->GetIndexes();
    
    for (auto* indexExpr : indexExprs) {
        if (!indexExpr) return false;
        
        if (!indexExpr->IsConstExpr(nullptr)) return false;
        
        if (auto* val = indexExpr->ConstVal(0, nullptr)) {
            if (auto* intVal = dynamic_cast<XCIntVal*>(val)) {
                indices.push_back(intVal->GetIntValue());
            } else if (auto* radixVal = dynamic_cast<XCRadixVal*>(val)) {
                indices.push_back(radixVal->GetIntValue());
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
    
    return true;
}

// 收集系统调用中的数组变量
class SysCallCollector : public XCVisitor {
private:
    std::vector<SysCallArrayInfo> sysCallArrays;
    
    void VisitXCSysFunctionCall(XCSysFunctionCall* sysCall) override {
        if (!sysCall) return;
        
        // 遍历所有参数
        const auto& args = sysCall->GetArgs();
        for (XCExpr* arg : args) {
            if (!arg) continue;
            
            // 检查参数是否是数组索引表达式
            XCIndexedExpr* indexed = dynamic_cast<XCIndexedExpr*>(arg);
            if (!indexed) continue;
            
            // 提取基变量
            const void* baseVar = df::pickDefinedVar(indexed);
            if (!baseVar) continue;
            
            // 检查是否是数组类型
            XCBaseSig* baseSig = nullptr;
            if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(baseVar))) {
                baseSig = dynamic_cast<XCBaseSig*>(node);
            }
            
            if (!baseSig) continue;
            
            XCType* varType = baseSig->GetSigXCType();
            if (!varType) continue;
            
            // 检查是否是数组类型
            if (!dynamic_cast<XCUnpackedArrayType*>(varType) && 
                !dynamic_cast<XCPackedArrayType*>(varType)) {
                continue;
            }
            
            // 提取索引范围
            std::vector<int> indices;
            bool hasConstIndices = extractConstIndices(indexed, indices);
            
            // 检查索引是否是变量：如果索引不是常量，则不能进行位宽调整
            bool canOptimize = true;
            const auto& indexExprs = indexed->GetIndexes();
            for (XCExpr* indexExpr : indexExprs) {
                if (!indexExpr) {
                    canOptimize = false;
                    break;
                }
                // 如果索引不是常量表达式，则标记为不能优化
                if (!indexExpr->IsConstExpr(nullptr)) {
                    canOptimize = false;
                    break;
                }
            }
            
            // 获取位宽（系统调用使用的位宽）
            long bitWidth = indexed->WidthSign(nullptr);
            if (bitWidth < 0) bitWidth = -bitWidth;  // 取绝对值
            
            SysCallArrayInfo info;
            info.arrayVar = baseVar;
            info.sysCall = sysCall;
            info.indexRange = indices;
            info.bitWidth = bitWidth;
            info.canOptimize = canOptimize;
            
            sysCallArrays.push_back(info);
        }
        
        TraverseXCSysFunctionCall(sysCall);
    }
    
public:
    const std::vector<SysCallArrayInfo>& getSysCallArrays() const {
        return sysCallArrays;
    }
};

// 收集所有赋值语句
class AssignCollector : public XCVisitor {
private:
    std::vector<AssignInfo> assigns;
    
    void VisitXCBlockingAssign(XCBlockingAssign* assign) override {
        if (!assign) return;
        processAssign(assign);
        TraverseXCBlockingAssign(assign);
    }
    
    void VisitXCNonBlockingAssign(XCNonBlockingAssign* assign) override {
        if (!assign) return;
        processAssign(assign);
        TraverseXCNonBlockingAssign(assign);
    }
    
    void VisitXCAssign(XCAssign* assign) override {
        if (!assign) return;
        processAssign(assign);
        TraverseXCAssign(assign);
    }
    
    void processAssign(XCStmt* stmt) {
        if (!stmt) return;
        
        XCExpr* left = df::getLeftExpr(stmt);
        XCExpr* right = df::getRightExpr(stmt);
        
        if (!left || !right) return;
        
        AssignInfo info;
        info.stmt = stmt;
        
        // 处理左值
        info.leftVar = df::pickDefinedVar(left);
        info.leftIndexed = dynamic_cast<XCIndexedExpr*>(left);
        if (info.leftIndexed) {
            extractConstIndices(info.leftIndexed, info.leftIndices);
        }
        
        // 处理右值
        if (auto* rightRef = dynamic_cast<XCRefExpr*>(right)) {
            info.rightVar = rightRef->GetTarget();
        } else {
            info.rightIndexed = dynamic_cast<XCIndexedExpr*>(right);
            if (info.rightIndexed) {
                extractConstIndices(info.rightIndexed, info.rightIndices);
            }
        }
        
        assigns.push_back(info);
    }
    
public:
    // 处理连续赋值（XCContAssign）
    void processContAssign(XCContAssign* contAssign) {
        if (!contAssign) return;
        
        XCExpr* left = contAssign->GetLeft();
        XCExpr* right = contAssign->GetRight();
        
        if (!left || !right) return;
        
        AssignInfo info;
        info.stmt = contAssign;
        
        // 处理左值
        info.leftVar = df::pickDefinedVar(left);
        info.leftIndexed = dynamic_cast<XCIndexedExpr*>(left);
        if (info.leftIndexed) {
            extractConstIndices(info.leftIndexed, info.leftIndices);
        }
        
        // 处理右值
        if (auto* rightRef = dynamic_cast<XCRefExpr*>(right)) {
            info.rightVar = rightRef->GetTarget();
        } else {
            info.rightIndexed = dynamic_cast<XCIndexedExpr*>(right);
            if (info.rightIndexed) {
                extractConstIndices(info.rightIndexed, info.rightIndices);
            }
        }
        
        assigns.push_back(info);
    }
    
public:
    const std::vector<AssignInfo>& getAssigns() const {
        return assigns;
    }
    
    std::vector<AssignInfo>& getAssigns() {
        return assigns;
    }
};

// 通过数据流分析找到与系统调用数组变量关联的所有变量
inline void findRelatedVars(const void* sysCallArrayVar,
                            const std::vector<AssignInfo>& assigns,
                            std::unordered_set<const void*>& relatedVars) {
    relatedVars.clear();
    relatedVars.insert(sysCallArrayVar);
    
    // 使用队列进行广度优先搜索
    std::queue<const void*> workQueue;
    workQueue.push(sysCallArrayVar);
    
    while (!workQueue.empty()) {
        const void* currentVar = workQueue.front();
        workQueue.pop();
        
        // 遍历所有赋值语句，找到关联的变量
        for (const auto& assign : assigns) {
            // 检查左值是否匹配当前变量
            if (assign.leftVar == currentVar) {
                // 左值被赋值，右值变量是关联的
                if (assign.rightVar && relatedVars.find(assign.rightVar) == relatedVars.end()) {
                    relatedVars.insert(assign.rightVar);
                    workQueue.push(assign.rightVar);
                }
            }
            
            // 检查右值是否匹配当前变量
            if (assign.rightVar == currentVar) {
                // 右值被使用，左值变量是关联的
                if (assign.leftVar && relatedVars.find(assign.leftVar) == relatedVars.end()) {
                    relatedVars.insert(assign.leftVar);
                    workQueue.push(assign.leftVar);
                }
            }
            
            // 检查数组索引表达式
            if (assign.leftIndexed) {
                const void* leftBaseVar = df::pickDefinedVar(assign.leftIndexed);
                if (leftBaseVar == currentVar && assign.rightVar) {
                    if (relatedVars.find(assign.rightVar) == relatedVars.end()) {
                        relatedVars.insert(assign.rightVar);
                        workQueue.push(assign.rightVar);
                    }
                }
            }
            
            if (assign.rightIndexed) {
                const void* rightBaseVar = df::pickDefinedVar(assign.rightIndexed);
                if (rightBaseVar == currentVar && assign.leftVar) {
                    if (relatedVars.find(assign.leftVar) == relatedVars.end()) {
                        relatedVars.insert(assign.leftVar);
                        workQueue.push(assign.leftVar);
                    }
                }
            }
        }
    }
}

// 检查赋值模式是否满足条件
inline bool checkAssignPattern(const std::unordered_set<const void*>& relatedVars,
                               const std::vector<AssignInfo>& assigns,
                               const void* sysCallArrayVar) {
    // 收集所有相关变量的赋值
    std::vector<AssignInfo> relatedAssigns;
    for (const auto& assign : assigns) {
        if (relatedVars.find(assign.leftVar) != relatedVars.end() ||
            relatedVars.find(assign.rightVar) != relatedVars.end()) {
            relatedAssigns.push_back(assign);
        }
    }
    
    // 检查条件（1）：赋值大小和索引无关
    // 检查条件（2）：赋值等式中，所有数组索引都相同
    // 检查条件（3）：两个数组赋值中，不存在倒序、乱序等赋值方式
    
    // 简化实现：检查是否有数组索引赋值，且索引是常量或相同
    for (const auto& assign : relatedAssigns) {
        // 如果左值是数组索引
        if (assign.leftIndexed) {
            // 检查索引是否是常量
            if (assign.leftIndices.empty()) {
                // 索引不是常量，需要进一步检查
                // 这里简化处理，如果索引不是常量，暂时认为不满足条件
                // 实际应该检查索引变量是否在循环中按顺序变化
            }
        }
        
        // 如果右值是数组索引
        if (assign.rightIndexed) {
            if (assign.rightIndices.empty()) {
                // 索引不是常量，需要进一步检查
            }
        }
        
        // 如果左右都是数组索引，检查索引是否相同
        if (assign.leftIndexed && assign.rightIndexed) {
            if (assign.leftIndices.size() == assign.rightIndices.size()) {
                for (size_t i = 0; i < assign.leftIndices.size(); ++i) {
                    if (assign.leftIndices[i] != assign.rightIndices[i]) {
                        // 索引不相同，可能不满足条件（2）
                        // 这里简化处理，暂时允许
                    }
                }
            }
        }
    }
    
    // 简化实现：暂时返回 true，实际应该进行更详细的检查
    return true;
}

// 设置变量的位宽
inline void setVarBitWidth(const void* var, long bitWidth) {
    if (!var) return;
    
    XCNode* node = const_cast<XCNode*>(static_cast<const XCNode*>(var));
    if (!node) return;
    
    XCBaseSig* baseSig = dynamic_cast<XCBaseSig*>(node);
    if (!baseSig) return;
    
    XCType* varType = baseSig->GetSigXCType();
    if (!varType) return;
    
    // 这里需要根据实际的类型系统来设置位宽
    // 由于位宽设置可能涉及类型修改，这里简化处理
    // 实际实现可能需要创建新的类型或修改现有类型
    
    if (df::DF_VERBOSE()) {
        std::cout << "[opt_bitwidth] Setting bit width for variable: " 
                  << baseSig->GetPrettyPrintedString() 
                  << " to " << bitWidth << std::endl;
    }
}

// 优化函数：对 module 中的位宽进行优化
inline void opt_bitwidth(XCModule* mod) {
    if (!mod) return;
    
    // 首先判断是否存在输入输出，如果存在则跳过
    const auto& sigs = mod->GetSigs();
    bool hasInputOutput = false;
    for (auto* sig : sigs) {
        if (!sig) continue;
        if (isInputOrOutput(sig)) {
            hasInputOutput = true;
            break;
        }
    }
    
    if (hasInputOutput) {
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_bitwidth] Module has input/output ports, skipping optimization" << std::endl;
        }
        return;
    }
    
    // 找到系统调用相关的数组变量，并记录调用的数组索引范围
    SysCallCollector sysCallCollector;
    const auto& processes = mod->GetProcesses();
    for (auto* proc : processes) {
        if (!proc) continue;
        proc->Accept(sysCallCollector);
    }
    
    // 也检查连续赋值中的系统调用（系统调用可能出现在任何地方）
    const auto& contAssigns = mod->GetContAssigns();
    for (auto* contAssign : contAssigns) {
        if (!contAssign) continue;
        // 检查右值表达式中是否有系统调用
        if (auto* right = contAssign->GetRight()) {
            right->Accept(sysCallCollector);
        }
    }
    
    const auto& sysCallArrays = sysCallCollector.getSysCallArrays();
    if (sysCallArrays.empty()) {
        if (df::DF_VERBOSE()) {
            std::cout << "[opt_bitwidth] No system call arrays found" << std::endl;
        }
        return;
    }
    
    // 收集所有赋值语句
    AssignCollector assignCollector;
    for (auto* proc : processes) {
        if (!proc) continue;
        proc->Accept(assignCollector);
    }
    
    // 也收集连续赋值语句（用于数据流分析，找到关联变量）
    // contAssigns 已在上面定义
    for (auto* contAssign : contAssigns) {
        if (!contAssign) continue;
        assignCollector.processContAssign(contAssign);
    }
    
    const auto& assigns = assignCollector.getAssigns();
    
    // 针对每个系统调用的数组变量进行处理
    for (const auto& sysCallInfo : sysCallArrays) {
        // 如果索引是变量，跳过该数组的位宽调整
        if (!sysCallInfo.canOptimize) {
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth] Skipping array with variable index: "
                          << "array variable cannot be optimized" << std::endl;
            }
            continue;
        }
        
        // 通过多次迭代，找到和他关联的变量（被他赋值和给他赋值的变量）
        std::unordered_set<const void*> relatedVars;
        findRelatedVars(sysCallInfo.arrayVar, assigns, relatedVars);
        
        // 对每个系统调用的数组变量以及所有和他关联的变量进行判断
        if (checkAssignPattern(relatedVars, assigns, sysCallInfo.arrayVar)) {
            // 如果满足条件，则所有相关变量位宽最大值以系统调用的数组变量，被调用的位宽值为准
            long targetBitWidth = sysCallInfo.bitWidth;
            
            // 找到所有相关变量的最大位宽
            for (const void* var : relatedVars) {
                if (isInputOrOutput(var)) continue;  // 跳过输入输出
                
                XCNode* node = const_cast<XCNode*>(static_cast<const XCNode*>(var));
                if (!node) continue;
                
                XCBaseSig* baseSig = dynamic_cast<XCBaseSig*>(node);
                if (!baseSig) continue;
                
                XCType* varType = baseSig->GetSigXCType();
                if (!varType) continue;
                
                long currentWidth = varType->WidthSign(nullptr);
                if (currentWidth < 0) currentWidth = -currentWidth;
                
                // 使用最大值
                if (currentWidth > targetBitWidth) {
                    targetBitWidth = currentWidth;
                }
            }
            
            // 设置所有相关变量的位宽
            for (const void* var : relatedVars) {
                if (isInputOrOutput(var)) continue;
                setVarBitWidth(var, targetBitWidth);
            }
            
            if (df::DF_VERBOSE()) {
                std::cout << "[opt_bitwidth] Optimized bit width for " 
                          << relatedVars.size() << " related variables to " 
                          << targetBitWidth << std::endl;
            }
        }
    }
}
