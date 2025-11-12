// #pragma once
// #include "ast/node/xc_misc.h"
// #include "ast/api/xc_visitor.h"
// #include "ast/node/xc_expr.h"
// #include "ast/node/xc_stmt.h"
// #include "ast/node/xc_builder.h"
// #include "ast/token/xc_token.h"
// #include "ast/node/xc_scope.h"
// #include "util.h"
// #include <iostream>
// #include <vector>
// #include <unordered_set>

// using namespace frontend::xcdb;

// // ==================== 辅助结构和函数 ====================

// // 循环信息
// struct LoopInfo {
//     XCStmt* loopStmt;              // 循环语句（XCFor, XCWhile, XCForeach）
//     const void* loopVar;           // 循环变量
//     int initValue;                 // 初始值（常量）
//     int exitValue;                 // 退出值（常量）
//     bool isValid;                  // 是否满足优化条件
//     XCStmt* body;                  // 循环体
// };

// // 数组引用信息
// struct ArrayRefInfo {
//     const void* arrayVar;          // 数组变量
//     std::vector<int> indices;      // 索引值（如果是常量）
//     bool isConstIndex;             // 索引是否为常量
//     XCExpr* indexExpr;             // 索引表达式（如果非常量）
// };

// // 检查变量是否是输入或输出端口
// inline bool isInputOrOutput(const void* var) {
//     if (!var) return false;
//     const XCNode* node = static_cast<const XCNode*>(var);
//     if (!node) return false;
    
//     if (auto* port = dynamic_cast<const XCPort*>(node)) {
//         token_type dir = port->GetDir();
//         return dir == kTK_INPUT || dir == kTK_OUTPUT || dir == kTK_INOUT;
//     }
    
//     if (auto* baseSig = dynamic_cast<const XCBaseSig*>(node)) {
//         if (baseSig->IsUsedInPort()) {
//             token_type dir = baseSig->GetDir();
//             return dir == kTK_INPUT || dir == kTK_OUTPUT || dir == kTK_INOUT;
//         }
//     }
    
//     return false;
// }

// // 从表达式提取常量整数值
// inline bool extractConstIntValue(XCExpr* expr, int& value) {
//     if (!expr || !expr->IsConstExpr(nullptr)) return false;
    
//     if (auto* val = expr->ConstVal(0, nullptr)) {
//         if (auto* intVal = dynamic_cast<XCIntVal*>(val)) {
//             value = intVal->GetIntValue();
//             return true;
//         } else if (auto* radixVal = dynamic_cast<XCRadixVal*>(val)) {
//             value = radixVal->GetIntValue();
//             return true;
//         }
//     }
//     return false;
// }

// // 检查表达式是否是 i = i + 1 或 i++ 的形式
// inline bool isIncrementByOne(XCStmt* stmt, const void* loopVar) {
//     if (!stmt || !loopVar) return false;
    
//     // 检查是否是赋值语句
//     XCExpr* left = df::getLeftExpr(stmt);
//     if (!left) return false;
    
//     const void* leftVar = df::pickDefinedVar(left);
//     if (leftVar != loopVar) return false;
    
//     // 检查右值是否是 i + 1 的形式
//     XCExpr* right = df::getRightExpr(stmt);
//     if (!right) return false;
    
//     // 检查是否是二元表达式
//     if (auto* bin = dynamic_cast<XCBinary*>(right)) {
//         token_type op = bin->GetOperator();
//         if (op == kTK_PLUS) {
//             XCExpr* leftOp = bin->GetLeft();
//             XCExpr* rightOp = bin->GetRight();
            
//             // 检查是否是 i + 1 或 1 + i
//             if (leftOp && df::pickDefinedVar(leftOp) == loopVar) {
//                 int constVal;
//                 if (extractConstIntValue(rightOp, constVal) && constVal == 1) {
//                     return true;
//                 }
//             }
//             if (rightOp && df::pickDefinedVar(rightOp) == loopVar) {
//                 int constVal;
//                 if (extractConstIntValue(leftOp, constVal) && constVal == 1) {
//                     return true;
//                 }
//             }
//         }
//     }
    
//     return false;
// }

// // 检查循环体内数组访问是否严格为 f[i] 形式
// // 要求：索引必须是单变量且是循环变量，其他所有情况都判定为不可优化
// inline bool checkArrayAccessPattern(XCStmt* body, const void* loopVar) {
//     if (!body || !loopVar) return false;
    
//     struct ArrayAccessChecker : public XCVisitor {
//         const void* loopVar_;
//         bool isValid_;
        
//         ArrayAccessChecker(const void* lv) : loopVar_(lv), isValid_(true) {}
        
//         void VisitXCIndexedExpr(XCIndexedExpr* indexed) override {
//             if (!isValid_ || !indexed) return;
            
//             // 检查索引维度：只处理一维数组
//             const auto& indexes = indexed->GetIndexes();
//             if (indexes.size() != 1) {
//                 // 多维数组，标记为无效
//                 isValid_ = false;
//                 return;
//             }
            
//             // 检查索引表达式：必须是单变量且是循环变量
//             XCExpr* indexExpr = *indexes.begin();
//             if (!indexExpr) {
//                 isValid_ = false;
//                 return;
//             }
            
//             // 严格禁止常量索引（如 f[5]），因为常量索引的值可能在中间被改变
//             if (indexExpr->IsConstExpr(nullptr)) {
//                 // 常量索引，标记为无效
//                 isValid_ = false;
//                 return;
//             }
            
//             // 索引必须是简单的变量引用（XCRefExpr）
//             XCRefExpr* refExpr = dynamic_cast<XCRefExpr*>(indexExpr);
//             if (!refExpr) {
//                 // 不是简单的变量引用（可能是表达式如 i+1, i*2 等），标记为无效
//                 isValid_ = false;
//                 return;
//             }
            
//             // 检查引用的变量是否是循环变量
//             const void* indexVar = refExpr->GetTarget();
//             if (indexVar != loopVar_) {
//                 // 索引变量不是循环变量，标记为无效
//                 isValid_ = false;
//                 return;
//             }
            
//             // 通过检查，继续遍历
//             TraverseXCIndexedExpr(indexed);
//         }
//     };
    
//     ArrayAccessChecker checker(loopVar);
//     body->Accept(checker);
//     // 返回检查结果
//     return checker.isValid_;
// }

// // ==================== ① 循环约去功能 ====================

// // 分析 for 循环：for(i=const; i<n; i++)
// // 循环变量可以从任何常量开始，不一定是1
// // 所有判断条件都在优化之前检查，如果有一个条件不满足，直接退出
// inline bool analyzeForLoop(XCFor* forStmt, LoopInfo& info) {
//     if (!forStmt) return false;
    
//     // ========== 第一步：检查基本结构 ==========
//     info.loopStmt = forStmt;
//     info.body = forStmt->GetBody();
//     if (!info.body) return false;
    
//     // ========== 第二步：检查 init ==========
//     const auto& inits = forStmt->GetInits();
//     if (inits.size() != 1) return false;
    
//     XCStmt* init = *inits.begin();
//     XCExpr* initLeft = df::getLeftExpr(init);
//     if (!initLeft) return false;
    
//     const void* loopVar = df::pickDefinedVar(initLeft);
//     if (!loopVar) return false;
//     info.loopVar = loopVar;
    
//     // 提取初始值（可以是任何常量，不一定是1）
//     XCExpr* initRight = df::getRightExpr(init);
//     if (!initRight || !extractConstIntValue(initRight, info.initValue)) {
//         return false;
//     }
    
//     // ========== 第三步：检查 condition ==========
//     XCExpr* cond = forStmt->GetCondition();
//     if (!cond) return false;
    
//     if (auto* bin = dynamic_cast<XCBinary*>(cond)) {
//         token_type op = bin->GetOperator();
//         if (op != kTK_LT && op != kTK_LEQ) return false;
        
//         XCExpr* leftOp = bin->GetLeft();
//         XCExpr* rightOp = bin->GetRight();
        
//         // 检查左操作数是否是循环变量
//         if (df::pickDefinedVar(leftOp) != loopVar) return false;
        
//         // 提取退出值
//         if (!extractConstIntValue(rightOp, info.exitValue)) {
//             return false;
//         }
        
//         if (op == kTK_LEQ) {
//             info.exitValue++;  // <= 的情况，退出值是 n+1
//         }
//     } else {
//         return false;
//     }
    
//     // ========== 第四步：检查 step ==========
//     const auto& steps = forStmt->GetSteps();
//     if (steps.size() != 1) return false;
    
//     if (!isIncrementByOne(*steps.begin(), loopVar)) {
//         return false;
//     }
    
//     // ========== 第五步：检查循环体内数组访问模式（最后检查，因为最耗时）==========
//     if (!checkArrayAccessPattern(info.body, loopVar)) {
//         return false;
//     }
    
//     // 所有条件都满足
//     info.isValid = true;
//     return true;
// }

// // 分析 while 循环：i=const; while(i<n) { ... i++; }
// // 循环变量可以从任何常量开始，不一定是1
// // 所有判断条件都在优化之前检查，如果有一个条件不满足，直接退出
// inline bool analyzeWhileLoop(XCWhile* whileStmt, XCStmt* initStmt, LoopInfo& info) {
//     if (!whileStmt || !initStmt) return false;
    
//     // ========== 第一步：检查基本结构 ==========
//     info.loopStmt = whileStmt;
//     info.body = whileStmt->GetBody();
//     if (!info.body) return false;
    
//     // ========== 第二步：检查 init ==========
//     XCExpr* initLeft = df::getLeftExpr(initStmt);
//     if (!initLeft) return false;
    
//     const void* loopVar = df::pickDefinedVar(initLeft);
//     if (!loopVar) return false;
//     info.loopVar = loopVar;
    
//     // 提取初始值（可以是任何常量，不一定是1）
//     XCExpr* initRight = df::getRightExpr(initStmt);
//     if (!initRight || !extractConstIntValue(initRight, info.initValue)) {
//         return false;
//     }
    
//     // ========== 第三步：检查 condition ==========
//     XCExpr* cond = whileStmt->GetCondition();
//     if (!cond) return false;
    
//     if (auto* bin = dynamic_cast<XCBinary*>(cond)) {
//         token_type op = bin->GetOperator();
//         if (op != kTK_LT && op != kTK_LEQ) return false;
        
//         XCExpr* leftOp = bin->GetLeft();
//         XCExpr* rightOp = bin->GetRight();
        
//         if (df::pickDefinedVar(leftOp) != loopVar) return false;
        
//         if (!extractConstIntValue(rightOp, info.exitValue)) {
//             return false;
//         }
        
//         if (op == kTK_LEQ) {
//             info.exitValue++;
//         }
//     } else {
//         return false;
//     }
    
//     // ========== 第四步：检查循环体末尾是否有 i++ 或 i=i+1 ==========
//     bool foundIncrement = false;
//     if (auto* bodyBe = dynamic_cast<XCBeginEnd*>(info.body)) {
//         const auto& bodyStmts = bodyBe->GetStmts();
//         if (!bodyStmts.empty()) {
//             // 检查最后一个语句是否是增量语句
//             XCStmt* lastStmt = *bodyStmts.rbegin();
//             if (isIncrementByOne(lastStmt, loopVar)) {
//                 foundIncrement = true;
//             }
//         }
//     } else {
//         // 如果循环体不是 begin-end，直接检查是否是增量语句
//         if (isIncrementByOne(info.body, loopVar)) {
//             foundIncrement = true;
//         }
//     }
    
//     if (!foundIncrement) {
//         return false;  // 循环体末尾没有增量语句
//     }
    
//     // ========== 第五步：检查循环体内数组访问模式（最后检查，因为最耗时）==========
//     if (!checkArrayAccessPattern(info.body, loopVar)) {
//         return false;
//     }
    
//     // 所有条件都满足
//     info.isValid = true;
//     return true;
// }

// // 分析 foreach 循环
// inline bool analyzeForeachLoop(XCForeach* foreachStmt, LoopInfo& info) {
//     if (!foreachStmt) return false;
    
//     info.loopStmt = foreachStmt;
//     info.body = foreachStmt->GetBody();
    
//     // foreach 的循环变量从 GetIndexes() 获取
//     const auto& indexes = foreachStmt->GetIndexes();
//     if (indexes.size() != 1) return false;
    
//     const void* loopVar = *indexes.begin();
//     if (!loopVar) return false;
//     info.loopVar = loopVar;
    
//     // foreach 的初始值和退出值需要从数组范围确定
//     XCExpr* arrayExpr = foreachStmt->GetArray();
//     if (!arrayExpr) return false;
    
//     // 检查数组表达式是否是数组变量引用
//     const void* arrayVar = df::pickDefinedVar(arrayExpr);
//     if (!arrayVar) return false;
    
//     // 获取数组类型以确定范围
//     XCBaseSig* baseSig = nullptr;
//     if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(arrayVar))) {
//         baseSig = dynamic_cast<XCBaseSig*>(node);
//     }
    
//     if (!baseSig) return false;
    
//     XCType* varType = baseSig->GetSigXCType();
//     if (!varType) return false;
    
//     // 检查是否是数组类型
//     XCUnpackedArrayType* unpackedArray = dynamic_cast<XCUnpackedArrayType*>(varType);
//     XCPackedArrayType* packedArray = dynamic_cast<XCPackedArrayType*>(varType);
    
//     if (!unpackedArray && !packedArray) return false;
    
//     // 从数组类型提取范围（简化处理，假设是一维数组）
//     // TODO: 更精确地提取数组范围
//     // 暂时设置初始值为0，退出值需要从数组声明中提取
//     info.initValue = 0;
//     // 退出值需要从数组类型中提取，这里简化处理
//     info.exitValue = 1000;  // 占位值，实际应该从数组声明中提取
    
//     // 检查循环体内数组访问模式
//     if (!checkArrayAccessPattern(info.body, loopVar)) {
//         return false;
//     }
    
//     // foreach 循环暂时不优化（需要更完整的实现）
//     return false;
// }

// // 收集所有可优化的循环
// class LoopCollector : public XCVisitor {
// private:
//     std::vector<LoopInfo> loops_;
    
// public:
//     void VisitXCFor(XCFor* forStmt) override {
//         if (!forStmt) {
//             TraverseXCFor(forStmt);
//             return;
//         }
        
//         LoopInfo info;
//         if (analyzeForLoop(forStmt, info)) {
//             loops_.push_back(info);
//         }
        
//         TraverseXCFor(forStmt);
//     }
    
//     void VisitXCWhile(XCWhile* whileStmt) override {
//         if (!whileStmt) {
//             TraverseXCWhile(whileStmt);
//             return;
//         }
        
//         // while 循环需要检查前面的初始化语句
//         // 查找 while 循环前面的初始化语句
//         XCScope* scope = whileStmt->GetUpperScope();
//         if (!scope) {
//             TraverseXCWhile(whileStmt);
//             return;
//         }
        
//         // 在父节点中查找初始化语句
//         // 如果父节点是 XCBeginEnd，查找 while 之前的语句
//         XCStmt* initStmt = nullptr;
//         if (auto* be = dynamic_cast<XCBeginEnd*>(scope)) {
//             const auto& stmts = be->GetStmts();
//             for (auto it = stmts.begin(); it != stmts.end(); ++it) {
//                 if (*it == whileStmt && it != stmts.begin()) {
//                     // 找到 while 循环，检查前一个语句
//                     auto prevIt = it;
//                     --prevIt;
//                     initStmt = *prevIt;
//                     break;
//                 }
//             }
//         }
        
//         if (initStmt) {
//             LoopInfo info;
//             if (analyzeWhileLoop(whileStmt, initStmt, info)) {
//                 loops_.push_back(info);
//             }
//         }
        
//         TraverseXCWhile(whileStmt);
//     }
    
//     void VisitXCForeach(XCForeach* foreachStmt) override {
//         if (!foreachStmt) {
//             TraverseXCForeach(foreachStmt);
//             return;
//         }
        
//         LoopInfo info;
//         if (analyzeForeachLoop(foreachStmt, info)) {
//             loops_.push_back(info);
//         }
        
//         TraverseXCForeach(foreachStmt);
//     }
    
//     const std::vector<LoopInfo>& getLoops() const {
//         return loops_;
//     }
// };

// // 约去循环（删除满足条件的循环）
// inline bool removeLoop(XCModule* mod, const LoopInfo& loop) {
//     if (!mod || !loop.isValid || !loop.loopStmt) return false;
    
//     // 找到循环语句的父节点并删除
//     XCScope* parentScope = loop.loopStmt->GetUpperScope();
//     if (!parentScope) return false;
    
//     // 如果父节点是 XCBeginEnd，从语句列表中删除
//     if (auto* be = dynamic_cast<XCBeginEnd*>(parentScope)) {
//         const auto& stmts = be->GetStmts();
//         for (auto it = stmts.begin(); it != stmts.end(); ++it) {
//             if (*it == loop.loopStmt) {
//                 be->EraseStmt(it, true);
//                 if (df::DF_VERBOSE()) {
//                     std::cout << "[opt_bitwidth] Removed loop with var: " << loop.loopVar << std::endl;
//                 }
//                 return true;
//             }
//         }
//     }
//     // 如果父节点是 XCIfElse 的 then/else 分支
//     else if (auto* ifelse = dynamic_cast<XCIfElse*>(parentScope)) {
//         if (ifelse->GetThenStmt() == loop.loopStmt) {
//             ifelse->SetThenStmt(nullptr);
//             if (df::DF_VERBOSE()) {
//                 std::cout << "[opt_bitwidth] Removed loop from if-then" << std::endl;
//             }
//             return true;
//         }
//         if (ifelse->GetElseStmt() == loop.loopStmt) {
//             ifelse->SetElseStmt(nullptr);
//             if (df::DF_VERBOSE()) {
//                 std::cout << "[opt_bitwidth] Removed loop from if-else" << std::endl;
//             }
//             return true;
//         }
//     }
    
//     return false;
// }

// // ==================== ② 循环展开与化简 ====================

// // 从索引表达式中提取常量索引（辅助函数）
// inline bool extractConstIndices(XCIndexedExpr* indexed, std::vector<int>& indices) {
//     if (!indexed) return false;
    
//     indices.clear();
//     const auto& indexExprs = indexed->GetIndexes();
    
//     for (auto* indexExpr : indexExprs) {
//         if (!indexExpr) return false;
        
//         if (!indexExpr->IsConstExpr(nullptr)) return false;
        
//         int value;
//         if (extractConstIntValue(indexExpr, value)) {
//             indices.push_back(value);
//         } else {
//             return false;
//         }
//     }
    
//     return true;
// }

// // 收集循环体中的左值引用（如果遇到索引表达式，标记为无效）
// class LoopLeftValueCollector : public XCVisitor {
// private:
//     std::vector<ArrayRefInfo> leftValues_;
//     bool hasIndexedExpr_;
    
// public:
//     LoopLeftValueCollector() : hasIndexedExpr_(false) {}
    
//     void VisitXCIndexedExpr(XCIndexedExpr* indexed) override {
//         if (!indexed) return;
        
//         // 检查索引维度：只处理一维数组，遇到多维数组也退出
//         const auto& indexes = indexed->GetIndexes();
//         if (indexes.size() > 1) {
//             // 多维数组，标记为无效
//             hasIndexedExpr_ = true;
//             return;
//         }
        
//         // 遇到任何索引表达式（包括一维），直接标记为无效，退出优化
//         hasIndexedExpr_ = true;
//         // 不需要继续遍历
//     }
    
//     void VisitXCBlockingAssign(XCBlockingAssign* assign) override {
//         if (!assign || hasIndexedExpr_) {
//             TraverseXCBlockingAssign(assign);
//             return;
//         }
        
//         XCExpr* left = assign->GetLeft();
//         if (!left) {
//             TraverseXCBlockingAssign(assign);
//             return;
//         }
        
//         // 如果左值是索引表达式，已经在 VisitXCIndexedExpr 中处理了
//         TraverseXCBlockingAssign(assign);
//     }
    
//     void VisitXCNonBlockingAssign(XCNonBlockingAssign* assign) override {
//         if (!assign || hasIndexedExpr_) {
//             TraverseXCNonBlockingAssign(assign);
//             return;
//         }
        
//         TraverseXCNonBlockingAssign(assign);
//     }
    
//     bool hasIndexedExpr() const {
//         return hasIndexedExpr_;
//     }
    
//     const std::vector<ArrayRefInfo>& getLeftValues() const {
//         return leftValues_;
//     }
// };

// // 收集数组引用的使用情况（用于循环展开）
// struct ArrayUsageCollector : public XCVisitor {
//         const void* targetArray_;
//         std::vector<int> constIndices_;
//         bool hasNonConstIndex_;
        
//         ArrayUsageCollector(const void* arr) 
//             : targetArray_(arr), hasNonConstIndex_(false) {}
        
//         void VisitXCIndexedExpr(XCIndexedExpr* indexed) override {
//             if (!indexed) {
//                 TraverseXCIndexedExpr(indexed);
//                 return;
//             }
            
//             const void* baseVar = df::pickDefinedVar(indexed);
//             if (baseVar == targetArray_) {
//                 std::vector<int> indices;
//                 if (extractConstIndices(indexed, indices)) {
//                     // 常量索引，记录
//                     for (int idx : indices) {
//                         constIndices_.push_back(idx);
//                     }
//                 } else {
//                     // 非常量索引
//                     hasNonConstIndex_ = true;
//                 }
//             }
            
//             TraverseXCIndexedExpr(indexed);
//         }
        
//         void VisitXCSysFunctionCall(XCSysFunctionCall* sysCall) override {
//             if (!sysCall) {
//                 TraverseXCSysFunctionCall(sysCall);
//                 return;
//             }
            
//             // 检查系统调用的参数
//             const auto& args = sysCall->GetArgs();
//             for (XCExpr* arg : args) {
//                 if (arg) arg->Accept(*this);
//             }
            
//             TraverseXCSysFunctionCall(sysCall);
//         }
//     };

// // 检查数组引用在系统调用和其他 process 中的使用情况
// inline bool checkArrayRefUsage(const ArrayRefInfo& ref, XCModule* mod, const LoopInfo& loop) {
//     if (!mod || !ref.arrayVar) return false;
    
//     ArrayUsageCollector collector(ref.arrayVar);
    
//     // 遍历所有 process（包括包含当前循环的 process，因为需要检查循环体外的引用）
//     const auto& processes = mod->GetProcesses();
//     for (auto* proc : processes) {
//         if (!proc) continue;
//         proc->Accept(collector);
//     }
    
//     // 检查连续赋值
//     const auto& contAssigns = mod->GetContAssigns();
//     for (auto* contAssign : contAssigns) {
//         if (contAssign) {
//             if (contAssign->GetLeft()) contAssign->GetLeft()->Accept(collector);
//             if (contAssign->GetRight()) contAssign->GetRight()->Accept(collector);
//         }
//     }
    
//     // 如果只有常量索引引用，且这些常量在循环变量范围内，返回 true
//     if (collector.hasNonConstIndex_) return false;
    
//     // 检查所有常量索引是否在循环范围内
//     for (int idx : collector.constIndices_) {
//         if (idx < loop.initValue || idx >= loop.exitValue) {
//             // 索引在循环范围外，不能优化
//             return false;
//         }
//     }
    
//     return true;
// }

// // 替换表达式中的循环变量为常量值
// inline XCExpr* replaceLoopVarWithConst(XCExpr* expr, const void* loopVar, int constValue, const xcu::sourcel::SourceL& loc) {
//     if (!expr || !loopVar) return nullptr;
    
//     // 如果是变量引用，检查是否是循环变量
//     if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
//         if (ref->GetTarget() == loopVar) {
//             // 替换为常量
//             XCIntVal* constVal = MakeIntVal(constValue, loc);
//             return constVal;
//         }
//     }
    
//     // 如果是二元表达式，递归处理左右操作数
//     if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
//         XCExpr* left = bin->GetLeft();
//         XCExpr* right = bin->GetRight();
        
//         XCExpr* newLeft = replaceLoopVarWithConst(left, loopVar, constValue, loc);
//         XCExpr* newRight = replaceLoopVarWithConst(right, loopVar, constValue, loc);
        
//         if (newLeft || newRight) {
//             // 复制原表达式
//             XCBinary* newBin = static_cast<XCBinary*>(bin->Copy());
//             if (newBin) {
//                 if (newLeft) newBin->SetLeft(newLeft, true);
//                 if (newRight) newBin->SetRight(newRight, true);
//                 return newBin;
//             }
//         }
//     }
    
//     // 如果是索引表达式，递归处理索引部分
//     if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
//         XCIndexedExpr* newIndexed = static_cast<XCIndexedExpr*>(indexed->Copy());
//         if (newIndexed) {
//             const auto& indexes = indexed->GetIndexes();
//             for (XCExpr* indexExpr : indexes) {
//                 if (indexExpr) {
//                     XCExpr* newIndex = replaceLoopVarWithConst(indexExpr, loopVar, constValue, loc);
//                     if (newIndex) {
//                         // 替换索引
//                         // TODO: 需要找到原索引在列表中的位置并替换
//                         // 简化：先删除所有索引，再添加新的
//                     }
//                 }
//             }
//             return newIndexed;
//         }
//     }
    
//     return nullptr;
// }

// // 展开循环
// // 所有判断条件都在优化之前检查，如果有一个条件不满足，直接退出
// inline bool unrollLoop(XCModule* mod, const LoopInfo& loop) {
//     if (!mod || !loop.isValid || !loop.body) return false;
    
//     // ========== 第一步：检查循环体是否有索引表达式 ==========
//     LoopLeftValueCollector collector;
//     loop.body->Accept(collector);
    
//     // 如果遇到索引表达式，直接退出优化
//     if (collector.hasIndexedExpr()) {
//         return false;
//     }
    
//     // ========== 第二步：检查是否有左值引用 ==========
//     const auto& leftValues = collector.getLeftValues();
//     if (leftValues.empty()) return false;
    
//     // ========== 第三步：检查每个左值引用的使用情况 ==========
//     std::vector<ArrayRefInfo> validRefs;
//     for (const auto& ref : leftValues) {
//         if (checkArrayRefUsage(ref, mod, loop)) {
//             validRefs.push_back(ref);
//         }
//     }
    
//     if (validRefs.empty()) return false;
    
//     // 3. 如果满足条件，展开循环并替换 i 为常量
//     // 找到循环语句的父节点
//     XCScope* parentScope = loop.loopStmt->GetUpperScope();
//     if (!parentScope) return false;
    
//     XCBeginEnd* parentBe = nullptr;
//     if (auto* be = dynamic_cast<XCBeginEnd*>(parentScope)) {
//         parentBe = be;
//     } else {
//         return false;  // 父节点不是 begin-end，无法插入
//     }
    
//     // 找到循环语句在父节点中的位置
//     const auto& parentStmts = parentBe->GetStmts();
//     auto loopIt = parentStmts.end();
//     for (auto it = parentStmts.begin(); it != parentStmts.end(); ++it) {
//         if (*it == loop.loopStmt) {
//             loopIt = it;
//             break;
//         }
//     }
    
//     if (loopIt == parentStmts.end()) return false;
    
//     // 收集需要展开的常量索引值（从所有引用中收集）
//     std::unordered_set<int> indicesToUnroll;
//     for (const auto& ref : validRefs) {
//         // 从循环体左值引用中收集索引
//         if (ref.isConstIndex) {
//             for (int idx : ref.indices) {
//                 if (idx >= loop.initValue && idx < loop.exitValue) {
//                     indicesToUnroll.insert(idx);
//                 }
//             }
//         }
//     }
    
//     // 还需要从系统调用和其他process的引用中收集索引
//     // 使用第一个有效引用的数组变量
//     if (!validRefs.empty()) {
//         const void* targetArray = validRefs[0].arrayVar;
//         ArrayUsageCollector usageCollector(targetArray);
//         for (auto* proc : mod->GetProcesses()) {
//             if (proc) proc->Accept(usageCollector);
//         }
//         for (auto* contAssign : mod->GetContAssigns()) {
//             if (contAssign) {
//                 if (contAssign->GetLeft()) contAssign->GetLeft()->Accept(usageCollector);
//                 if (contAssign->GetRight()) contAssign->GetRight()->Accept(usageCollector);
//             }
//         }
        
//         // 添加从其他引用中收集到的常量索引
//         for (int idx : usageCollector.constIndices_) {
//             if (idx >= loop.initValue && idx < loop.exitValue) {
//                 indicesToUnroll.insert(idx);
//             }
//         }
//     }
    
//     if (indicesToUnroll.empty()) return false;
    
//     // 为每个索引值创建展开的语句
//     std::vector<XCStmt*> unrolledStmts;
//     for (int i : indicesToUnroll) {
//         // 复制循环体
//         XCStmt* bodyCopy = static_cast<XCStmt*>(loop.body->Copy());
//         if (!bodyCopy) continue;
        
//         // 替换循环体中的循环变量为常量值
//         struct VarReplacer : public XCVisitor {
//             const void* loopVar_;
//             int constValue_;
//             xcu::sourcel::SourceL loc_;
//             bool changed_;
//             XCNode* parent_node;
            
//             VarReplacer(const void* lv, int cv, const xcu::sourcel::SourceL& l) 
//                 : loopVar_(lv), constValue_(cv), loc_(l), changed_(false), parent_node(nullptr) {}
            
//             void VisitXCExpr(XCExpr* expr) override {
//                 XCNode* saved_parent = parent_node;
//                 parent_node = expr;
//                 TraverseXCExpr(expr);
//                 parent_node = saved_parent;
//             }
            
//             void VisitXCStmt(XCStmt* stmt) override {
//                 XCNode* saved_parent = parent_node;
//                 parent_node = stmt;
//                 TraverseXCStmt(stmt);
//                 parent_node = saved_parent;
//             }
            
//             void VisitXCRefExpr(XCRefExpr* ref) override {
//                 if (!ref) {
//                     TraverseXCRefExpr(ref);
//                     return;
//                 }
                
//                 if (ref->GetTarget() == loopVar_) {
//                     // 替换为常量
//                     XCIntVal* constVal = MakeIntVal(constValue_, loc_);
//                     if (constVal && parent_node) {
//                         if (parent_node->ReplaceExpr(ref, constVal, true)) {
//                             changed_ = true;
//                             return;  // 已替换，不需要继续遍历
//                         }
//                     }
//                 }
                
//                 TraverseXCRefExpr(ref);
//             }
//         };
        
//         VarReplacer replacer(loop.loopVar, i, loop.loopStmt->GetLoc());
//         bodyCopy->Accept(replacer);
        
//         // 无论是否替换成功，都添加展开的语句（因为循环体可能包含其他逻辑）
//         unrolledStmts.push_back(bodyCopy);
//     }
    
//     if (unrolledStmts.empty()) return false;
    
//     // 在循环语句前插入展开的语句
//     for (XCStmt* stmt : unrolledStmts) {
//         parentBe->InsertStmt(loopIt, stmt);
//     }
    
//     // 删除原循环语句
//     parentBe->EraseStmt(loopIt, true);
    
//     if (df::DF_VERBOSE()) {
//         std::cout << "[opt_bitwidth] Unrolled loop, created " << unrolledStmts.size() << " statements" << std::endl;
//     }
    
//     return true;
// }

// // ==================== 主优化函数 ====================

// inline void opt_bitwidth(XCModule* mod) {
//     if (!mod) return;
    
//     // 检查是否有输入输出端口
//     const auto& sigs = mod->GetSigs();
//     bool hasInputOutput = false;
//     for (auto* sig : sigs) {
//         if (sig && isInputOrOutput(sig)) {
//             hasInputOutput = true;
//             break;
//         }
//     }
    
//     if (hasInputOutput) {
//         if (df::DF_VERBOSE()) {
//             std::cout << "[opt_bitwidth] Module has input/output ports, skipping optimization" << std::endl;
//         }
//         return;
//     }
    
//     // 迭代优化：重复执行①②直到没有更多优化
//     const int MAX_ITERATIONS = 10;
//     bool changed = true;
//     int iteration = 0;
    
//     while (changed && iteration < MAX_ITERATIONS) {
//         changed = false;
//         iteration++;
        
//         if (df::DF_VERBOSE()) {
//             std::cout << "[opt_bitwidth] Iteration " << iteration << std::endl;
//         }
        
//         // ① 约去循环
//         LoopCollector loopCollector;
//         const auto& processes = mod->GetProcesses();
//         for (auto* proc : processes) {
//             if (proc) proc->Accept(loopCollector);
//         }
        
//         const auto& loops = loopCollector.getLoops();
//         for (const auto& loop : loops) {
//             if (removeLoop(mod, loop)) {
//                 changed = true;
//             }
//         }
        
//         // ② 循环展开与化简
//         for (const auto& loop : loops) {
//             if (unrollLoop(mod, loop)) {
//                 changed = true;
//             }
//         }
        
//         // ③ 位宽优化
//         // if (optimizeArrayBitWidth(mod)) {
//         //     changed = true;
//         // }
//     }
    
//     if (df::DF_VERBOSE()) {
//         std::cout << "[opt_bitwidth] Optimization completed after " << iteration << " iterations" << std::endl;
//     }
// }
