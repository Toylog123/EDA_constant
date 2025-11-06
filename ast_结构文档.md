# 文件夹结构文档: ast

**路径**: `E:\BaiduSyncdisk\EDA精英挑战赛\赛题五公开数据集\galaxsim_base_0930\include\frontend\ast`

---

# 📁 ast

## 📋 目录结构

📁 api/
    📄 xc_listener.h (25.1 KB)
    📄 xc_visitor.h (19.5 KB)
📁 node/
    📄 xc_adapt.h (5.1 KB)
    📄 xc_builder.h (14.4 KB)
    📄 xc_class_id.h (4.6 KB)
    📄 xc_config.h (2.9 KB)
    📄 xc_design.h (8.3 KB)
    📄 xc_expr.h (121.9 KB)
    📄 xc_fwd.h (342 字节)
    📄 xc_fwd.inc (4.1 KB)
    📄 xc_misc.h (53.1 KB)
    📄 xc_node.h (34.1 KB)
    📄 xc_number.h (2.4 KB)
    📄 xc_scope.h (90.7 KB)
    📄 xc_stmt.h (48.1 KB)
    📄 xc_type.h (27.1 KB)
📁 token/
    📄 xc_token.h (22.2 KB)

## 📁 ast/api

### 📋 目录结构

📄 xc_listener.h (25.1 KB)
📄 xc_visitor.h (19.5 KB)

### 📄 文件内容

### 📄 xc_listener.h (25.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once
#include "xc_visitor.h"

namespace frontend::xcdb {
class XCListener : public XCVisitor {
 protected:
    XCListener() = default;

 public:
    virtual ~XCListener() = default;

 private:
    /// prevent defining the following default copy constructors
    explicit XCListener(const XCVisitor &);
    XCListener &operator=(const XCVisitor &) = delete;

 protected:
    void SetBeSkip(bool skip) {
        be_skip_ = skip;
    }

 private:
    /// the following methods define visit apis for XCScope
    void VisitXCScope(XCScope *node) final;
    void VisitXCModule(XCModule *node) final;
    void VisitXCPackage(XCPackage *node) final;
    void VisitXCCompilationUnit(XCCompilationUnit *node) final;
    void VisitXCProgram(XCProgram *node) final;
    void VisitXCUdp(XCUdp *node) final;
    void VisitXCConfiguration(XCConfiguration *node) final;
    void VisitXCModport(XCModport *node) final;
    void VisitXCInterface(XCInterface *node) final;
    void VisitXCClass(XCClass *node) final;
    void VisitXCCoverGroup(XCCoverGroup *node) final;
    void VisitXCCoverSpec(XCCoverSpec *node) final;
    void VisitXCClockingBlock(XCClockingBlock *node) final;
    void VisitXCSeqProp(XCSeqProp *node) final;
    void VisitXCFunc(XCFunc *node) final;
    void VisitXCDPIFunc(XCDPIFunc *node) final;
    void VisitXCTask(XCTask *node) final;
    void VisitXCDPITask(XCDPITask *node) final;
    void VisitXCBlock(XCBlock *node) final;
    void VisitXCLabelScope(XCLabelScope *node) final;
    void VisitXCAnonymousScope(XCAnonymousScope *node) final;
    void VisitXCSpecify(XCSpecify *node) final;

    /// the following methods define visit apis for XCExpr
    void VisitXCExpr(XCExpr *node) final;
    void VisitXCAsterisk(XCAsterisk *node) final;
    void VisitXCDollar(XCDollar *node) final;
    void VisitXCNullLiteral(XCNull *node) final;
    void VisitXCCast(XCCast *node) final;
    void VisitXCCaseOperator(XCCaseOperator *node) final;
    void VisitXCCstExprSet(XCCstExprSet *node) final;
    void VisitXCCstForeachExpr(XCCstForeachExpr *node) final;
    void VisitXCControlExpr(XCControlExpr *node) final;
    void VisitXCEventExpr(XCEventExpr *node) final;
    void VisitXCBuiltInMethodName(XCBuiltInMethodName *node) final;
    void VisitXCFunctionCall(XCFunctionCall *node) final;
    void VisitXCFunctionCallV2(experimental::XCFunctionCallV2 *node) final;
    void VisitXCSysFunctionCall(XCSysFunctionCall *node) final;
    void VisitXCSeqPropCall(XCSeqPropCall *node) final;
    void VisitXCIndexedExpr(XCIndexedExpr *node) final;
    void VisitXCKeywordExpr(XCKeywordExpr *node) final;
    void VisitXCMinTypMaxExpr(XCMinTypMaxExpr *node) final;
    void VisitXCPort(XCPort *node) final;
    void VisitXCPortConnect(XCPortConnect *node) final;
    void VisitXCRange(XCRange *node) final;
    void VisitXCRefExpr(XCRefExpr *node) final;
    void VisitXCSolveBefore(XCSolveBefore *node) final;
    void VisitXCTypeOperator(XCTypeOperator *node) final;
    void VisitXCConcat(XCConcat *node) final;
    void VisitXCAssignmentPattern(XCAssignmentPattern *node) final;
    void VisitXCMultiConcat(XCMultiConcat *node) final;
    void VisitXCMultiAssignmentPattern(XCMultiAssignmentPattern *node) final;
    void VisitXCPatternKeyVal(XCPatternKeyVal *node) final;
    void VisitXCStreamingConcat(XCStreamingConcat *node) final;
    void VisitXCConstruct(XCConstruct *node) final;
    void VisitXCClassObjectNew(XCClassObjectNew *node) final;
    void VisitXCDynamicArrayNew(XCDynamicArrayNew *node) final;
    void VisitXCCoverGroupNew(XCCoverGroupNew *node) final;
    void VisitXCLiteral(XCLiteral *node) final;
    void VisitXCSimpleNumber(XCIntVal *node) final;
    void VisitXCRealLiteral(XCRealVal *node) final;
    void VisitXCTimeLiteral(XCTimeLiteral *node) final;
    void VisitXCBasedNumber(XCRadixVal *node) final;
    void VisitXCStringLiteral(XCStringVal *node) final;
    void VisitXCBinary(XCBinary *node) final;
    void VisitXCUnary(XCUnary *node) final;
    void VisitXCClockedSequence(XCClockedSequence *node) final;
    void VisitXCSequenceConcat(XCSequenceConcat *node) final;
    void VisitXCSequenceExpr(XCSequenceExpr *node) final;
    void VisitXCTernary(XCTernary *node) final;
    void VisitXCDistExpr(XCDistExpr *node) final;
    void VisitXCWith(XCWith *node) final;
    void VisitXCInlineCstExpr(XCInlineCstExpr *node) final;
    void VisitXCWithExpr(XCWithExpr *node) final;
    void VisitXCCoverBinValue(XCCoverBinValue *node) final;
    // void VisitXCCoverPointBin(XCCoverPointBin *node);
    void VisitXCOpenRangeBinValue(XCOpenRangeBinValue *node) final;
    void VisitXCSelectBinValue(XCSelectBinValue *node) final;
    void VisitXCTransBinValue(XCTransBinValue *node) final;
    void VisitXCSelectCondition(XCSelectCondition *node) final;
    void VisitXCDefaultBinValue(XCDefaultBinValue *node) final;
    void VisitXCTransRangeList(XCTransRangeList *node) final;
    void VisitXCTransSet(XCTransSet *node) final;
    void VisitXCSelectedName(XCSelectedName *node) final;
    void VisitXCXmr(XCXmr *node) final;
    void VisitXCAggrSel(XCAggrSel *node) final;
    void VisitXCScopeName(XCScopeName *node) final;
    void VisitXCSelectedNameV2(experimental::XCSelectedNameV2 *node) final;
    void VisitXCScopeNameV2(experimental::XCScopeNameV2 *node) final;
    void VisitXCCoverBin(XCCoverBin *node) final;
    void VisitXCTimingCheckEvent(XCTimingCheckEvent *node) final;
    void VisitXCPathPulse(XCPathPulse *node) final;

    /// the following methods define visit apis for XCType
    void VisitXCType(XCType *node) final;
    void VisitXCBuiltInType(XCBuiltInType *node) final;
    void VisitXCNetType(XCNetType *node) final;
    void VisitXCPackedArrayType(XCPackedArrayType *node) final;
    void VisitXCUnpackedArrayType(XCUnpackedArrayType *node) final;
    void VisitXCStructUnionType(XCStructUnionType *node) final;
    void VisitXCEnumType(XCEnumType *node) final;
    void VisitXCTypeAliasType(XCTypeAlias *node) final;
    //    void VisitXCNetTypeAlias(XCNetTypeAlias *node) final;
    void VisitXCRefType(XCRefType *node) final;

    /// the following methods define visit apis for XCStmt
    void VisitXCStmt(XCStmt *node) final;
    void VisitXCAssign(XCAssign *node) final;
    void VisitXCBlockingAssign(XCBlockingAssign *node) final;
    void VisitXCDeAssign(XCDeAssign *node) final;
    void VisitXCNonBlockingAssign(XCNonBlockingAssign *node) final;
    void VisitXCDisable(XCDisable *node) final;
    void VisitXCForce(XCForce *node) final;
    void VisitXCRelease(XCRelease *node) final;
    void VisitXCCase(XCCase *node) final;
    void VisitXCEmpty(XCEmpty *node) final;
    void VisitXCIfElse(XCIfElse *node) final;
    void VisitXCDelayControl(XCDelayControl *node) final;
    void VisitXCEventControl(XCEventControl *node) final;
    void VisitXCEventTrigger(XCEventTrigger *node) final;
    void VisitXCBeginEnd(XCBeginEnd *node) final;
    void VisitXCForkJoin(XCForkJoin *node) final;
    void VisitXCReturn(XCReturn *node) final;
    void VisitXCSysTaskCall(XCSysTaskCall *node) final;
    void VisitXCTaskCall(XCTaskCall *node) final;
    void VisitXCTaskCallV2(experimental::XCTaskCallV2 *node) final;
    void VisitXCWait(XCWait *node) final;
    void VisitXCWaitOrder(XCWaitOrder *node) final;
    void VisitXCSelectedTaskCall(XCSelectedTaskCall *node) final;
    void VisitXCLoop(XCLoop *node) final;
    void VisitXCBreak(XCBreak *node) final;
    void VisitXCContinue(XCContinue *node) final;
    void VisitXCDoWhile(XCDoWhile *node) final;
    void VisitXCFor(XCFor *node) final;
    void VisitXCForeach(XCForeach *node) final;
    void VisitXCForever(XCForever *node) final;
    void VisitXCRepeat(XCRepeat *node) final;
    void VisitXCWhile(XCWhile *node) final;
    void VisitXCWithStmt(XCWithStmt *node) final;
    void VisitXCArrayMethodCall(XCArrayMethodCall *node) final;
    void VisitXCAssertion(XCAssertion *node) final;
    void VisitXCInlineCstStmt(XCInlineCstStmt *node) final;

    /// the following methods define visit apis for xc misc
    void VisitXCStrength(XCStrength *node) final;
    void VisitXCProcess(XCProcess *node) final;
    void VisitXCContAssign(XCContAssign *node) final;
    void VisitXCInst(XCInst *node) final;
    void VisitXCGateInst(XCGateInst *node) final;
    void VisitXCTable(XCTable *node) final;
    void VisitXCImport(XCImport *node) final;
    void VisitXCCaseItem(XCCaseItem *node) final;
    void VisitXCCaseOperatorItem(XCCaseOperatorItem *node) final;
    void VisitXCClockingSigDecl(XCClockingSigDecl *node) final;
    void VisitXCClockingSigDir(XCClockingSigDir *node) final;
    void VisitXCDefaultDisableIff(XCDefaultDisableIff *node) final;
    void VisitXCAttrSpec(XCAttrSpec *node) final;
    void VisitXCAttrInstance(XCAttrInstance *node) final;
    void VisitXCComment(XCComment *node) final;
    void VisitXCConstraint(XCConstraint *node) final;
    void VisitXCCoverOption(XCCoverOption *node) final;
    void VisitXCPathDecl(XCPathDecl *node) final;
    void VisitXCPath(XCPath *node) final;
    void VisitXCSystemTimingCheck(XCSystemTimingCheck *node) final;
    void VisitXCPulseControl(XCPulseControl *node) final;
    void VisitXCPathPulsePorts(XCPathPulsePorts *node) final;
    void VisitXCBaseSig(XCBaseSig *node) final;
    void VisitXCNet(XCNet *node) final;
    void VisitXCVariable(XCVar *node) final;
    void VisitXCParam(XCParam *node) final;
    void VisitXCInstanceConfig(XCInstanceConfig *node) final;
    void VisitXCCellConfig(XCCellConfig *node) final;
    void VisitXCDefaultConfig(XCDefaultConfig *node) final;
    void VisitXCUseClause(XCUseClause *node) final;

 public:
    /// the following methods define PreAction apis for XCScope
    virtual void PreAction(XCScope *) {}
    virtual void PreAction(XCModule *) {}
    virtual void PreAction(XCPackage *) {}
    virtual void PreAction(XCProgram *) {}
    virtual void PreAction(XCUdp *) {}
    virtual void PreAction(XCConfiguration *) {}
    virtual void PreAction(XCModport *) {}
    virtual void PreAction(XCInterface *) {}
    virtual void PreAction(XCClass *) {}
    virtual void PreAction(XCCoverGroup *) {}
    virtual void PreAction(XCCoverSpec *) {}
    virtual void PreAction(XCClockingBlock *) {}
    virtual void PreAction(XCSeqProp *) {}
    virtual void PreAction(XCFunc *) {}
    virtual void PreAction(XCDPIFunc *) {}
    virtual void PreAction(XCTask *) {}
    virtual void PreAction(XCDPITask *) {}
    virtual void PreAction(XCBlock *) {}
    virtual void PreAction(XCLabelScope *) {}
    virtual void PreAction(XCAnonymousScope *) {}
    virtual void PreAction(XCSpecify *) {}

    /// the following methods define visit apis for XCExpr
    virtual void PreAction(XCExpr *) {}
    virtual void PreAction(XCAsterisk *) {}
    virtual void PreAction(XCDollar *) {}
    virtual void PreAction(XCNull *) {}
    virtual void PreAction(XCCast *) {}
    virtual void PreAction(XCCaseOperator *) {}
    virtual void PreAction(XCCstExprSet *) {}
    virtual void PreAction(XCCstForeachExpr *) {}
    virtual void PreAction(XCControlExpr *) {}
    virtual void PreAction(XCEventExpr *) {}
    virtual void PreAction(XCBuiltInMethodName *) {}
    virtual void PreAction(XCFunctionCall *) {}
    virtual void PreAction(experimental::XCFunctionCallV2 *) {}
    virtual void PreAction(XCSysFunctionCall *) {}
    virtual void PreAction(XCSeqPropCall *) {}
    virtual void PreAction(XCIndexedExpr *) {}
    virtual void PreAction(XCKeywordExpr *) {}
    virtual void PreAction(XCMinTypMaxExpr *) {}
    virtual void PreAction(XCPort *) {}
    virtual void PreAction(XCPortConnect *) {}
    virtual void PreAction(XCRange *) {}
    virtual void PreAction(XCRefExpr *) {}
    virtual void PreAction(XCSolveBefore *) {}
    virtual void PreAction(XCTypeOperator *) {}
    virtual void PreAction(XCConcat *) {}
    virtual void PreAction(XCAssignmentPattern *) {}
    virtual void PreAction(XCMultiConcat *) {}
    virtual void PreAction(XCMultiAssignmentPattern *) {}
    virtual void PreAction(XCPatternKeyVal *) {}
    virtual void PreAction(XCStreamingConcat *) {}
    virtual void PreAction(XCConstruct *) {}
    virtual void PreAction(XCClassObjectNew *) {}
    virtual void PreAction(XCDynamicArrayNew *) {}
    virtual void PreAction(XCCoverGroupNew *) {}
    virtual void PreAction(XCLiteral *) {}
    virtual void PreAction(XCIntVal *) {}
    virtual void PreAction(XCRealVal *) {}
    virtual void PreAction(XCTimeLiteral *) {}
    virtual void PreAction(XCRadixVal *) {}
    virtual void PreAction(XCStringVal *) {}
    virtual void PreAction(XCBinary *) {}
    virtual void PreAction(XCUnary *) {}
    virtual void PreAction(XCClockedSequence *) {}
    virtual void PreAction(XCSequenceConcat *) {}
    virtual void PreAction(XCSequenceExpr *) {}
    virtual void PreAction(XCTernary *) {}
    virtual void PreAction(XCDistExpr *) {}
    virtual void PreAction(XCWith *) {}
    virtual void PreAction(XCInlineCstExpr *) {}
    virtual void PreAction(XCWithExpr *) {}
    virtual void PreAction(XCCoverBinValue *) {}
    // virtual void PreAction(XCCoverPointBin *) {}
    virtual void PreAction(XCOpenRangeBinValue *) {}
    virtual void PreAction(XCSelectBinValue *) {}
    virtual void PreAction(XCTransBinValue *) {}
    virtual void PreAction(XCSelectCondition *) {}
    virtual void PreAction(XCDefaultBinValue *) {}
    virtual void PreAction(XCTransRangeList *) {}
    virtual void PreAction(XCTransSet *) {}
    virtual void PreAction(XCSelectedName *) {}
    virtual void PreAction(XCXmr *) {}
    virtual void PreAction(XCAggrSel *) {}
    virtual void PreAction(XCScopeName *) {}
    virtual void PreAction(experimental::XCSelectedNameV2 *) {}
    virtual void PreAction(experimental::XCScopeNameV2 *) {}
    virtual void PreAction(XCCoverBin *) {}
    virtual void PreAction(XCTimingCheckEvent *) {}
    virtual void PreAction(XCPathPulse *) {}

    /// the following methods define visit apis for XCType
    virtual void PreAction(XCType *) {}
    virtual void PreAction(XCBuiltInType *) {}
    virtual void PreAction(XCNetType *) {}
    virtual void PreAction(XCPackedArrayType *) {}
    virtual void PreAction(XCUnpackedArrayType *) {}
    virtual void PreAction(XCStructUnionType *) {}
    virtual void PreAction(XCEnumType *) {}
    virtual void PreAction(XCTypeAlias *) {}
    //    virtual void PreAction(XCNetTypeAlias *) {}
    virtual void PreAction(XCRefType *) {}

    /// the following methods define visit apis for XCStmt
    virtual void PreAction(XCStmt *) {}
    virtual void PreAction(XCAssign *) {}
    virtual void PreAction(XCBlockingAssign *) {}
    virtual void PreAction(XCDeAssign *) {}
    virtual void PreAction(XCNonBlockingAssign *) {}
    virtual void PreAction(XCDisable *) {}
    virtual void PreAction(XCForce *) {}
    virtual void PreAction(XCRelease *) {}
    virtual void PreAction(XCCase *) {}
    virtual void PreAction(XCEmpty *) {}
    virtual void PreAction(XCIfElse *) {}
    virtual void PreAction(XCDelayControl *) {}
    virtual void PreAction(XCEventControl *) {}
    virtual void PreAction(XCEventTrigger *) {}
    virtual void PreAction(XCBeginEnd *) {}
    virtual void PreAction(XCForkJoin *) {}
    virtual void PreAction(XCReturn *) {}
    virtual void PreAction(XCSysTaskCall *) {}
    virtual void PreAction(XCTaskCall *) {}
    virtual void PreAction(experimental::XCTaskCallV2 *) {}
    virtual void PreAction(XCWait *) {}
    virtual void PreAction(XCWaitOrder *) {}
    virtual void PreAction(XCSelectedTaskCall *) {}
    virtual void PreAction(XCLoop *) {}
    virtual void PreAction(XCBreak *) {}
    virtual void PreAction(XCContinue *) {}
    virtual void PreAction(XCDoWhile *) {}
    virtual void PreAction(XCFor *) {}
    virtual void PreAction(XCForeach *) {}
    virtual void PreAction(XCForever *) {}
    virtual void PreAction(XCRepeat *) {}
    virtual void PreAction(XCWhile *) {}
    virtual void PreAction(XCWithStmt *) {}
    virtual void PreAction(XCArrayMethodCall *) {}
    virtual void PreAction(XCAssertion *) {}
    virtual void PreAction(XCInlineCstStmt *) {}

    /// the following methods define visit apis for xc misc
    virtual void PreAction(XCStrength *) {}
    virtual void PreAction(XCProcess *) {}
    virtual void PreAction(XCContAssign *) {}
    virtual void PreAction(XCInst *) {}
    virtual void PreAction(XCGateInst *) {}
    virtual void PreAction(XCTable *) {}
    virtual void PreAction(XCImport *) {}
    virtual void PreAction(XCCaseItem *) {}
    virtual void PreAction(XCCaseOperatorItem *) {}
    virtual void PreAction(XCClockingSigDecl *) {}
    virtual void PreAction(XCClockingSigDir *) {}
    virtual void PreAction(XCDefaultDisableIff *) {}
    virtual void PreAction(XCAttrSpec *) {}
    virtual void PreAction(XCAttrInstance *) {}
    virtual void PreAction(XCComment *) {}
    virtual void PreAction(XCConstraint *) {}
    virtual void PreAction(XCCoverOption *) {}
    virtual void PreAction(XCPathDecl *) {}
    virtual void PreAction(XCPath *) {}
    virtual void PreAction(XCSystemTimingCheck *) {}
    virtual void PreAction(XCPulseControl *) {}
    virtual void PreAction(XCPathPulsePorts *) {}
    virtual void PreAction(XCBaseSig *) {}
    virtual void PreAction(XCNet *) {}
    virtual void PreAction(XCVar *) {}
    virtual void PreAction(XCParam *) {}
    virtual void PreAction(XCInstanceConfig *) {}
    virtual void PreAction(XCCellConfig *) {}
    virtual void PreAction(XCDefaultConfig *) {}
    virtual void PreAction(XCUseClause *) {}

    /////////////
    /// the following methods define PreAction apis for XCScope
    virtual void PostAction(XCScope *) {}
    virtual void PostAction(XCModule *) {}
    virtual void PostAction(XCPackage *) {}
    virtual void PostAction(XCProgram *) {}
    virtual void PostAction(XCUdp *) {}
    virtual void PostAction(XCConfiguration *) {}
    virtual void PostAction(XCModport *) {}
    virtual void PostAction(XCInterface *) {}
    virtual void PostAction(XCClass *) {}
    virtual void PostAction(XCCoverGroup *) {}
    virtual void PostAction(XCCoverSpec *) {}
    virtual void PostAction(XCClockingBlock *) {}
    virtual void PostAction(XCSeqProp *) {}
    virtual void PostAction(XCFunc *) {}
    virtual void PostAction(XCDPIFunc *) {}
    virtual void PostAction(XCTask *) {}
    virtual void PostAction(XCDPITask *) {}
    virtual void PostAction(XCBlock *) {}
    virtual void PostAction(XCLabelScope *) {}
    virtual void PostAction(XCAnonymousScope *) {}
    virtual void PostAction(XCSpecify *) {}

    /// the following methods define visit apis for XCExpr
    virtual void PostAction(XCExpr *) {}
    virtual void PostAction(XCAsterisk *) {}
    virtual void PostAction(XCDollar *) {}
    virtual void PostAction(XCNull *) {}
    virtual void PostAction(XCCast *) {}
    virtual void PostAction(XCCaseOperator *) {}
    virtual void PostAction(XCCstExprSet *) {}
    virtual void PostAction(XCCstForeachExpr *) {}
    virtual void PostAction(XCControlExpr *) {}
    virtual void PostAction(XCEventExpr *) {}
    virtual void PostAction(XCBuiltInMethodName *) {}
    virtual void PostAction(XCFunctionCall *) {}
    virtual void PostAction(experimental::XCFunctionCallV2 *) {}
    virtual void PostAction(XCSysFunctionCall *) {}
    virtual void PostAction(XCSeqPropCall *) {}
    virtual void PostAction(XCIndexedExpr *) {}
    virtual void PostAction(XCKeywordExpr *) {}
    virtual void PostAction(XCMinTypMaxExpr *) {}
    virtual void PostAction(XCPort *) {}
    virtual void PostAction(XCPortConnect *) {}
    virtual void PostAction(XCRange *) {}
    virtual void PostAction(XCRefExpr *) {}
    virtual void PostAction(XCSolveBefore *) {}
    virtual void PostAction(XCTypeOperator *) {}
    virtual void PostAction(XCConcat *) {}
    virtual void PostAction(XCAssignmentPattern *) {}
    virtual void PostAction(XCMultiConcat *) {}
    virtual void PostAction(XCMultiAssignmentPattern *) {}
    virtual void PostAction(XCPatternKeyVal *) {}
    virtual void PostAction(XCStreamingConcat *) {}
    virtual void PostAction(XCConstruct *) {}
    virtual void PostAction(XCClassObjectNew *) {}
    virtual void PostAction(XCDynamicArrayNew *) {}
    virtual void PostAction(XCCoverGroupNew *) {}
    virtual void PostAction(XCLiteral *) {}
    virtual void PostAction(XCIntVal *) {}
    virtual void PostAction(XCRealVal *) {}
    virtual void PostAction(XCTimeLiteral *) {}
    virtual void PostAction(XCRadixVal *) {}
    virtual void PostAction(XCStringVal *) {}
    virtual void PostAction(XCBinary *) {}
    virtual void PostAction(XCUnary *) {}
    virtual void PostAction(XCClockedSequence *) {}
    virtual void PostAction(XCSequenceConcat *) {}
    virtual void PostAction(XCSequenceExpr *) {}
    virtual void PostAction(XCTernary *) {}
    virtual void PostAction(XCDistExpr *) {}
    virtual void PostAction(XCWith *) {}
    virtual void PostAction(XCInlineCstExpr *) {}
    virtual void PostAction(XCWithExpr *) {}
    virtual void PostAction(XCCoverBinValue *) {}
    // virtual void PostAction(XCCoverPointBin *) {}
    virtual void PostAction(XCOpenRangeBinValue *) {}
    virtual void PostAction(XCSelectBinValue *) {}
    virtual void PostAction(XCTransBinValue *) {}
    virtual void PostAction(XCSelectCondition *) {}
    virtual void PostAction(XCDefaultBinValue *) {}
    virtual void PostAction(XCTransRangeList *) {}
    virtual void PostAction(XCTransSet *) {}
    virtual void PostAction(XCSelectedName *) {}
    virtual void PostAction(XCXmr *) {}
    virtual void PostAction(XCAggrSel *) {}
    virtual void PostAction(XCScopeName *) {}
    virtual void PostAction(experimental::XCSelectedNameV2 *) {}
    virtual void PostAction(experimental::XCScopeNameV2 *) {}
    virtual void PostAction(XCCoverBin *) {}
    virtual void PostAction(XCTimingCheckEvent *) {}
    virtual void PostAction(XCPathPulse *) {}

    /// the following methods define visit apis for XCType
    virtual void PostAction(XCType *) {}
    virtual void PostAction(XCBuiltInType *) {}
    virtual void PostAction(XCNetType *) {}
    virtual void PostAction(XCPackedArrayType *) {}
    virtual void PostAction(XCUnpackedArrayType *) {}
    virtual void PostAction(XCStructUnionType *) {}
    virtual void PostAction(XCEnumType *) {}
    virtual void PostAction(XCTypeAlias *) {}
    //    virtual void PostAction(XCNetTypeAlias *) {}
    virtual void PostAction(XCRefType *) {}

    /// the following methods define visit apis for XCStmt
    virtual void PostAction(XCStmt *) {}
    virtual void PostAction(XCAssign *) {}
    virtual void PostAction(XCBlockingAssign *) {}
    virtual void PostAction(XCDeAssign *) {}
    virtual void PostAction(XCNonBlockingAssign *) {}
    virtual void PostAction(XCDisable *) {}
    virtual void PostAction(XCForce *) {}
    virtual void PostAction(XCRelease *) {}
    virtual void PostAction(XCCase *) {}
    virtual void PostAction(XCEmpty *) {}
    virtual void PostAction(XCIfElse *) {}
    virtual void PostAction(XCDelayControl *) {}
    virtual void PostAction(XCEventControl *) {}
    virtual void PostAction(XCEventTrigger *) {}
    virtual void PostAction(XCBeginEnd *) {}
    virtual void PostAction(XCForkJoin *) {}
    virtual void PostAction(XCReturn *) {}
    virtual void PostAction(XCSysTaskCall *) {}
    virtual void PostAction(XCTaskCall *) {}
    virtual void PostAction(experimental::XCTaskCallV2 *) {}
    virtual void PostAction(XCWait *) {}
    virtual void PostAction(XCWaitOrder *) {}
    virtual void PostAction(XCSelectedTaskCall *) {}
    virtual void PostAction(XCLoop *) {}
    virtual void PostAction(XCBreak *) {}
    virtual void PostAction(XCContinue *) {}
    virtual void PostAction(XCDoWhile *) {}
    virtual void PostAction(XCFor *) {}
    virtual void PostAction(XCForeach *) {}
    virtual void PostAction(XCForever *) {}
    virtual void PostAction(XCRepeat *) {}
    virtual void PostAction(XCWhile *) {}
    virtual void PostAction(XCWithStmt *) {}
    virtual void PostAction(XCArrayMethodCall *) {}
    virtual void PostAction(XCAssertion *) {}
    virtual void PostAction(XCInlineCstStmt *) {}

    /// the following methods define visit apis for xc misc
    virtual void PostAction(XCStrength *) {}
    virtual void PostAction(XCProcess *) {}
    virtual void PostAction(XCContAssign *) {}
    virtual void PostAction(XCInst *) {}
    virtual void PostAction(XCGateInst *) {}
    virtual void PostAction(XCTable *) {}
    virtual void PostAction(XCImport *) {}
    virtual void PostAction(XCCaseItem *) {}
    virtual void PostAction(XCCaseOperatorItem *) {}
    virtual void PostAction(XCClockingSigDecl *) {}
    virtual void PostAction(XCClockingSigDir *) {}
    virtual void PostAction(XCDefaultDisableIff *) {}
    virtual void PostAction(XCAttrSpec *) {}
    virtual void PostAction(XCAttrInstance *) {}
    virtual void PostAction(XCComment *) {}
    virtual void PostAction(XCConstraint *) {}
    virtual void PostAction(XCCoverOption *) {}
    virtual void PostAction(XCPathDecl *) {}
    virtual void PostAction(XCPath *) {}
    virtual void PostAction(XCSystemTimingCheck *) {}
    virtual void PostAction(XCPulseControl *) {}
    virtual void PostAction(XCPathPulsePorts *) {}
    virtual void PostAction(XCBaseSig *) {}
    virtual void PostAction(XCNet *) {}
    virtual void PostAction(XCVar *) {}
    virtual void PostAction(XCParam *) {}
    virtual void PostAction(XCInstanceConfig *) {}
    virtual void PostAction(XCCellConfig *) {}
    virtual void PostAction(XCDefaultConfig *) {}
    virtual void PostAction(XCUseClause *) {}

 private:
    bool be_skip_ = false;
};  // class XCListener
}  // namespace frontend::xcdb

```

### 📄 xc_visitor.h (19.5 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once
#include "ast/node/xc_adapt.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_stmt.h"

namespace frontend::xcdb {

/// XCVisitor - A visitor base class which allows you define new operations on a tree.
class XCVisitor {
 protected:
    XCVisitor() = default;

 public:
    virtual ~XCVisitor() = default;

 private:
    /// prevent defining the following default copy constructors
    XCVisitor(const XCVisitor &);
    XCVisitor &operator=(const XCVisitor &);

 public:
    /// the following methods define visit apis for XCDesign
    virtual void VisitXCDesign(XCDesign *);
    virtual void VisitXCLibrary(XCLibrary *);
    /// the following methods define visit apis for XCScope
    virtual void VisitXCScope(XCScope *);
    virtual void VisitXCModule(XCModule *);
    virtual void VisitXCPackage(XCPackage *);
    virtual void VisitXCCompilationUnit(XCCompilationUnit *);
    virtual void VisitXCProgram(XCProgram *);
    virtual void VisitXCUdp(XCUdp *);
    virtual void VisitXCConfiguration(XCConfiguration *);
    virtual void VisitXCModport(XCModport *);
    virtual void VisitXCInterface(XCInterface *);
    virtual void VisitXCClass(XCClass *);
    virtual void VisitXCCoverGroup(XCCoverGroup *);
    virtual void VisitXCCoverSpec(XCCoverSpec *node);
    virtual void VisitXCClockingBlock(XCClockingBlock *);
    virtual void VisitXCSeqProp(XCSeqProp *);
    virtual void VisitXCProperty(XCProperty *);
    virtual void VisitXCSequence(XCSequence *);
    virtual void VisitXCFunc(XCFunc *);
    virtual void VisitXCFunctionCallV2(experimental::XCFunctionCallV2 *node);
    virtual void VisitXCDPIFunc(XCDPIFunc *);
    virtual void VisitXCTask(XCTask *);
    virtual void VisitXCDPITask(XCDPITask *);
    virtual void VisitXCBlock(XCBlock *);
    virtual void VisitXCLabelScope(XCLabelScope *);
    virtual void VisitXCAnonymousScope(XCAnonymousScope *);
    virtual void VisitXCSpecify(XCSpecify *);
    virtual void VisitXCProduction(XCProduction *);
    virtual void VisitXCLet(XCLet *node);
    virtual void VisitXCStructUnionScope(XCStructUnionScope *);

    /// the following methods define visit apis for XCExpr
    virtual void VisitXCExpr(XCExpr *);
    virtual void VisitXCAsterisk(XCAsterisk *);
    virtual void VisitXCDollar(XCDollar *);
    virtual void VisitXCNullLiteral(XCNull *);
    virtual void VisitXCCast(XCCast *);
    virtual void VisitXCCaseOperator(XCCaseOperator *);
    virtual void VisitXCCstExprSet(XCCstExprSet *);
    virtual void VisitXCCstForeachExpr(XCCstForeachExpr *);
    virtual void VisitXCControlExpr(XCControlExpr *);
    virtual void VisitXCEventExpr(XCEventExpr *);
    virtual void VisitXCBuiltInMethodName(XCBuiltInMethodName *);
    virtual void VisitXCFunctionCall(XCFunctionCall *);
    virtual void VisitXCSysFunctionCall(XCSysFunctionCall *);
    virtual void VisitXCSeqPropCall(XCSeqPropCall *);
    virtual void VisitXCIndexedExpr(XCIndexedExpr *);
    virtual void VisitXCKeywordExpr(XCKeywordExpr *);
    virtual void VisitXCMinTypMaxExpr(XCMinTypMaxExpr *);
    virtual void VisitXCPort(XCPort *);
    virtual void VisitXCPortConnect(XCPortConnect *);
    virtual void VisitXCRange(XCRange *);
    virtual void VisitXCRefExpr(XCRefExpr *);
    virtual void VisitXCSolveBefore(XCSolveBefore *);
    virtual void VisitXCTypeOperator(XCTypeOperator *);
    virtual void VisitXCConcat(XCConcat *);
    virtual void VisitXCAssignmentPattern(XCAssignmentPattern *);
    virtual void VisitXCMultiConcat(XCMultiConcat *);
    virtual void VisitXCMultiAssignmentPattern(XCMultiAssignmentPattern *);
    virtual void VisitXCPatternKeyVal(XCPatternKeyVal *);
    virtual void VisitXCStreamingConcat(XCStreamingConcat *);
    virtual void VisitXCConstruct(XCConstruct *);
    virtual void VisitXCClassObjectNew(XCClassObjectNew *);
    virtual void VisitXCDynamicArrayNew(XCDynamicArrayNew *);
    virtual void VisitXCCoverGroupNew(XCCoverGroupNew *);
    virtual void VisitXCLiteral(XCLiteral *);
    virtual void VisitXCSimpleNumber(XCIntVal *);
    virtual void VisitXCRealLiteral(XCRealVal *);
    virtual void VisitXCTimeLiteral(XCTimeLiteral *);
    virtual void VisitXCBasedNumber(XCRadixVal *);
    virtual void VisitXCStringLiteral(XCStringVal *);
    virtual void VisitXCBinary(XCBinary *);
    virtual void VisitXCUnary(XCUnary *);
    virtual void VisitXCClockedSequence(XCClockedSequence *);
    virtual void VisitXCSequenceConcat(XCSequenceConcat *);
    virtual void VisitXCSequenceExpr(XCSequenceExpr *);
    virtual void VisitXCTernary(XCTernary *);
    virtual void VisitXCDistExpr(XCDistExpr *);
    virtual void VisitXCWith(XCWith *);
    virtual void VisitXCInlineCstExpr(XCInlineCstExpr *);
    virtual void VisitXCWithExpr(XCWithExpr *);
    virtual void VisitXCCoverBinValue(XCCoverBinValue *);
    // virtual void VisitXCCoverPointBin(XCCoverPointBin *node);
    virtual void VisitXCOpenRangeBinValue(XCOpenRangeBinValue *node);
    virtual void VisitXCSelectBinValue(XCSelectBinValue *node);
    virtual void VisitXCTransBinValue(XCTransBinValue *node);
    virtual void VisitXCSelectCondition(XCSelectCondition *node);
    virtual void VisitXCDefaultBinValue(XCDefaultBinValue *node);
    virtual void VisitXCTransRangeList(XCTransRangeList *node);
    virtual void VisitXCTransSet(XCTransSet *node);
    virtual void VisitXCSelectedName(XCSelectedName *);
    virtual void VisitXCXmr(XCXmr *);
    virtual void VisitXCAggrSel(XCAggrSel *node);
    virtual void VisitXCScopeName(XCScopeName *);
    virtual void VisitXCSelectedNameV2(experimental::XCSelectedNameV2 *node);
    virtual void VisitXCScopeNameV2(experimental::XCScopeNameV2 *);
    virtual void VisitXCCoverBin(XCCoverBin *node);
    virtual void VisitXCCoverOptionKeyword(XCCoverOptionKeyword *node);
    virtual void VisitXCTimingCheckEvent(XCTimingCheckEvent *node);
    virtual void VisitXCPathPulse(XCPathPulse *);
    virtual void VisitXCLetCall(XCLetCall *node);

    /// the following methods define visit apis for XCType
    virtual void VisitXCType(XCType *);
    virtual void VisitXCBuiltInType(XCBuiltInType *);
    virtual void VisitXCNetType(XCNetType *);
    virtual void VisitXCPackedArrayType(XCPackedArrayType *);
    virtual void VisitXCUnpackedArrayType(XCUnpackedArrayType *);
    virtual void VisitXCStructUnionType(XCStructUnionType *);
    virtual void VisitXCEnumType(XCEnumType *);
    virtual void VisitXCTypeAliasType(XCTypeAlias *);
    virtual void VisitXCNetTypeAlias(XCNetTypeAlias *);
    virtual void VisitXCRefType(XCRefType *);
    virtual void VisitXCUnelaboratedType(XCUnelaboratedType *);

    /// the following methods define visit apis for XCStmt
    virtual void VisitXCStmt(XCStmt *);
    virtual void VisitXCAssign(XCAssign *);
    virtual void VisitXCBlockingAssign(XCBlockingAssign *);
    virtual void VisitXCDeAssign(XCDeAssign *);
    virtual void VisitXCNonBlockingAssign(XCNonBlockingAssign *);
    virtual void VisitXCDisable(XCDisable *);
    virtual void VisitXCForce(XCForce *);
    virtual void VisitXCRelease(XCRelease *);
    virtual void VisitXCCase(XCCase *);
    virtual void VisitXCEmpty(XCEmpty *);
    virtual void VisitXCIfElse(XCIfElse *);
    virtual void VisitXCDelayControl(XCDelayControl *);
    virtual void VisitXCEventControl(XCEventControl *);
    virtual void VisitXCEventTrigger(XCEventTrigger *);
    virtual void VisitXCBeginEnd(XCBeginEnd *);
    virtual void VisitXCForkJoin(XCForkJoin *);
    virtual void VisitXCReturn(XCReturn *);
    virtual void VisitXCSysTaskCall(XCSysTaskCall *);
    virtual void VisitXCTaskCall(XCTaskCall *);
    virtual void VisitXCTaskCallV2(experimental::XCTaskCallV2 *);
    virtual void VisitXCWait(XCWait *);
    virtual void VisitXCWaitOrder(XCWaitOrder *);
    virtual void VisitXCSelectedTaskCall(XCSelectedTaskCall *);
    virtual void VisitXCLoop(XCLoop *);
    virtual void VisitXCBreak(XCBreak *);
    virtual void VisitXCContinue(XCContinue *);
    virtual void VisitXCDoWhile(XCDoWhile *);
    virtual void VisitXCFor(XCFor *);
    virtual void VisitXCForeach(XCForeach *);
    virtual void VisitXCForever(XCForever *);
    virtual void VisitXCRepeat(XCRepeat *);
    virtual void VisitXCWhile(XCWhile *);
    virtual void VisitXCWithStmt(XCWithStmt *);
    virtual void VisitXCArrayMethodCall(XCArrayMethodCall *);
    virtual void VisitXCAssertion(XCAssertion *node);
    virtual void VisitXCInlineCstStmt(XCInlineCstStmt *);
    virtual void VisitXCRandSequence(XCRandSequence *);

    /// the following methods define visit apis for xc misc
    virtual void VisitXCStrength(XCStrength *);
    virtual void VisitXCProcess(XCProcess *);
    virtual void VisitXCContAssign(XCContAssign *);
    virtual void VisitXCInst(XCInst *);
    virtual void VisitXCGateInst(XCGateInst *);
    virtual void VisitXCTable(XCTable *);
    virtual void VisitXCImport(XCImport *);
    virtual void VisitXCCaseItem(XCCaseItem *);
    virtual void VisitXCCaseOperatorItem(XCCaseOperatorItem *);
    virtual void VisitXCClockingSigDecl(XCClockingSigDecl *);
    virtual void VisitXCClockingSigDir(XCClockingSigDir *);
    virtual void VisitXCDefaultDisableIff(XCDefaultDisableIff *);
    virtual void VisitXCAttrSpec(XCAttrSpec *);
    virtual void VisitXCAttrInstance(XCAttrInstance *);
    virtual void VisitXCComment(XCComment *);
    virtual void VisitXCConstraint(XCConstraint *);
    virtual void VisitXCCoverOption(XCCoverOption *node);
    virtual void VisitXCPathDecl(XCPathDecl *node);
    virtual void VisitXCPath(XCPath *node);
    virtual void VisitXCSystemTimingCheck(XCSystemTimingCheck *node);
    virtual void VisitXCPulseControl(XCPulseControl *node);
    virtual void VisitXCPathPulsePorts(XCPathPulsePorts *node);
    virtual void VisitXCBaseSig(XCBaseSig *node);
    virtual void VisitXCNet(XCNet *node);
    virtual void VisitXCVariable(XCVar *node);
    virtual void VisitXCParam(XCParam *node);
    virtual void VisitXCInstanceConfig(XCInstanceConfig *node);
    virtual void VisitXCCellConfig(XCCellConfig *node);
    virtual void VisitXCDefaultConfig(XCDefaultConfig *node);
    virtual void VisitXCUseClause(XCUseClause *node);
    virtual void VisitXCNetAlias(XCNetAlias *node);
    virtual void VisitXCRandSequenceRule(XCRandSequenceRule *node);

 protected:
    // traverse methods
    virtual void TraverseNode(XCNode *node) {
        if (node) {
            node->Accept(*this);
        }
    }

    template <class T>
    void TraverseList(const XCList<T> &list) {
        for (auto l : list) {
            if (!l)
                return;
            TraverseNode(l);
        }
    }

    template <class T>
    void TraverseVector(const XCVector<T> &vector) {
        for (auto v : vector) {
            TraverseNode(v);
        }
    }

    template <class T>
    void TraverseOrderedHash(const XCOrderedHash<T> &vector) {
        for (auto v : vector) {
            TraverseNode(v);
        }
    }
    /// we add these apis, to avoid duplicate code in listener pattern.
    void TraverseXCNode(XCNode *node) {}

    void TraverseXCScope(XCScope *node);
    void TraverseXCModule(XCModule *node);
    void TraverseXCPackage(XCPackage *node);
    void TraverseXCCompilationUnit(XCCompilationUnit *node);
    void TraverseXCProgram(XCProgram *node);
    void TraverseXCUdp(XCUdp *node);
    void TraverseXCConfiguration(XCConfiguration *node);
    void TraverseXCModport(XCModport *node);
    void TraverseXCInterface(XCInterface *node);
    void TraverseXCClass(XCClass *node);
    void TraverseXCCoverGroup(XCCoverGroup *node);
    void TraverseXCCoverSpec(XCCoverSpec *node);
    void TraverseXCClockingBlock(XCClockingBlock *node);
    void TraverseXCSeqProp(XCSeqProp *node);
    void TraverseXCProperty(XCProperty *node);
    void TraverseXCSequence(XCSequence *node);
    void TraverseXCFunc(XCFunc *node);
    void TraverseXCDPIFunc(XCDPIFunc *node);
    void TraverseXCTask(XCTask *node);
    void TraverseXCDPITask(XCDPITask *node);
    void TraverseXCBlock(XCBlock *node);
    void TraverseXCLabelScope(XCLabelScope *node);
    void TraverseXCAnonymousScope(XCAnonymousScope *node);
    void TraverseXCSpecify(XCSpecify *node);
    void TraverseXCProduction(XCProduction *node);

    void TraverseXCExpr(XCExpr *node);
    void TraverseXCAsterisk(XCAsterisk *node);
    void TraverseXCDollar(XCDollar *node);
    void TraverseXCNullLiteral(XCNull *node);
    void TraverseXCCast(XCCast *node);
    void TraverseXCCaseOperator(XCCaseOperator *node);
    void TraverseXCCstExprSet(XCCstExprSet *node);
    void TraverseXCCstForeachExpr(XCCstForeachExpr *node);
    void TraverseXCControlExpr(XCControlExpr *node);
    void TraverseXCEventExpr(XCEventExpr *node);
    void TraverseXCBuiltInMethodName(XCBuiltInMethodName *node);
    void TraverseXCFunctionCall(XCFunctionCall *node);
    void TraverseXCFunctionCallV2(experimental::XCFunctionCallV2 *node);
    void TraverseXCSysFunctionCall(XCSysFunctionCall *node);
    void TraverseXCSeqPropCall(XCSeqPropCall *node);
    void TraverseXCIndexedExpr(XCIndexedExpr *node);
    void TraverseXCKeywordExpr(XCKeywordExpr *node);
    void TraverseXCMinTypMaxExpr(XCMinTypMaxExpr *node);
    void TraverseXCPort(XCPort *node);
    void TraverseXCPortConnect(XCPortConnect *node);
    void TraverseXCRange(XCRange *node);
    void TraverseXCRefExpr(XCRefExpr *node);
    void TraverseXCSolveBefore(XCSolveBefore *node);
    void TraverseXCTypeOperator(XCTypeOperator *node);
    void TraverseXCConcat(XCConcat *node);
    void TraverseXCAssignmentPattern(XCAssignmentPattern *node);
    void TraverseXCMultiConcat(XCMultiConcat *node);
    void TraverseXCMultiAssignmentPattern(XCMultiAssignmentPattern *node);
    void TraverseXCPatternKeyVal(XCPatternKeyVal *node);
    void TraverseXCStreamingConcat(XCStreamingConcat *node);
    void TraverseXCConstruct(XCConstruct *node);
    void TraverseXCClassObjectNew(XCClassObjectNew *node);
    void TraverseXCDynamicArrayNew(XCDynamicArrayNew *node);
    void TraverseXCCoverGroupNew(XCCoverGroupNew *node);
    void TraverseXCLiteral(XCLiteral *node);
    void TraverseXCSimpleNumber(XCIntVal *node);
    void TraverseXCRealLiteral(XCRealVal *node);
    void TraverseXCTimeLiteral(XCTimeLiteral *node);
    void TraverseXCBasedNumber(XCRadixVal *node);
    void TraverseXCStringLiteral(XCStringVal *node);
    void TraverseXCBinary(XCBinary *node);
    void TraverseXCUnary(XCUnary *node);
    void TraverseXCClockedSequence(XCClockedSequence *node);
    void TraverseXCSequenceConcat(XCSequenceConcat *node);
    void TraverseXCSequenceExpr(XCSequenceExpr *node);
    void TraverseXCTernary(XCTernary *node);
    void TraverseXCDistExpr(XCDistExpr *node);
    void TraverseXCWith(XCWith *node);
    void TraverseXCInlineCstExpr(XCInlineCstExpr *node);
    void TraverseXCWithExpr(XCWithExpr *node);
    void TraverseXCCoverBinValue(XCCoverBinValue *node);
    void TraverseXCOpenRangeBinValue(XCOpenRangeBinValue *node);
    void TraverseXCSelectBinValue(XCSelectBinValue *node);
    void TraverseXCDefaultBinValue(XCDefaultBinValue *node);
    void TraverseXCTransBinValue(XCTransBinValue *node);
    void TraverseXCSelectCondition(XCSelectCondition *node);
    void TraverseXCTransRangeList(XCTransRangeList *node);
    void TraverseXCTransSet(XCTransSet *node);
    void TraverseXCSelectedName(XCSelectedName *node);
    void TraverseXCXmr(XCXmr *node);
    void TraverseXCAggrSel(XCAggrSel *node);
    void TraverseXCScopeName(XCScopeName *node);
    void TraverseXCSelectedNameV2(experimental::XCSelectedNameV2 *node);
    void TraverseXCScopeNameV2(experimental::XCScopeNameV2 *node);
    void TraverseXCCoverBin(XCCoverBin *node);
    void TraverseXCCoverOptionKeyword(XCCoverOptionKeyword *node);
    void TraverseXCTimingCheckEvent(XCTimingCheckEvent *node);
    void TraverseXCPathPulse(XCPathPulse *node);

    void TraverseXCType(XCType *node);
    void TraverseXCBuiltInType(XCBuiltInType *node);
    void TraverseXCNetType(XCNetType *node);
    void TraverseXCPackedArrayType(XCPackedArrayType *node);
    void TraverseXCUnpackedArrayType(XCUnpackedArrayType *node);
    void TraverseXCStructUnionType(XCStructUnionType *node);
    void TraverseXCEnumType(XCEnumType *node);
    void TraverseXCTypeAliasType(XCTypeAlias *node);
    void TraverseXCNetTypeAlias(XCNetTypeAlias *node);
    void TraverseXCRefType(XCRefType *node);

    void TraverseXCStmt(XCStmt *node);
    void TraverseXCAssign(XCAssign *node);
    void TraverseXCBlockingAssign(XCBlockingAssign *node);
    void TraverseXCDeAssign(XCDeAssign *node);
    void TraverseXCNonBlockingAssign(XCNonBlockingAssign *node);
    void TraverseXCDisable(XCDisable *node);
    void TraverseXCForce(XCForce *node);
    void TraverseXCRelease(XCRelease *node);
    void TraverseXCCase(XCCase *node);
    void TraverseXCEmpty(XCEmpty *node);
    void TraverseXCIfElse(XCIfElse *node);
    void TraverseXCDelayControl(XCDelayControl *node);
    void TraverseXCEventControl(XCEventControl *node);
    void TraverseXCEventTrigger(XCEventTrigger *node);
    void TraverseXCBeginEnd(XCBeginEnd *node);
    void TraverseXCForkJoin(XCForkJoin *node);
    void TraverseXCReturn(XCReturn *node);
    void TraverseXCSysTaskCall(XCSysTaskCall *node);
    void TraverseXCTaskCall(XCTaskCall *node);
    void TraverseXCTaskCallV2(experimental::XCTaskCallV2 *node);
    void TraverseXCWait(XCWait *node);
    void TraverseXCWaitOrder(XCWaitOrder *node);
    void TraverseXCSelectedTaskCall(XCSelectedTaskCall *node);
    void TraverseXCLoop(XCLoop *node);
    void TraverseXCBreak(XCBreak *node);
    void TraverseXCContinue(XCContinue *node);
    void TraverseXCDoWhile(XCDoWhile *node);
    void TraverseXCFor(XCFor *node);
    void TraverseXCForeach(XCForeach *node);
    void TraverseXCForever(XCForever *node);
    void TraverseXCRepeat(XCRepeat *node);
    void TraverseXCWhile(XCWhile *node);
    void TraverseXCWithStmt(XCWithStmt *node);
    void TraverseXCArrayMethodCall(XCArrayMethodCall *node);
    void TraverseXCAssertion(XCAssertion *node);
    void TraverseXCInlineCstStmt(XCInlineCstStmt *node);
    void TraverseXCRandSequence(XCRandSequence *node);

    void TraverseXCStrength(XCStrength *node);
    void TraverseXCProcess(XCProcess *node);
    void TraverseXCContAssign(XCContAssign *node);
    void TraverseXCInst(XCInst *node);
    void TraverseXCGateInst(XCGateInst *node);
    void TraverseXCTable(XCTable *node);
    void TraverseXCImport(XCImport *node);
    void TraverseXCCaseItem(XCCaseItem *node);
    void TraverseXCCaseOperatorItem(XCCaseOperatorItem *node);
    void TraverseXCClockingSigDecl(XCClockingSigDecl *node);
    void TraverseXCClockingSigDir(XCClockingSigDir *node);
    void TraverseXCDefaultDisableIff(XCDefaultDisableIff *node);
    void TraverseXCAttrSpec(XCAttrSpec *node);
    void TraverseXCAttrInstance(XCAttrInstance *node);
    void TraverseXCComment(XCComment *node);
    void TraverseXCConstraint(XCConstraint *node);
    void TraverseXCCoverOption(XCCoverOption *node);
    void TraverseXCPathDecl(XCPathDecl *node);
    void TraverseXCPath(XCPath *node);
    void TraverseXCSystemTimingCheck(XCSystemTimingCheck *node);
    void TraverseXCPulseControl(XCPulseControl *node);
    void TraverseXCPathPulsePorts(XCPathPulsePorts *node);
    void TraverseXCBaseSig(XCBaseSig *node);
    void TraverseXCNet(XCNet *node);
    void TraverseXCVariable(XCVar *node);
    void TraverseXCParam(XCParam *node);
    void TraverseXCInstanceConfig(XCInstanceConfig *node);
    void TraverseXCCellConfig(XCCellConfig *node);
    void TraverseXCDefaultConfig(XCDefaultConfig *node);
    void TraverseXCUseClause(XCUseClause *node);
    void TraverseXCNetAlias(XCNetAlias *node);
    void TraverseXCRandSequenceRule(XCRandSequenceRule *node);
    // void TraverseXCCoverPointBin(XCCoverPointBin *node);
};  // class XCVisitor
}  // namespace frontend::xcdb

```

## 📁 ast/node

### 📋 目录结构

📄 xc_adapt.h (5.1 KB)
📄 xc_builder.h (14.4 KB)
📄 xc_class_id.h (4.6 KB)
📄 xc_config.h (2.9 KB)
📄 xc_design.h (8.3 KB)
📄 xc_expr.h (121.9 KB)
📄 xc_fwd.h (342 字节)
📄 xc_fwd.inc (4.1 KB)
📄 xc_misc.h (53.1 KB)
📄 xc_node.h (34.1 KB)
📄 xc_number.h (2.4 KB)
📄 xc_scope.h (90.7 KB)
📄 xc_stmt.h (48.1 KB)
📄 xc_type.h (27.1 KB)

### 📄 文件内容

### 📄 xc_adapt.h (5.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include <list>
#include <vector>
#include <string>
#include <deque>
#include <map>
#include <set>
#include <queue>
#include <memory>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include "ast/node/xc_fwd.h"
#include "xcutil/container/x_ordered_hash.h"
#include "xcutil/container/x_ordered_map.h"

namespace frontend::xcdb {
using XCString = std::string;
using XCStringView = std::string_view;

template <class T>
using XCVector = std::vector<T>;

template <class T>
using XCList = std::list<T>;

template <class T>
using XCDeque = std::deque<T>;

template <class T>
using XCQueue = std::queue<T>;

template <class T>
using XCStack = std::stack<T>;

template <class K, class V, class C = std::less<K> >
using XCTreeMap = std::map<K, V, C>;

template <class K, class C = std::less<K> >
using XCTreeSet = std::set<K, C>;

template <class K, class V, class H = std::hash<K>, class E = std::equal_to<K> >
using XCHashMap = std::unordered_map<K, V, H, E>;

template <class K, class H = std::hash<K>, class E = std::equal_to<K> >
using XCHashSet = std::unordered_set<K, H, E>;

template <class K, class H = std::hash<K>, class E = std::equal_to<K> >
using XCHashMSet = std::unordered_multiset<K, H, E>;

template <class K, class V, class C = std::less<K> >
using XCMap = XCTreeMap<K, V, C>;

template <class K, class C = std::less<K> >
using XCSet = XCTreeSet<K, C>;

template <class K, class H = std::hash<K>, class E = std::equal_to<K> >
using XCOrderedHash = xcutil::x_ordered_hash<K, H, E>;

template <class K, class V, class H = std::hash<K>, class E = std::equal_to<K> >
using XCOrderedMap = xcutil::x_ordered_map<K, V, H, E>;

// template <class T>
// using XCSequence = XCList<T>;

template <class T>
using XCSharedPtr = std::shared_ptr<T>;
template <class T>
using XCUniquePtr = std::unique_ptr<T>;

template <class T, class U>
T SafeCast(U u) {
    return static_cast<T>(u);
}

template <class T>
using XCIter = typename std::list<T>::iterator;

template <class T>
using XCRevIter = typename std::list<T>::reverse_iterator;

template <class T>
using XCConstIter = typename std::list<T>::const_iterator;

template <class T>
using XCConstRevIter = typename std::list<T>::const_reverse_iterator;

template <class T>
using XCVecIter = typename std::vector<T>::iterator;

template <class T>
using XCVecRevIter = typename std::vector<T>::reverse_iterator;

template <class T>
using XCVecConstIter = typename std::vector<T>::const_iterator;

template <class T>
using XCVecConstRevIter = typename std::vector<T>::const_reverse_iterator;

// The callback function will be triggered before the deconstruction
using XCDestroyCbk = void(*)(XCNode*, void*);  // function and pointer of data
using XCDestroyPair = std::pair<XCDestroyCbk, void*>;

// The callback function will be triggered after the new construction
using XCCopyCbk = void(*)(XCNode*, XCNode*, void*);  // function and pointer of data
using XCCopyPair = std::pair<XCCopyCbk, void*>;

// The callback function will be triggered after the replacement
using XCReplaceCbk = void(*)(XCNode*, XCNode*, void*);  // function and pointer of data
using XCReplacePair = std::pair<XCReplaceCbk, void*>;

// The callback function will be triggered after the new construction
using XCMakeCbk = void(*)(XCNode*, void*);  // function and pointer of data
using XCMakePair = std::pair<XCMakeCbk, void*>;


#define XCI_LITE_STACK_SIZE 10000
template <class T>
class XciLiteStack {
 public:
    explicit XciLiteStack(int size = XCI_LITE_STACK_SIZE);
    ~XciLiteStack();

    void push(T *);
    T *pop();
    void resize();
    T *peek() const;
    bool empty() const;

 private:
    T **arr;
    int top;
    int capacity;
};

//===------------------------------------------------------------------------------===//
// Implementation of class XciLiteStack
//===------------------------------------------------------------------------------===//
template <class T>
XciLiteStack<T>::XciLiteStack(int size) {
    arr = new T *[size];
    capacity = size;
    top = -1;
}

template <class T>
XciLiteStack<T>::~XciLiteStack() {
    for (int i = 0; i <= top; i++)
        delete arr[i];
    delete[] arr;
}

template <class T>
void XciLiteStack<T>::push(T *item) {
    if (top == capacity - 1) {
        resize();
    }
    arr[++top] = item;
}

template <class T>
T *XciLiteStack<T>::pop() {
    if (empty())
        assert(0);
    return arr[top--];
}

template <class T>
T *XciLiteStack<T>::peek() const {
    if (!empty())
        return arr[top];
    else
        assert(0);
    return nullptr;
}

template <class T>
bool XciLiteStack<T>::empty() const {
    return top == -1;
}

template <class T>
void XciLiteStack<T>::resize() {
    int newCap = capacity * 2;
    T **newArr = new T *[newCap];
    memcpy(newArr, arr, capacity * sizeof(T *));
    capacity = newCap;
    delete[] arr;
    arr = newArr;
}


}  // namespace frontend::xcdb

namespace std {
template <>
struct hash<const frontend::xcdb::XCString> {
    std::size_t operator()(const frontend::xcdb::XCString &s) const {
        return std::hash<std::string>{}(s);
    }
};
}  // namespace std

```

### 📄 xc_builder.h (14.4 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

//===---------------------------------------------------------------------===//
//
// This file defines global apis that build nodes of the xcdb tree.
// part of the nodes are made in XCScope, but others are global apis declared in
// this file.
//
//===---------------------------------------------------------------------===//

#pragma once
#include <string>
#include <vector>
#include "ast/node/xc_fwd.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_adapt.h"
#include "ast/node/xc_misc.h"
#include "strid/StrID.hpp"
#include "sourcel/sourcel.h"

namespace frontend::xcdb {

//======== apis for design element nodes ========//
XCDesign* MakeDesign();
XCLibrary* MakeLibrary(const XCString& name);
XCModule* MakeModule(const STRING::StrID& name, token_type type, xcu::sourcel::SourceL loc);
XCConfiguration* MakeConfig(const STRING::StrID& name, XCVector<XCExpr*> top_mods, XCVector<XCConfigRule*> config_rules,
                            xcu::sourcel::SourceL loc);
XCCompilationUnit* MakeCompilationUnit(const STRING::StrID& name, xcu::sourcel::SourceL loc);

//======== apis for scope nodes ========//
XCConstraint* MakeConstraint(STRING::StrID name, xcu::sourcel::SourceL loc);

//======== apis for expr nodes ========//
XCAsterisk* MakeAsterisk(xcu::sourcel::SourceL loc);
XCDollar* MakeDollar(xcu::sourcel::SourceL loc);
XCNull* MakeNullLiteral(xcu::sourcel::SourceL loc);
XCCast* MakeCast(XCExpr* target_type, XCExpr* expr, xcu::sourcel::SourceL loc);
XCCaseOperator* MakeCaseOperator(xcu::sourcel::SourceL loc);
XCExpr* MakeControlExpr(XCExpr* delay, XCExpr* repeat, XCList<XCExpr*> evt_ctrls, xcu::sourcel::SourceL loc);
XCExpr* MakeEventExpr(token_type edge, XCExpr* expr, XCExpr* iff_cond, xcu::sourcel::SourceL loc);
XCCstExprSet* MakeCstExprSet(XCList<XCExpr*>&& exprs, xcu::sourcel::SourceL loc);
XCCstForeachExpr* MakeForeachOperator(XCExpr* loop_array, XCList<XCNode*>&& loop_indexes,
                                      XCList<XCExpr*>&& constriant_exprs, xcu::sourcel::SourceL loc);
XCBuiltInMethodName* MakeBuiltInMethodName(token_type type, xcu::sourcel::SourceL loc);
XCFunctionCall* MakeFuncCall(xcu::sourcel::SourceL loc);
XCSysFunctionCall* MakeSysFuncCall(xcu::sourcel::SourceL loc);
XCSeqPropCall* MakeSeqPropCall(XCSeqProp* seqprop, xcu::sourcel::SourceL loc);
XCIndexedExpr* MakeIndexedExpr(xcu::sourcel::SourceL loc);
XCKeywordExpr* MakeKeywordExpr(xcu::sourcel::SourceL loc);
XCMinTypMaxExpr* MakeMinTypMaxExpr(xcu::sourcel::SourceL loc);
/// MakeUnelaboratedModulePort just used to make port for unelaborated module
XCPort* MakeUnelaboratedModulePort(const STRING::StrID& name, xcu::sourcel::SourceL loc);
XCPortConnect* MakePortConnect(XCPort* port, XCExpr* actual, xcu::sourcel::SourceL loc);
XCRange* MakeRange(XCExpr* left, XCExpr* right, token_type type,  // default token_type : kTK_UNDEF
                   xcu::sourcel::SourceL loc);
XCRefExpr* MakeRefExpr(STRING::StrID name, xcu::sourcel::SourceL loc);
XCRefExpr* MakeRefExpr(XCNode* tgt, xcu::sourcel::SourceL loc);
XCSolveBefore* MakeSolveBefore(XCList<XCExpr*>&& solve_list, XCList<XCExpr*>&& before_list, xcu::sourcel::SourceL loc);
XCTypeOperator* MakeTypeOperator(XCExpr* arg, xcu::sourcel::SourceL loc);
XCConcat* MakeConcat(xcu::sourcel::SourceL loc);
XCAssignmentPattern* MakeAssignmentPattern(xcu::sourcel::SourceL loc);
XCMultiConcat* MakeMultiConcat(xcu::sourcel::SourceL loc);
XCMultiAssignmentPattern* MakeMultiAssignmentPattern(xcu::sourcel::SourceL loc);
XCPatternKeyVal* MakePatternKeyVal(xcu::sourcel::SourceL loc);
XCStreamingConcat* MakeStreamingConcat(xcu::sourcel::SourceL loc);
XCClassObjectNew* MakeClassObjectNew(XCVector<XCExpr*>&& args, xcu::sourcel::SourceL loc);
XCDynamicArrayNew* MakeDynamicArrayNew(XCVector<XCExpr*>&& args, XCExpr* size, xcu::sourcel::SourceL loc);
XCCoverGroupNew* MakeCoverGroupNew(XCVector<XCExpr*>&& args, xcu::sourcel::SourceL loc);
XCIntVal* MakeIntVal(int value, xcu::sourcel::SourceL loc);
XCRealVal* MakeRealLiteral(double val, xcu::sourcel::SourceL loc);
XCTimeLiteral* MakeTimeLiteral(const std::string& val, xcu::sourcel::SourceL loc);
XCRadixVal* MakeRadixVal(unsigned size, xcu::sourcel::SourceL loc);
XCRadixVal* MakeRadixVal(const XCString& str, xcu::sourcel::SourceL loc);
XCStringVal* MakeStringLiteral(const std::string& val, xcu::sourcel::SourceL loc);
XCBinary* MakeBinary(XCExpr* left, token_type oper, XCExpr* right, xcu::sourcel::SourceL loc);
XCUnary* MakeUnary(token_type oper, XCExpr* arg, xcu::sourcel::SourceL loc);
XCClockedSequence* MakeClockedSequence(XCExpr* event_expr, XCExpr* sequence, xcu::sourcel::SourceL loc);
XCSequenceConcat* MakeSequenceConcat(XCExpr* left, XCExpr* cycle_delay_range, XCExpr* right, xcu::sourcel::SourceL loc);
XCSequenceExpr* MakeSequenceExpr(XCScope* upper_scope, XCExpr* arg, xcu::sourcel::SourceL loc);
XCTernary* MakeTernary(XCExpr* if_expr, XCExpr* then_expr, XCExpr* else_expr, xcu::sourcel::SourceL loc);
XCCstCondExpr* MakeCstCondExpr(XCExpr* if_expr, XCExpr* then_expr, XCExpr* else_expr, xcu::sourcel::SourceL loc);
XCDistExpr* MakeDistOperator(token_type oper, XCExpr* arg, XCList<XCExpr*>&& dist_list, xcu::sourcel::SourceL loc);
XCInlineCstExpr* MakeInlineCstExpr(XCExpr* left, bool is_std, XCList<XCExpr*>&& with_args, XCList<XCExpr*>&& constraint,
                                   xcu::sourcel::SourceL loc);
XCWithExpr* MakeWithExpr(XCExpr* left, XCExpr* right, xcu::sourcel::SourceL loc);
XCOpenRangeBinValue* MakeOpenRangeBinValue(XCExpr* range_expr, XCExpr* with_expr, XCExpr* iff_expr,
                                           XCVector<XCExpr*>&& open_range_list, xcu::sourcel::SourceL loc);
XCSelectBinValue* MakeSelectBinValue(XCExpr* select_expr, XCExpr* iff_expr, xcu::sourcel::SourceL loc);
XCSelectCondition* MakeSelectCondition(xcu::sourcel::SourceL loc);
XCTransBinValue* MakeTransBinValue(XCExpr* iff_expr, XCVector<XCTransSet*>&& trans_list, xcu::sourcel::SourceL loc);
XCDefaultBinValue* MakeDefaultBinValue(XCExpr* iff_expr, xcu::sourcel::SourceL loc);
XCXmr* MakeXmr(xcu::sourcel::SourceL loc);
XCXmr* MakeXmr(XCList<XCExpr*> prefixes, XCNode* tgt, xcu::sourcel::SourceL loc);
XCAggrSel* MakeAggrSel(xcu::sourcel::SourceL loc);
XCAggrSel* MakeAggrSel(XCList<XCExpr*> prefixes, XCNode* tgt, xcu::sourcel::SourceL loc);
XCScopeName* MakeScopeName(xcu::sourcel::SourceL loc);
XCScopeName* MakeScopeName(XCList<XCExpr*> prefixes, XCNode* tgt, xcu::sourcel::SourceL loc);
XCTransRangeList* MakeTransRangeList(XCVector<XCExpr*> trans_item, XCExpr* repetition, xcu::sourcel::SourceL loc);
XCTransSet* MakeTransSet(XCVector<XCTransRangeList*>& array_of_trans_list, xcu::sourcel::SourceL loc);
XCPathPulse* MakePathPulse(xcu::sourcel::SourceL loc);
XCCoverOptionKeyword* MakeCoverOptionKeyword(XCCoverOption::mem_identifier option, xcu::sourcel::SourceL loc);

//======== apis for type nodes ========//
XCBuiltInType* MakeBuiltInType(token_type type, token_type sign_tk, bool is_implicit_type, xcu::sourcel::SourceL loc);
XCNetType* MakeNetType(token_type kind, XCType* data_type, xcu::sourcel::SourceL loc);
XCNetTypeAlias* MakeNetTypeAlias(const STRING::StrID& name, XCType* data_type, XCFunc* func, xcu::sourcel::SourceL loc);
XCPackedArrayType* MakePackedArrayType(XCType* ele_type, XCVector<XCRange*> pkd_dims, xcu::sourcel::SourceL loc);
XCUnpackedArrayType* MakeUnpackedArrayType(XCType* ele_type, xcu::sourcel::SourceL loc);
XCStructUnionType* MakeStructUnionType(XCStructUnionScope* ref_tgt, const xcu::sourcel::SourceL& loc);

XCEnumType* MakeEnumType(XCType* base_type, xcu::sourcel::SourceL loc);
XCRefType* MakeRefType(XCNode* xc_node, xcu::sourcel::SourceL loc);
XCUnelaboratedType* MakeXCUnelaboratedType(STRING::StrID& name, xcu::sourcel::SourceL& loc);

//======== apis for stmt nodes ========//
XCAssign* MakeAssign(XCExpr* left, XCExpr* right, xcu::sourcel::SourceL loc);
XCBlockingAssign* MakeBlockingAssign(XCExpr* left, XCControlExpr* control, XCExpr* right, token_type op_type,
                                     xcu::sourcel::SourceL loc);
XCDeAssign* MakeDeAssign(XCExpr* left, xcu::sourcel::SourceL loc);
XCNonBlockingAssign* MakeNonBlockingAssign(XCExpr* left, XCControlExpr* control, XCExpr* right,
                                           xcu::sourcel::SourceL loc);
XCDisable* MakeDisable(xcu::sourcel::SourceL loc);
XCForce* MakeForce(XCExpr* left, XCExpr* right, xcu::sourcel::SourceL loc);
XCRelease* MakeRelease(XCExpr* left, xcu::sourcel::SourceL loc);
XCCase* MakeCase(xcu::sourcel::SourceL loc);
XCEmpty* MakeEmptyStmt(xcu::sourcel::SourceL loc);
XCIfElse* MakeIfElse(XCExpr* if_expr, XCStmt* then_stmt, XCStmt* else_stmt, xcu::sourcel::SourceL loc);
XCDelayControl* MakeDelayControl(XCExpr* delay, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCEventControl* MakeEventControl(XCList<XCExpr*> sens, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCEventTrigger* MakeEventTrigger(XCControlExpr* control, XCExpr* name, xcu::sourcel::SourceL loc);
XCBeginEnd* MakeBeginEnd(XCBlock* block, xcu::sourcel::SourceL loc);
XCForkJoin* MakeForkJoin(XCBlock* block, xcu::sourcel::SourceL loc);
XCReturn* MakeReturn(XCExpr* val, xcu::sourcel::SourceL loc);
XCSysTaskCall* MakeSysTaskCall(xcu::sourcel::SourceL loc);
XCTaskCall* MakeTaskCall(xcu::sourcel::SourceL loc);
XCWait* MakeWait(XCExpr* condition, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCWaitOrder* MakeWaitOrder(XCStmt* pass_stmt, XCStmt* fail_stmt, xcu::sourcel::SourceL loc);
XCSelectedTaskCall* MakeXCSelectedTaskCall(XCSelectedName* xmr, xcu::sourcel::SourceL loc);
XCBreak* MakeBreak(xcu::sourcel::SourceL loc);
XCContinue* MakeContinue(xcu::sourcel::SourceL loc);
XCDoWhile* MakeDoWhile(XCExpr* condition, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCFor* MakeFor(xcu::sourcel::SourceL loc);
XCForeach* MakeForeach(XCExpr* array, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCForever* MakeForever(XCStmt* stmt, xcu::sourcel::SourceL loc);
XCRepeat* MakeRepeat(XCExpr* condition, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCWhile* MakeWhile(XCExpr* condition, XCStmt* stmt, xcu::sourcel::SourceL loc);
XCArrayMethodCall* MakeArrayMethodCall(XCStmt* left, XCExpr* right, xcu::sourcel::SourceL loc);
XCInlineCstStmt* MakeInlineCstStmt(XCStmt* left, bool is_std, XCList<XCExpr*>&& with_args, XCList<XCExpr*>&& constraint,
                                   xcu::sourcel::SourceL loc);
XCImmediateAssertion* MakeImmediateAssertion(unsigned assert_cover_property, unsigned is_deferred, unsigned is_final,
                                             XCExpr* property_spec, XCStmt* then_stmt, XCStmt* else_stmt,
                                             xcu::sourcel::SourceL loc);
XCConcurrentAssertion* MakeConcurrentAssertion(unsigned assert_cover_property, unsigned seqprop_token, XCExpr* if_expr,
                                               XCStmt* then_stmt, XCStmt* else_stmt, xcu::sourcel::SourceL loc);
XCRandSequence* MakeRandSequence(XCBlock* block, xcu::sourcel::SourceL loc);
//======== apis for misc nodes ========//
XCStrength* MakeStrength(token_type lval, token_type rval, xcu::sourcel::SourceL loc);
XCTable* MakeTable(xcu::sourcel::SourceL loc);
XCImport* MakeImport(xcu::sourcel::SourceL loc);
XCCaseItem* MakeCaseItem(xcu::sourcel::SourceL loc);
XCCaseOperatorItem* MakeCaseOperatorItem(xcu::sourcel::SourceL loc);
XCClockingSigDecl* MakeClockingSigDecl(XCVector<XCBaseSig*> sigs, XCClockingSigDir* clk_dir,
                                       XCClockingSigDir* out_clk_dir, xcu::sourcel::SourceL loc);
XCClockingSigDir* MakeClockingSigDir(token_type dir, token_type edge, XCControlExpr* delay_ctl,
                                     xcu::sourcel::SourceL loc);
XCDefaultDisableIff* MakeDefaultDisableIff(xcu::sourcel::SourceL loc);
XCAttrSpec* MakeAttrSpec(STRING::StrID name, XCExpr* value, xcu::sourcel::SourceL loc);
XCAttrInstance* MakeAttrInst(XCVector<XCAttrSpec*> specs, xcu::sourcel::SourceL loc);
XCAttrInstance* MakeAttrInst(STRING::StrID name, XCExpr* value, xcu::sourcel::SourceL loc);
XCComment* MakeComment(const XCString& comment, xcu::sourcel::SourceL loc);
XCPath* MakePath(xcu::sourcel::SourceL loc);
XCTimingCheckEvent* MakeTimingCheckEvent(XCExpr* terminal_desc, XCExpr* condition, xcu::sourcel::SourceL loc);
XCPathPulsePorts* MakePathPulsePorts(xcu::sourcel::SourceL loc);
XCInstanceConfig* MakeInstanceConfig(XCExpr* inst_ref, XCUseClause* use_clause, XCVector<STRING::StrID> liblist,
                                     xcu::sourcel::SourceL loc);
XCCellConfig* MakeCellConfig(XCExpr* inst_ref, XCUseClause* use_clause, XCVector<STRING::StrID> liblist,
                             xcu::sourcel::SourceL loc);
XCDefaultConfig* MakeDefaultConfig(XCVector<STRING::StrID> liblist, xcu::sourcel::SourceL loc);
XCUseClause* MakeUseClause(XCExpr* cell_ref, bool is_config, XCVector<XCExpr*> param_values, xcu::sourcel::SourceL loc);
XCRandSequenceRule* MakeRandSequenceRule(xcu::sourcel::SourceL loc);
XCLetCall* MakeLetCall(xcu::sourcel::SourceL loc);
XCNetAlias* MakeNetAlias(XCVector<XCExpr*>&& members, const xcu::sourcel::SourceL& loc);
//======== apis for other nodes ========//
XCGenerateInfo* MakeGenerateInfo(STRING::StrID elab_name, STRING::StrID orig_name, xcu::sourcel::SourceL loc,
                                 bool is_escaped_name);

namespace experimental {

XCSelectedNameV2* MakeSelectedName(XCExpr* prefix, XCExpr* target, xcu::sourcel::SourceL loc);
XCScopeNameV2* MakeScopeName(XCExpr* prefix, XCExpr* target, xcu::sourcel::SourceL loc);
XCFunctionCallV2* MakeFuncCall(xcu::sourcel::SourceL loc);
XCTaskCallV2* MakeTaskCall(xcu::sourcel::SourceL loc);

/// \brief Merge nodes into XCNode's containing select operations (XCSelectedName, XCFunctionCall, XCTaskCall,
///        and XCIndexedExpr).
///
/// \param[in] nodes are borrowed, which means that it's callers' responsibility to manage the memory.
/// \param[in] loc source location of the resultant Node and it's components
///
/// \example ToSelectedName([a.b[i], c[j]], loc) yields XCIndexedExpr "a.b[i].c[j]"
/// \example ToSelectedName([a, b[i], c], loc) yields XCSelectedName "a.b[i].c"
/// \example ToSelectedName([a, b.c[i], d], loc) yields XCSelectedName "a.b.c[i].d"
/// \example ToSelectedName([foo, bar()], loc) yields XCFunctionCall "foo.bar()"
template <typename T, template <typename...> typename Cont,
          typename = std::enable_if_t<std::is_base_of_v<XCNode, std::remove_const_t<T>>>>
XCNode* Merge(const Cont<T*>& nodes, const xcu::sourcel::SourceL& loc) {
    XCVector<XCNode*> args;
    std::for_each(nodes.begin(), nodes.end(), [&args](T* node) -> void {
        args.template emplace_back(const_cast<typename std::remove_const_t<T>*>(node));
    });
    return Merge(args, loc);
}

}  // namespace experimental

/// ... others
}  // namespace frontend::xcdb

```

### 📄 xc_class_id.h (4.6 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

namespace frontend::xcdb {

/* -------------------------------------------------------------- */

// The following enum contains all non-abstract verilog class ids derived from XCNode.
// // We use GetClassIds() instead RTTI, because ANSI's C++ RTTI is too expensive (extra item
// // in virtual function table).

enum XC_CLASS_ID : unsigned {
    ID_XC_BEGIN_TABLE = 0,  // The first marker (unused) - specifies starting value

    ID_XCNODE = 1,

    /// design
    ID_XCDESIGN = 2,
    ID_XCLIBRARY = 3,

    /// scope
    ID_XCMODULE = 6,
    ID_XCPACKAGE,
    ID_XCCOMPILATIONUNIT,
    ID_XCPROGRAM,
    ID_XCUDP,
    ID_XCCONFIGURATION,
    ID_XCMODPORT,
    ID_XCINTERFACE,
    ID_XCCLASS,
    ID_XCCOVERGROUP,
    ID_XCCLOCKINGBLOCK,
    ID_XCFUNC,
    ID_XCDPIFUNC,
    ID_XCTASK,
    ID_XCDPITASK,
    ID_XCCOVERSPEC,
    ID_XCSEQPROP,
    ID_XCSEQUENCE,
    ID_XCPROPERTY,
    ID_XCBLOCK,
    ID_XCLABELSCOPE,
    ID_XCANONYMOUSSCOPE,
    ID_XCSPECIFY,
    ID_XCPRODUCTION,
    ID_XCLET,
    ID_XCSTRUCTUNIONSCOPE,
    ID_XCRANDSEQUENCERULE,

    /// expr
    ID_XCEXPR = 40,
    ID_XCASTERISK,
    ID_XCDOLLAR,
    ID_XCNULLLITERAL,
    ID_XCCAST,
    ID_XCCSTEXPRSET,
    ID_XCCSTFOREACHEXPR,
    ID_XCCONTROLEXPR,
    ID_XCEVENTEXPR,
    ID_XCBUILTINMETHODNAME,
    ID_XCFUNCTIONCALL,
    ID_XCSYSFUNCTIONCALL,
    ID_XCLETCALL,
    ID_XCSEQPROPCALL,
    ID_XCINDEXEDEXPR,
    ID_XCKEYWORDEXPR,
    ID_XCMINTYPMAXEXPR,
    ID_XCPORT,
    ID_XCPORTCONNECT,
    ID_XCRANGE,
    ID_XCREFEXPR,
    ID_XCSOLVEBEFORE,
    ID_XCTYPEOPERATOR,
    ID_XCCASEOPERATOR,
    ID_XCCONCAT,
    ID_XCASSIGNMENTPATTERN,
    ID_XCMULTICONCAT,
    ID_XCMULTIASSIGNMENTPATTERN,
    ID_XCPATTERNKEYVALUE,
    ID_XCSTREAMINGCONCAT,
    ID_XCCONSTRUCT,
    ID_XCCLASSOBJECTNEW,
    ID_XCDYNAMICARRAYNEW,
    ID_XCCOVERGROUPNEW,
    ID_XCLITERAL,
    ID_XCINTVAL,
    ID_XCREALVAL,
    ID_XCTIMELITERAL,
    ID_XCRADIXVAL,
    ID_XCSTRINGVAL,
    ID_XCBINARY,
    ID_XCUNARY,
    ID_XCCLOCKEDSEQUENCE,
    ID_XCSEQUENCECONCAT,
    ID_XCSEQUENCEEXPR,
    ID_XCTERNARY,
    ID_XCCSTCONDEXPR,
    ID_XCCSTDISTEXPR,
    ID_XCWITH,
    ID_XCINLINECSTEXPR,
    ID_XCWITHEXPR,
    ID_XCCOVERBINVALUE,
    ID_XCOPENRANGEBINVALUE,
    ID_XCSELECTBINVALUE,
    ID_XCTRANSBINVALUE,
    ID_XCDEFAULTBINVALUE,
    ID_XCSELECTCONDITION,
    ID_XCTRANSRANGELIST,
    ID_XCTRANSSET,
    ID_XCSELECTEDNAME,
    ID_XCXMR,
    ID_XCAGGRSEL,
    ID_XCSCOPENAME,
    ID_XCCOVERBIN,
    ID_XCCOVEROPTIONKEYWORD,
    ID_XCTIMINGCHECKEVENT,
    ID_XCPATHPULSE,
    ID_XCFUNCTIONCALL_V2,
    ID_XCSELECTEDNAME_V2,
    ID_XCSCOPENAME_V2,

    /// type
    ID_XCTYPE = 120,
    ID_XCBUILTINTYPE,
    ID_XCNETTYPE,
    ID_XCPACKEDARRAYTYPE,
    ID_XCUNPACKEDARRAYTYPE,
    ID_XCSTRUCTUNIONTYPE,
    ID_XCENUMTYPE,
    ID_XCTYPEALIAS,
    ID_XCNETTYPEALIAS,
    ID_XCREFTYPE,
    ID_XCUNELABORATEDTYPE,

    /// statement
    ID_XCSTMT = 140,
    ID_XCASSIGN,
    ID_XCBLOCKINGASSIGN,
    ID_XCDEASSIGN,
    ID_XCNONBLOCKINGASSIGN,
    ID_XCDISABLE,
    ID_XCFORCE,
    ID_XCRELEASE,
    ID_XCCASE,
    ID_XCEMPTY,
    ID_XCIFELSE,
    ID_XCASSERTION,
    ID_XCCONCURRENTASSERTION,
    ID_XCIMMEDIATEASSERTION,
    ID_XCDELAYCONTROL,
    ID_XCEVENTCONTROL,
    ID_XCEVENTTRIGGER,
    ID_XCBEGINEND,
    ID_XCFORKJOIN,
    ID_XCRETURN,
    ID_XCSYSTASKCALL,
    ID_XCTASKCALL,
    ID_XCSELECTEDTASKCALL,
    ID_XCWAIT,
    ID_XCWAITORDER,
    ID_XCLOOP,
    ID_XCBREAK,
    ID_XCCONTINUE,
    ID_XCDOWHILE,
    ID_XCFOR,
    ID_XCFOREACH,
    ID_XCFOREVER,
    ID_XCREPEAT,
    ID_XCWHILE,
    ID_XCWITHSTMT,
    ID_XCARRAYMETHODCALL,
    ID_XCINLINECSTSTMT,
    ID_XCRANDSEQUENCE,
    ID_XCTASKCALL_V2,

    /// misc
    ID_XCSTRENGTH = 200,
    ID_XCPROCESS,
    ID_XCCONTASSIGN,
    ID_XCINST,
    ID_XCGATEINST,
    ID_XCTABLE,
    ID_XCIMPORT,
    ID_XCCASEITEM,
    ID_XCCASEOPERATORITEM,
    ID_XCCLOCKINGSIGDECL,
    ID_XCCLOCKINGSIGDIR,
    ID_XCDEFAULTDISABLEIFF,
    ID_XCCONSTRAINT,
    ID_XCATTRSPEC,
    ID_XCATTRINSTANCE,
    ID_XCCOMMENT,
    ID_XCCOVEROPTION,
    ID_XCBASESIG,
    ID_XCNET,
    ID_XCVAR,
    ID_XCPARAM,
    ID_XCPATHDECL,
    ID_XCPATH,
    ID_XCSYSTEMTIMINGCHECK,
    ID_XCPATHPULSEPORTS,
    ID_XCPULSECONTROL,
    ID_XCCONFIGRULE,
    ID_XCINSTANCECONFIG,
    ID_XCCELLCONFIG,
    ID_XCDEFAULTCONFIG,
    ID_XCUSECLAUSE,
    ID_XCNETALIAS,

    /// do not use any more, only for old version.
    ID_XCTIMEUNIT,
    ID_XCEXPORT,
    ID_XCCHECKER,

    ID_XC_END_TABLE  // The last marker (unused)
};

/* -------------------------------------------------------------- */
}  // namespace frontend::xcdb

```

### 📄 xc_config.h (2.9 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

namespace frontend::xcdb {

/// define diff user flag size
const std::size_t default_uflag_size = 8;
const std::size_t process_uflag_size = 56;
const std::size_t ca_uflag_size = 48;
const std::size_t inst_uflag_size = 16;
const std::size_t basesig_uflag_size = 128;
const std::size_t param_uflag_size = default_uflag_size;
const std::size_t idxexpr_uflag_size = 16;
const std::size_t portconn_uflag_size = default_uflag_size;
const std::size_t scope_uflag_size = 48;
const std::size_t stmt_uflag_size = 64;
const std::size_t type_uflag_size = default_uflag_size;
const std::size_t pathdecl_uflag_size = default_uflag_size;
const std::size_t systemtimingcheck_uflag_size = 16;

const std::size_t qualifier_size = 32;

/// other configs
/// driver load type
enum DRIVE_LOAD_TYPE : unsigned {
    kDLT_NONE = 0x0,
    kDLT_LOAD = 0x1,
    kDLT_DRIVE = 0x2,
    kDLT_SELECTEDNAME_TGT = 0x4,
    kDLT_BIDIRECT = 0x8
};

/// expr type in parent node, similar: PassASTExprWalker::ExprNode
enum EXPR_UPPER_CONTEXT {
    kEUC_NONE,
    kEUC_ARRAYMETHODCALL_RIGHT,
    kEUC_ARG_INPUT,
    kEUC_ARG_OUTPUT,
    kEUC_ARG_INOUT,
    kEUC_ARG_REF,
    kEUC_ARG_INTF,
    kEUC_INST_INPUT,
    kEUC_INST_OUTPUT,
    kEUC_INST_INOUT,
    kEUC_INST_REF,
    kEUC_INST_INTF,
    kEUC_ASSERTION_PROPERTYSPEC,
    kEUC_PROCEDURAL_ASSIGN_LVAL,
    kEUC_PROCEDURAL_ASSIGN_RVAL,
    kEUC_BASESIG_INIT,
    kEUC_BA_CONTROL,
    kEUC_BA_LVAL,
    kEUC_BA_RVAL,
    kEUC_CASE_CONDITION,
    kEUC_CASEITEM_CONDITION,
    kEUC_CONCURRENTASSERTION_SVACLKEXPR,
    kEUC_CLOCKINGBLOCK_CLOCKINGEVENT,
    kEUC_CONSTRAINT_CSTEXPR,
    kEUC_CA_DELAY,
    kEUC_CA_LVAL,
    kEUC_CA_RVAL,
    kEUC_COVERBIN_INIT,
    kEUC_COVERBIN_RANGE,
    kEUC_COVERGROUP_COVEREVENT,
    kEUC_COVEROPTION_VALUE,
    kEUC_COVERSPEC_BIN,
    kEUC_COVERSPEC_IFF,
    kEUC_COVERSPEC_POINT,
    kEUC_DEASSIGN_LEFT,
    kEUC_DELAYCONTROL_DELAY,
    kEUC_DOWHILE_CONDITION,
    kEUC_DYNAMICARRAYNEW_SIZE,
    kEUC_EVENTCONTROL_SENS,
    kEUC_EVENTTRIGGER_CONTROL,
    kEUC_EVENTTRIGGER_EVENTNAME,
    kEUC_FOR_CONDITION,
    kEUC_FORCE_LEFT,
    kEUC_FORCE_RIGHT,
    kEUC_FOREACH_ARRAY,
    kEUC_GATEINST_DELAY,
    kEUC_IF_EXPR,
    kEUC_INDEXEDEXPR_INDEX,
    kEUC_INLINECSTEXPR_LEFT,
    kEUC_INLINECSTEXPR_ARG,
    kEUC_INLINECSTEXPR_CST,
    kEUC_INLINECSTSTMT_CSTEXPR,
    kEUC_INLINECSTSTMT_WITHARG,
    kEUC_MODPORT_PORT,
    kEUC_NET_DELAY,
    kEUC_NETALIAS_MEMBER,
    kEUC_NBA_CONTROL,
    kEUC_NBA_LVAL,
    kEUC_NBA_RVAL,
    kEUC_PATH_DATASOURCE,
    kEUC_PATH_INTERMINAL,
    kEUC_PATH_OUTTERMINAL,
    kEUC_PORT_INIT,
    kEUC_RELEASE_LEFT,
    kEUC_REPEAT_CONDITION,
    kEUC_RETURN_EXPR,
    kEUC_SEQPROP_SEPC,
    kEUC_SYSTEMTIMINGCHECK_ARG,
    kEUC_WAIT_CONDITION,
    kEUC_WAITORDER_EVENT,
    kEUC_WHILE_CONDITION,
    kEUC_XCPATHDECL_CONDITION,
    kEUC_XCPATHDECL_DELAY,
    kEUC_SELECTEDNAME_TGT,
    kEUC_ALL
};

/// ...
}  // namespace frontend::xcdb

```

### 📄 xc_design.h (8.3 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include <utility>
#include <vector>
#include <queue>
#include <set>
#include <map>
#include "ast/node/xc_adapt.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_node.h"
#include "sourcel/sourcel.h"
#include "ast/node/xc_stmt.h"
#include "ast/api/xc_visitor.h"

namespace frontend::xcdb {
using xcu::sourcel::SourceL;

/// XCDesign - A XCDesign containing all units in given design.
/// including: library, config, module, top-module, defparam, package, program, class etc
class XCDesign : public XCNode {
 protected:
    virtual ~XCDesign() = default;

 public:
    XCDesign &operator=(const XCDesign &) = delete;
    XCDesign &operator=(XCDesign &&) = delete;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    enum DESIGN_DUMP_STYLE {      // for the Dump API only
        ACCORDING_TO_OPTION = 0,  // according to -rd_diag_xcdb
        TO_SINGLE_FILE,         // dump everything into one single file design_<suffix>.v
        TO_JSON,                // dump everything into one single json file
        BY_MODULE,              // dump by module to by_mod_<suffix>/<lib>_<module>_<suffix>.v
        BY_COMPILATION_UNIT,    // dump by compilation-unit to by_cu_<suffix>/<lib>_<cu_name>_<suffix>.v
        BY_LIBRARY              // dump by lib to by_lib_<suffix>/<lib>_<suffix>.v
    };
    /// pretty print design
    void Dump(DESIGN_DUMP_STYLE dump_style, const std::string &suffix = "", const std::string &out_dir = "",
              const std::string &tgt_name = "work");
    XCDesign *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDesign() const override;

    void AddLibrary(XCLibrary *lib);
    void RemoveLibrary(XCLibrary *lib);
    void DeleteLibrary(const STRING::StrID &name);
    XCLibrary *GetLibrary(const std::string &name) const;
    XCVector<XCLibrary *> &GetLibraries();
    XCVecConstIter<XCLibrary *> LibraryBegin() const;
    XCVecConstIter<XCLibrary *> LibraryEnd() const;
    XCLibrary *GetWorkLib(const std::string &name) const;
    XCLibrary *GetWorkLib() const;  // default lib
    void SetWorkLib(XCLibrary *work_lib);

    XCString GetLibraryPath(const XCString &lib_name) const;
    unsigned AddLibraryPath(const XCString &lib_name, const XCString &dir_name);
    unsigned RemoveLibraryPath(const XCString &lib_name);
    void ResetAllLibraryPaths();
    const XCString &GetDefaultLibraryPath() const;
    unsigned SetDefaultLibraryPath(const XCString &path);

    // void AddTopModule(XCModule *top_mod, bool isDPIBridge = false);
    // bool RemoveTopModule(const STRING::StrID &name);
    // void ResetTopModules();
    XCModule *GetTopModule(const STRING::StrID &mod_name) const;
    XCVector<XCModule *> GetTopModules() const;

    XCModule *SplitModule(XCInst *inst, const STRING::StrID &module_name, bool is_flatten = false);
    XCModule *SplitModule(XCVector<XCNode *> hier_path, bool need_upward = false, bool need_downward = false);
    XCModule *SplitModuleInternal(XCInst *inst, bool need_downward = true);

 public:
    unsigned ReplaceLib(XCLibrary *o, XCLibrary *n, unsigned delete_old = true) override;

 public:
    /// print all items in the vector modules into file which named abs_fname.
    static void DumpToSingleFile(const XCVector<XCModule *> &modules, const XCString &abs_fname);

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    void f_9e248ac8(std::ostream &os, int arg1 = 0);
    void f_3efc7592(const std::string &suffix = "", const std::string &out_dir = "");
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    unsigned long f_63d84289() const override;
    unsigned f_6e62f958(const XCHashSet<XCString> &reserve_libs);
    unsigned f_e0d9bb17(const XCHashSet<XCString> &src_lib_names, const XCString &tgt_lib_name);
    void f_dd30c246(unsigned arg1);
    XCVecConstIter<unsigned> f_a2cb46a2() const;
    XCVecConstIter<unsigned> f_76a96b1b() const;
    const XCVector<unsigned> &f_93bd4909() const;
    void f_37c3c8b9(XCComment *);
    const XCVector<XCComment *> &f_f83338c0();
    void f_da9cd5bb(XCString & arg1);
    const XCVector<XCString> f_9373a9f6();
    void f_64a3938d();
    void f_6380869a(xcu::sourcel::SourceL arg1);
    const XCVector<xcu::sourcel::SourceL> &f_b43f96cb() const;
    void f_c3326874(const xcu::sourcel::SourceL& arg1);
    XCString f_c0506fb2();
    XCString f_b9825ab5();
    void f_954ee049();
    int f_8745f86c();
    void f_5b878ce2();
    unsigned f_b6eba31b(const XCString &db_dir, const XCString &label = "");
    unsigned f_47561c43(const XCString &db_dir, const XCString &expect_label = "",
                        XCHashMap<XCString, XCHashSet<XCString>> ondemand_lib_mods = {});
    unsigned f_9ab61650(const XCString &lib_name, const XCString &db_dir, const XCString &label = "",
                        bool save_global_data = true);
    unsigned f_766b84ae(const XCString &lib_name, const XCString &db_dir, const XCString &expect_label = "",
                        bool save_global_data = true,
                        XCHashMap<XCString, XCHashSet<XCString>> ondemand_lib_mods = {});
    unsigned f_b4ea5bdc(const XCString &db_dir = "", const XCString &label = "");
    unsigned f_4deb17fa(const XCString &db_dir = "", const XCString &expect_label = "");
    unsigned f_83f1d27c(const XCString &db_dir = "");
    unsigned f_8fd51c2f(const XCString &db_dir, const XCString &label = "");
    unsigned f_124103a5(const XCString &db_dir, const XCString &expect_label = "");
    static bool f_6889eae5();
    static XCString f_06b473c8(const XCString &db_dir);
    static XCString f_9ef4a8c8(const XCString &db_dir);
    static XCString f_28719c77(const XCString &db_dir);
    bool f_9648a1dd();
    bool f_9c162997();
    bool f_11f9319c();
    void f_ff2406f2(bool arg1);
    void f_d53725ef(bool arg1);
    void f_4d1d5b8e(bool arg1);
    static XCDesign *f_912e53f2(XCDesign *design);
};  // class XCDesign

/// XCLibrary - Libraies are associated with a name, the default lib name is "work".
/// A library also contains module-list etc.
class XCLibrary : public XCNode {
 protected:
    virtual ~XCLibrary() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCLibrary *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    bool IsLibrary() const override;

    /// return true if the library is empty, otherwise return false.
    bool IsLibraryEmpty() const;
    bool IsStdLibrary() const;

    XCVector<XCPackage *> GetUnitPackages() const;
    const STRING::StrID &GetName() const override;

    unsigned AddModule(XCModule *decl);
    XCModule *GetModule(const STRING::StrID &mod_name) const;
    const XCVector<XCModule *> &GetModules() const;
    bool RemoveModule(const STRING::StrID &name, bool is_delete = true);
    XCVecIter<XCModule *> EraseModule(XCVecConstIter<XCModule *> iterator, bool is_delete = true);
    bool RenameModule(const STRING::StrID &old_name, const STRING::StrID &new_name);  // just change module's name
    XCVecConstIter<XCModule *> InsertModule(XCVecConstIter<XCModule *> iterator, XCModule *mod);
    /**
     * @brief remove the module without deleting it.
     * @return return true if success.
     */
    bool DetachModule(XCModule *module);
    bool ClearModuleTable();

    XCVecConstIter<XCModule *> ModuleBegin() const;
    XCVecConstIter<XCModule *> ModuleEnd() const;

    /// generate a unique name based on prefix, avoid using same name with the existing modules.
    STRING::StrID GenerateUniqueModuleName(const std::string &prefix);

 public:
    unsigned ReplaceModule(XCModule *o, XCModule *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    unsigned long f_63d84289() const override;
};  // class XCLibrary

/// delete scopes
}  // namespace frontend::xcdb

```

### 📄 xc_expr.h (121.9 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once
#include <functional>
#include <utility>
#include <vector>
#include <string>
#include <bitset>
#include <cstring>
#include <limits.h>
#include "ast/node/xc_fwd.h"
#include "ast/node/xc_adapt.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_number.h"
#include "ast/node/xc_misc.h"

namespace frontend::xcdb {
/**
 * @brief XCExpr is a base class for all Verilog expression parse tree nodes. \n
 * This varies from constants (XCLiteral), name references (XCRefExpr etc)
 * to operators (XCUnary, XCBinary) and odd-balls like
 * port associations (XCPortConnect) which appears in port-association lists
 * of instantiations...
 */
class XCExpr : public XCNode {
 protected:
    virtual ~XCExpr() = default;

 public:
    void Accept(XCVisitor &visitor) override;
    /**
     * @brief get width and sign of expr.
     * the abs of return value is width.
     * if return value is negative, means signed otherwise is unsigned.
     * e.g. -32: signed 32bit
     */
    virtual long WidthSign(XCResolveTable *resolve_table = nullptr);
    XCExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override = 0;

 public:
    /// return true.
    bool IsExpr() const override;

    // ============================================apis for Type & State========================================== //
    enum EXPR_BASE_MEM_TYPE : char {
        kEXPR_BM_TYPE_UNDEF = 0,  ///< undefined

        kEXPR_BM_TYPE_2,    ///< 2-state type like bit/ int, with only 0/1 value at each bit     '2' in ir
        kEXPR_BM_TYPE_4,    ///< 4-state type like reg/ integer, with 0/1/x/z value at each bit  'v' in ir
        kEXPR_BM_TYPE_STR,  ///< string type can be seen as a special kind of type_2

        kEXPR_BM_TYPE_REAL,       ///< Real type like real/ realtime in verilog
        kEXPR_BM_TYPE_SHORT_REAL  ///< Short-real type with a different memory arrangement with real
    };
    /// set context width/sign for this expression.
    virtual void SetContextWidthSign(long ws);
    /// set context state type for this expression, see details in enum EXPR_BASE_MEM_TYPE.
    virtual void SetContextStateType(EXPR_BASE_MEM_TYPE st);
    /// get context width and sign for this expression, width = abs(return value),
    /// if return value is negative, means signed otherwise is unsigned.
    virtual long GetContextWidthSign() const;
    /// get context state type of this expression, see details in enum EXPR_BASE_MEM_TYPE.
    virtual EXPR_BASE_MEM_TYPE GetContextStateType() const;

    /// returns true if expression contains (dot-separated) hierarchical name.
    virtual bool HasHierName() const;
    /// check if constant has x or z.
    virtual bool HasXZ();
    /// get type token of this expression
    /// 1 + 2 which is a XCBinary, its type token is kTK_INTEGER.
    virtual token_type GetTypeToken();
    /// return true if tp is one of {kTK_REAL, kTK_SHORTREAL, kTK_REALTIME}
    static bool TypeTokenIsReal(token_type tp);
    /// check if tp is 2state type, e.g. kTK_INT, kTK_BIT, kTK_REAL...
    static bool TypeTokenIs2State(token_type tp);
    /// check if tp is 4state type, e.g. kTK_LOGIC, kTK_REG, kTK_TIME...
    static bool TypeTokenIs4State(token_type tp);
    static bool IsKindToken(token_type tp);

    /// Judge whether the expr is real.
    /// e.g. (1*1.1) -> ture    (1||1.1) -> false  (in vcs: (1||1.1) +2)/2 = 1, not 1.5)
    virtual bool IsInvolvingReal();
    /// 4-state:0/1/x/z
    virtual bool Is4State();
    /// 2-state:0/1
    virtual bool Is2State();
    /// return true if unpacked dimension count > 0
    virtual bool IsUnpacked();
    /// get unpacked dimension number of this node, e.g. int a[2][3]; => return 2
    virtual unsigned UnpackedDimCount();
    // ============================================apis for Type & State========================================== //

    // ==========================apis for derived classes: add member to derived classes========================== //
    /// reimplement by XCCast, XCEventExpr, return nullptr by default.
    virtual XCExpr *GetExpr() const;
    /// get prefix part of a expression, reimplement by index and selectedname, return nullptr by default.
    virtual XCExpr *GetPrefix() const;
    /// get target part of a selectedname or get referenced variable for XCRefExpr, see details in the derived classes.
    virtual XCNode *GetTarget() const;
    /// return true if contains virtual interface in this expression.
    virtual bool ContainsVirtualInterfaces() const;
    /// The return XCType node is not new, please do not delete explicitly.
    virtual XCType *GetRefTargetXCType();
    // virtual void SetVarType(XCType *type);
    /// get initial value, reimplement by XCBaseSig, XCParam, XCCoverBin, return nullptr by default.
    virtual XCExpr *GetInitialValue() const;
    /// get edge type of XCEventExpr, maybe kTK_NEGEDGE, kTK_POSEDGE, kTK_EDGE, default return kTK_UNDEF
    virtual token_type GetEdge() const;

    // ==========================apis for derived classes: add member to derived classes========================== //

    // ============================================apis for const expr============================================== //
    /// See if this expression node is a constant.
    virtual bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const;
    /// Literal value of a const expr. A XCLiteral will be created
    /// as return val, and thus it should be deleted after use.
    /// For performance reasons, use IsConstExpr() first to confirm the possibility that convert node to a const value
    virtual XCLiteral *ConstVal(long width_sign = 0, XCResolveTable *resolve_table = nullptr);
    /// An internal api to calculate expr's const value.
    virtual XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr);
    // ============================================apis for const expr============================================== //

    // ============================================apis for drive load============================================== //
    // GetExprSignalList may need NOT count function call arg signal
    enum sig_context_kind : unsigned {
        kEXPR_SIG_ALL = 0x0,
        kEXPR_SIG_NO_TFCALL = 0x1,        /// do not get signal in TFCall and XCConstruct(a = new(b))
        kEXPR_SIG_NO_SELECTEDNAME = 0x2,  /// do not get signal in selected name
        kEXPR_SIG_ONLY_IN_INDEX = 0x4,    /// only get signal in index expr: a[b] = c[d[e]]; ==>  get b,d,e
        kEXPR_SIG_ONLY_PREFIX = 0x8,      /// only get prefix signal: a[b] = c[d[e]]; ==>  get a,c
        kEXPR_SIG_NO_PORTCONN = 0x10,     /// checkout port connection, when port connection is argument of task call
        kEXPR_SIG_GET_XMR_EXPR = 0x20,    /// get XMR instead of base sig
        kEXPR_SIG_GET_XMR_TGT = 0x40      /// get XCXmr target
    };

    /// get type of this expression.
    /// e.g. expr is 1 + 2, its type info is a XCBuiltInType whose type_token is kTK_INTEGER and signed.
    [[nodiscard]] virtual XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr);
    /// return true if this expression is equal with other.
    virtual bool IsExprEqual(XCExpr const &other) const;
    /// get scope which contains this expression.
    XCScope * GetUpperScope() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual void f_0c2a9e11(XCList<XCNode *> &signals, unsigned arg1 = kEXPR_SIG_ALL);
    virtual void f_0335036f(XCHashSet<XCBaseSig *> &signals, unsigned arg1 = kEXPR_SIG_ALL);
    XCNode * f_f881e1d4() const override;
    virtual void f_e32f840b(XCNode * arg1);
    std::pair<XCNode *, EXPR_UPPER_CONTEXT> f_d39e76ae(bool stop_in_selected_tgt = false);
};  // class XCExpr

/// '*'
class XCAsterisk : public XCExpr {
 protected:
    virtual ~XCAsterisk() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCAsterisk *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsAsterisk() const override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCAsterisk


/// '$' literal
class XCDollar : public XCExpr {
 protected:
    virtual ~XCDollar() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDollar *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsDollar() const override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCDollar

/// `null' literal
class XCNull : public XCExpr {
 protected:
    virtual ~XCNull() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCNull *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsNull() const override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCNull

/// casting expression: casting_type' (expression), such as type cast and width cast.
class XCCast : public XCExpr {
 protected:
    virtual ~XCCast() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    XCCast *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    /// return true
    bool IsCast() const override;

    token_type GetTypeToken() override;
    // bool IsUnpacked() override;  possible to be unpacked?

    /**
     * @brief get target type of this cast expression, target type may be:
     * byte, shortint, int, longint, integer, time, bit, logic, reg, shortreal, real, realtime
     * ps_type_identifier, ps_parameter_identifier
     * signing, string, const, const_primary
     * numeric constant
     */
    XCExpr *GetTargetType() const;
    /// set target type of this expression as type.
    virtual void SetTargetType(XCExpr *type);

    /// get the expression which is casted.
    XCExpr *GetExpr() const;
    virtual void SetExpr(XCExpr *expr);

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCast


/// see LRM 18.5, { {constraint_expression} }
class XCCstExprSet : public XCExpr {
 protected:
    virtual ~XCCstExprSet() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCstExprSet *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCstExprSet() const override;

    virtual const XCList<XCExpr *> &GetExpressions();
    /// for drive load
    virtual void AppendExpr(XCExpr *expr, XCNode *dla_ctx);
    virtual void AppendExprs(XCVector<XCExpr *> &exprs, XCNode *dla_ctx);
    virtual void RemoveExpr(XCExpr *expr, XCNode *dla_ctx, bool is_delete = true);
    virtual void RemoveExprs(XCNode *dla_ctx, bool is_delete = true);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCstExprSet

/// see LRM 18.5.8, foreach( array_identifier[loop_variable] ) ...
class XCCstForeachExpr : public XCExpr {
 protected:
    virtual ~XCCstForeachExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int level) const override;
    XCCstForeachExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCstForeachExpr() const override;

    virtual XCAnonymousScope *GetScope();
    virtual void SetScope(XCAnonymousScope *scp);
    XCScope *GetUpperScope() const override;

    /// return a list of all loop variables, e.g. foreach(A[i, j, k]), return {i, j, k}
    virtual const XCList<XCNode *> &GetIndexes();
    virtual const XCList<XCExpr *> &GetConstriantExprs();
    /// return the loop array, e.g. foreach(A[i, j, k]), return A
    virtual XCExpr *GetLoopArray();

    /// for add/remove index
    void AppendIndex(XCNode* node);
    void RemoveIndex(XCNode* node);
    XCConstIter<XCNode*> BeginIndex() const;
    XCConstIter<XCNode*> EndIndex() const;
    XCIter<XCNode*> EraseIndex(XCConstIter<XCNode *> iterator, bool is_delete = true);

    /// for drive load
    virtual void AppendExpr(XCExpr *expr, XCNode *dla_ctx);
    virtual void AppendExprs(XCVector<XCExpr *> &exprs, XCNode *dla_ctx);
    virtual void RemoveExpr(XCExpr *expr, XCNode *dla_ctx, bool is_delete = true);
    virtual void RemoveExprs(XCNode *dla_ctx, bool is_delete = true);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCstForeachExpr

/**
 * @brief expression for delay, event, repeat control.\n
 * delay control: # <expr> \n
 * event control: @ ... \n
 * repeat control: repeat <expr> @ ... \n
 * cycle delay: ## <expr>
 */
class XCControlExpr : public XCExpr {
 protected:
    virtual ~XCControlExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCControlExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsControlExpr() const override;

    virtual bool IsCycleDelay() const;
    virtual void SetIsCycleDelay();

    /// get delay control expression, e.g. # <expr>, return expr
    virtual XCExpr *GetDelayControl() const;
    /// get repeat expression, e.g. repeat <expr> @ ..., return expr
    virtual XCExpr *GetRepeatEvent() const;

    /// return a list of event expressions, e.g. @(<expr1>,<expr2>,<expr3>..), return {<expr1>,<expr2>,<expr3>..}
    virtual const XCList<XCExpr *> &GetEventControls();
    void ResetEventControls(bool is_delete = true);
    virtual void AppendControl(XCExpr *ctrl);
    virtual XCConstIter<XCExpr *> EventControlBegin() const;
    virtual XCConstIter<XCExpr *> EventControlEnd() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCControlExpr

/// event expression
class XCEventExpr : public XCExpr {
 protected:
    virtual ~XCEventExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCEventExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsEventExpr() const override;

    const STRING::StrID &GetName() const override;
    /// kTK_EVENT
    token_type GetTypeToken() override;
    token_type GetEdge() const override;
    XCExpr *GetExpr() const override;

    /// get the level condition under which the edge is tested.
    XCExpr *GetIffCond() const;
    virtual void SetIffCond(XCExpr *iff_cond);
    virtual void SetEdge(token_type edge);

    /// maybe kTK_EDGE_01, kTK_EDGE_10
    virtual token_type GetEdgeSpecifier() const;
    virtual void SetEdgeSpecifier(token_type edge_specifier);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCEventExpr

/**
 * class for verilog built-in methods.
 * e.g. arr.sum is represented by "AggrSel(prefix = ..., target = BuiltInMethodName(method_type = kTK_METHOD_SUM)"
 */
class XCBuiltInMethodName : public XCExpr {
 protected:
    virtual ~XCBuiltInMethodName() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCBuiltInMethodName *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsBuiltInMethodName() const override;

    const STRING::StrID &GetName() const override;
    token_type GetTypeToken() override;
    virtual token_type GetMethodType() const;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCBuiltInMethodName

/// user defined function call
class XCFunctionCall : public XCExpr {
 protected:
    virtual ~XCFunctionCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCFunctionCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsFunctionCall() const override;

    token_type GetTypeToken() override;
    /// return true if return type of this function call is unpacked.
    bool IsUnpacked() override;
    unsigned UnpackedDimCount() override;

    /// get function declaration of this function call.
    virtual XCFunc *GetFunction() const;
    virtual void SetFunction(XCFunc *function, bool update_reflist = true);

    /// get function type of this node, maybe kTK_METHOD_xxx
    virtual token_type GetFunctionType() const;
    virtual void SetFunctionType(token_type type);

    /// iterator for function arguments
    virtual XCVecIter<XCExpr *> BeginArg();
    virtual XCVecIter<XCExpr *> EndArg();
    virtual XCVecConstIter<XCExpr *> BeginArg() const;
    virtual XCVecConstIter<XCExpr *> EndArg() const;
    virtual XCVecIter<XCExpr *> InsertArg(XCVecConstIter<XCExpr *> position, XCExpr *arg);

    /// Append an argument
    virtual void AppendArg(XCExpr *arg);
    /// Append arguments
    virtual void AppendArgs(XCVector<XCExpr *> &args);
    virtual void RemoveArg(XCExpr *arg, bool is_delete = true);
    virtual void RemoveArgs(bool is_delete = true);
    /// return a vector contains all arguments.
    virtual const XCVector<XCExpr *> &GetArgs();

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const override;
    const XCNode *f_4ad9e862() const override;
};  // class XCFunctionCall

/// system function call
class XCSysFunctionCall : public XCExpr {
 protected:
    virtual ~XCSysFunctionCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCSysFunctionCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSysFunctionCall() const override;

    /// get return value type of this system function call, e.g. $size => kTK_INT
    token_type GetTypeToken() override;
    /// return true if return type of this function call is unpacked.
    bool IsUnpacked() override;
    /// get unpacked dimension count of function return type.
    unsigned UnpackedDimCount() override;

    virtual STRING::StrID GetFuncName() const;
    virtual void SetFuncName(const STRING::StrID &func_name);
    /// get function type of this node, maybe kTK_SYS_CALL_xxx, e.g. $size => kTK_SYS_CALL_SIZE
    virtual token_type GetFunctionType();
    virtual void SetFunctionType(token_type type);

    virtual void SetFuncExplicitType(XCType *explicit_type, bool delete_old = true);
    virtual XCType *GetFuncExplicitType();

    virtual void AppendArg(XCExpr *arg);
    virtual void AppendArgs(XCVector<XCExpr *> &args);
    virtual void RemoveArgs(bool is_delete = true);
    virtual const XCVector<XCExpr *> &GetArgs();

    virtual XCVecIter<XCExpr *> BeginArg();
    virtual XCVecIter<XCExpr *> EndArg();
    virtual XCVecConstIter<XCExpr *> BeginArg() const;
    virtual XCVecConstIter<XCExpr *> EndArg() const;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSysFunctionCall

/// usr function call
class XCSeqPropCall : public XCExpr {
 protected:
    virtual ~XCSeqPropCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSeqPropCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSeqPropCall() const override;

    /// Get/Set the target function
    virtual XCSeqProp *GetSeqProp() const;
    virtual void SetSeqProp(XCSeqProp *seqprop, bool update_reflist = true);

    virtual void AppendArg(XCExpr *arg, XCNode *dla_ctx = nullptr);
    virtual void AppendArgs(XCVector<XCExpr *> &args, XCNode *dla_ctx = nullptr);
    virtual void RemoveArgs(XCNode *dla_ctx = nullptr, bool is_delete = true);
    virtual const XCVector<XCExpr *> &GetArgs() const;

    virtual XCVecIter<XCExpr *> BeginArg();
    virtual XCVecIter<XCExpr *> EndArg();
    virtual XCVecConstIter<XCExpr *> BeginArg() const;
    virtual XCVecConstIter<XCExpr *> EndArg() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSeqPropCall

/// expression in the form a[i], or a[i1]...[iN]
class XCIndexedExpr : public XCExpr {
 protected:
    virtual ~XCIndexedExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCIndexedExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsIndexedExpr() const override;

    token_type GetTypeToken() override;
    unsigned UnpackedDimCount() override;

    const STRING::StrID &GetName() const override;

    /// get prefix part of index expr, e.g. a[0][1], prefix is a.
    XCExpr *GetPrefix() const override;
    virtual void SetPrefix(XCExpr *prefix);

    bool ContainsVirtualInterfaces() const override;

    /// get index part of index expr, e.g. a[0][1], indexes are [0], [1]
    virtual const XCList<XCExpr *> &GetIndexes();
    void SetIndexes(const XCList<XCExpr *> &indexes);
    void AppendIndex(XCExpr *index);
    /// pop back index list, if is_delelte is true, delete the popped node.
    virtual void PopBackIndex(bool is_delete = true);

    virtual XCIter<XCExpr *> BeginIndex();
    virtual XCIter<XCExpr *> EndIndex();
    virtual XCConstIter<XCExpr *> BeginIndex() const;
    virtual XCConstIter<XCExpr *> EndIndex() const;

    /// collect packed parts of this index expression.
    /// e.g. bit [4] arr[2][3];  for expr: arr[0][1][2], pack_idxes is {[2]}
    virtual void GetPackedIndexes(XCVector<XCExpr *> &pack_idxes);
    /// collect unpacked parts of this index expression.
    /// e.g. bit [4] arr[2][3];  for expr: arr[0][1][2], unpk_idxes is {[0], [1]}
    virtual void GetUnpackedIndexes(XCVector<XCExpr *> &unpk_idxes);


    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    virtual const std::bitset<idxexpr_uflag_size> &f_bbf1daf2() const;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCIndexedExpr

/// keyword expression, including this, super, $root, $unit, etc.
class XCKeywordExpr : public XCExpr {
 protected:
    virtual ~XCKeywordExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCKeywordExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsKeywordExpr() const override;

    virtual void SetKeyword(token_type tt);
    virtual token_type GetKeyword() const;

    virtual void SetScope(XCScope *scope, bool update_reflist = true);
    /// get the scope this keyword refers to.
    /// e.g. class A { constraint {this.xxx ...} }, the scope of keyword 'this' is XCClass A.
    virtual XCScope *GetScope() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCModule *f_b977286c() const override;
    const XCNode *f_4ad9e862() const override;
};  // class XCKeywordExpr

/// see LRM 11.11, (a:b:c) represent (minimum, typical, maximum)
class XCMinTypMaxExpr : public XCExpr {
 protected:
    virtual ~XCMinTypMaxExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    XCMinTypMaxExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    bool IsMinTypMaxExpr() const override;

    /// any one of the three expressions contains x/z, return true
    bool HasXZ() override;
    /// get type token of typical exprssion.
    token_type GetTypeToken() override;
    /// return true if typical expression is unpacked.
    bool IsUnpacked() override;
    /// get unpacked dimension counts of typical expression.
    unsigned UnpackedDimCount() override;

    /// get minimum expression
    virtual XCExpr *GetMinExpr();
    virtual void SetMinExpr(XCExpr *min);

    /// get typical expression
    virtual XCExpr *GetTypExpr();
    virtual void SetTypExpr(XCExpr *typ);

    /// get maximum expression
    virtual XCExpr *GetMaxExpr();
    virtual void SetMaxExpr(XCExpr *max);

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCMinTypMaxExpr

/**
 *@brief It models the port of module/interface/primitive/program/task/function.
 *
 * Port represents a connection point. It may have name, but it resides in a
 * separate *port name space*. See "IEEE1800, 3.13".
 * Also, it has low connection that is internally visible inside module/task.
 *
 * For task/funciton port, the low connection can be only simple name expression
 * and the port name is same as the low connection name.
 *
 * For moudle port, the low connection can be concat expression, bit-select,
 * part-select as well as simple name expression. See "IEEE1800, 23.2.1".
 *
 * 1. Even ANSI module port may have the form ".p({a, b})". See the example in
 * "IEEE1800, 23.2.2.2, module mymod(ouput .P1(r[3:0]), output .P2(r[7:4]));"
 *
 * 2. Non-ANSI module port may have mixed direction. See the example
 * "IEEE1800, 23.2.2.1, module mixed_direction(.p({a,e})); input a; output e"
 *
 */
class XCPort : public XCExpr {
 public:
    enum direction_t { kNONE, kINPUT, kOUTPUT, kINOUT, kREF };

 protected:
    virtual ~XCPort() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int level) const override;
    virtual void DumpInContext(std::ostream &os, int level, unsigned context, bool not_skip_dir = true) const;
    static unsigned ExtractDumpDeclContext(unsigned flag);
    static unsigned ConstructDumpDeclFlag(unsigned ctx);
    virtual bool IsDumpingImplicitAnsiForm(
        unsigned context) const;  // test if dumping ansi form "input p [= default value]"
    XCPort *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsPort() const override;
    bool IsExportPort() const;
    bool IsImportPort() const;

    token_type GetTypeToken() override;
    /// return true if low connection of this port is unpacked.
    bool IsUnpacked() override;
    /// get unpacked dimension count of low connection.
    unsigned UnpackedDimCount() override;

    STRING::StrID GetVerilogIdentifier() const override;

    /// port's name
    const STRING::StrID &GetName() const override;
    virtual void SetName(const STRING::StrID &name);

    /// get port's low connection
    virtual XCExpr *GetLowConn() const;
    /// set port's low connection
    virtual void SetLowConn(XCExpr *low_conn);

    /// set port's direction
    virtual void SetDir(token_type dir);
    /// get port's direction, kTK_OUTPUT, kTK_INOUT, kTK_INPUT, kTK_REF
    virtual token_type GetDir() const;

    /// port's original direction
    virtual void SetOrigDir(token_type dir);
    virtual token_type GetOrigDir() const;

    /// default value
    virtual XCExpr *GetDefaultValue() const;
    virtual void SetDefaultValue(XCExpr *def_val);

    /**
     * return true: port_expression is explicitly defined with a name (Ansi & NonAnsi),  like: .p(p), .p(r), .p(),
     * concat (.p({a, b})), split port (.p1(a[3:0], .p2(a[7:4));
     *
     * return false: port_expression is defined like: (Ansi: input p) or (NonAnsi: p;)
     */
    bool IsNamedFormal() const;
    void SetNamedFormal(bool is_named_formal);

    virtual void SetAnsi(bool v);
    virtual bool GetAnsi();

    virtual void SetUpperScope(XCScope *scope);
    XCScope *GetUpperScope() const override;

    /// Get class id of port's owner.
    /// \return ID_XCMODULE, ID_XCTASK etc.
    virtual XC_CLASS_ID GetOwnerID() const;

    /// The return XCType node is not new, please do not delete explicitly.
    XCType *GetRefTargetXCType() override;
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    void SetQualifier(token_type qualifier) override;

    /// set flag which used to indicate whether it has an any edge virtual interface load.
    void SetHasAnyEdgeVILoad(bool flag = true);
    /// check whether it has an any edge virtual interface load.
    ///\return return true if has.
    bool HasAnyEdgeVILoad() const;
    /// set flag which used to indicate whether it has a posedge edge virtual interface load.
    void SetHasPosEdgeVILoad(bool flag = true);
    /// check whether it has a posedge edge virtual interface load.
    bool HasPosEdgeVILoad() const;
    /// set flag which used to indicate whether it has a negedge edge virtual interface load.
    void SetHasNegEdgeVILoad(bool flag = true);
    /// check whether it has a negedge edge virtual interface load.
    bool HasNegEdgeVILoad() const;
    /// set flag which used to indicate whether it has a complicated edge virtual interface load.
    void SetHasComplicatedVILoad(bool flag = true);
    /// check whether it has a complicated edge virtual interface load.
    bool HasComplicatedVILoad() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCPort *f_73bd8e69(XCCopyMap& arg1) override;
    const XCHashSet<XCNode *> &f_ee982db5() const override;
    void f_1831b438(std::bitset<qualifier_size> arg1);
    std::bitset<qualifier_size> f_79af41b5();
};  // class XCPort

/// It models port connect of named/positional association.
class XCPortConnect : public XCExpr {
 protected:
    virtual ~XCPortConnect() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int level) const override;
    void DumpInContext(std::ostream &os, int level) const;
    XCPortConnect *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    ///\return true
    bool IsPortConnect() const override;

    /// Get the connected port
    virtual XCPort *GetPort() const;

    /// set high connection of current node.
    virtual void SetHighConn(XCExpr *high_conn);
    /// get high connection of current node.
    virtual XCExpr *GetHighConn() const;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    virtual const std::bitset<portconn_uflag_size> &f_bbf1daf2() const;
};  // class XCPortConnect

/// expression like [i : j], [], [$]...
class XCRange : public XCExpr {
 public:
    //    enum PART_SELECT_TYPE : unsigned { kPLAIN, kPARTSELECT_UP, kPARTSELECT_DOWN, kUNDEF };

 protected:
    virtual ~XCRange() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    /// it is meaningless to get width/sign for range expression, just return range width here.
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCRange *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsRange() const override;

    /// return true if part select type is kTK_PARTSELECT_UP or lsb_of_range > msb_of_range.
    virtual bool IsIncreasingRange() const;
    /// return true if range like []
    virtual bool IsUnsizedRange() const;
    /// returns true for [int] or [*]
    virtual bool IsAssociativeRange() const;
    /// returns true if it is [$]
    virtual bool IsQueueRange() const;
    /// return true if it is [*]
    virtual bool HasAsterisk() const;
    /// Not only for $ in range, ex. queue[4:$-1], queue[4:var]
    virtual bool IsDollarRange() const;
    /// return ture if both left and right expressions are defined and range width is 1.
    /// used to distinguish the array[4:4] and array[4]
    virtual bool IsOneRange() const;

    /// get left side expression of this range expr. e.g. [i:j] return i
    virtual XCExpr *GetLeft() const;
    /// set left side expression of this node as left, delete the old one if delete_old is true.
    virtual void SetLeft(XCExpr *left, bool delete_old = true);

    /// get right side expression of this range expr. e.g. [i:j] return j
    virtual XCExpr *GetRight() const;
    /// set right side expression of this node as right, delete the old one if delete_old is true.
    virtual void SetRight(XCExpr *right, bool delete_old = true);

    /// get part select type, ":" => kTK_UNDEF, "+:" => kTK_PARTSELECT_UP, "-:" => kTK_PARTSELECT_DOWN
    virtual token_type GetPartSelectType() const;
    /// set part select type for current node, can be kTK_UNDEF, kTK_PARTSELECT_UP, kTK_PARTSELECT_DOWN
    virtual void SetPartSelectType(token_type flag);

    /// return true if this range is unpacked dimension
    bool IsUnpacked() override;
    /// set flag value which indicates whether it is unpacked dimension.
    virtual void SetIsUnpacked(bool flag);

    /// get range width of current range expression.
    virtual long GetRangeWidth() const;
    /// get msb of current node, in most cases it is the left side.
    virtual long GetMsbOfRange(XCResolveTable *resolve_table = nullptr) const;
    /// get lsb of current node, in most cases it is the right side.
    virtual long GetLsbOfRange(XCResolveTable *resolve_table = nullptr) const;

    /// return true if both left and right sides are constant.
    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCRange

class XCRefExpr : public XCExpr {
 protected:
    virtual ~XCRefExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCRefExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsRefExpr() const override;

    /// get type token of its target.
    token_type GetTypeToken() override;
    /// return true if target expression is unpacked.
    bool IsUnpacked() override;
    /// get unpacked dimension count of its target.
    unsigned UnpackedDimCount() override;

    const STRING::StrID &GetName() const override;
    virtual const STRING::StrID &GetOrigName() const;
    virtual void SetName(STRING::StrID name);

    /// get variable which this expr referenced.
    XCNode *GetTarget() const override;
    void SetTarget(XCNode * new_tgt, bool update_reflist = true);      // no delete_old arg for this api for safety
    /// The return XCType node is not new, please do not delete explicitly.
    XCType *GetRefTargetXCType() override;

    bool ContainsVirtualInterfaces() const override;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCRefExpr

/// see LRM 18.5.10, solve...before...
class XCSolveBefore : public XCExpr {
 protected:
    virtual ~XCSolveBefore() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSolveBefore *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsSolveBefore() const override;

    /// get solve expressions, e.g. solve a,b before c,d, solve list is {a,b}
    const XCList<XCExpr *> &GetSolveList();
    /// get before expressions, e.g. solve a,b before c,d, before list is {c,d}
    const XCList<XCExpr *> &GetBeforeList();

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSolveBefore

/// e.g. bit A_bus;   type(A_bus)
class XCTypeOperator : public XCExpr {
 protected:
    virtual ~XCTypeOperator() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTypeOperator *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsTypeOperator() const override;

    token_type GetTypeToken() override;

    virtual XCExpr *GetArg();

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCTypeOperator

/**
 * @brief case operator
 *
 * e.g.
 * case (idx)        => case condition
 * 1'b0: 0;          => case item
 * 1'b1: 1 * 0;      => case item
 * default: 1'bx;    => case item
 * endcase
 */
class XCCaseOperator : public XCExpr {
 protected:
    virtual ~XCCaseOperator() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCaseOperator *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsCaseOperator() const override;

    /// get condition expression of this case operator, e.g. case(cond)... => return cond.
    virtual XCExpr *GetCondition();
    /// set condition expression of this case operator.
    virtual void SetCondition(XCExpr *condition);

    /// return a list contains case items of this node.
    virtual const XCList<XCCaseOperatorItem *> &GetCaseItems();
    virtual void AppendCaseItem(XCCaseOperatorItem *case_item);

    virtual XCIter<XCCaseOperatorItem *> BeginCaseItem();
    virtual XCIter<XCCaseOperatorItem *> EndCaseItem();
    virtual XCConstIter<XCCaseOperatorItem *> BeginCaseItem() const;
    virtual XCConstIter<XCCaseOperatorItem *> EndCaseItem() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceCaseItem(XCCaseOperatorItem *o, XCCaseOperatorItem *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCaseOperator

/// concat expression {elem1, ..., elemN}
class XCConcat : public XCExpr {
 public:
    using XCExpr::XCExpr;

 protected:
    virtual ~XCConcat() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCConcat *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsConcat() const override;

    token_type GetTypeToken() override;
    // it will report "Error: illegal concatenation of unpacked value" for unpacked concat
    //    unsigned UnpackedDimCount() override {
    //        return 0;
    //    }

    /**
     * @brief check if valid unpacked array contact assignment.
     * @param lval  left side of a unpacked array contact assignment, e.g. lval = {elem1, elem2}
     * @return true if this concat node is an valid right side of a unpacked array contact assignment.
     */
    virtual bool CheckUnpackedArrayConcat(XCExpr *lval) const;

    /// return a list contains elements of this contact node.
    virtual const XCList<XCExpr *> &GetElements();
    /// set elements for this contact node.
    virtual void SetElements(const XCList<XCExpr *> &elements);
    /// Append one element into this concat expression
    virtual void AppendElement(XCExpr *e);
    /// Remove one element, node_dl means driveload context
    virtual XCConstIter<XCExpr *> RemoveElement(XCConstIter<XCExpr *> pos, bool delete_old = true,
                                                XCNode *node_dl = nullptr);

    virtual XCIter<XCExpr *> BeginElement();
    virtual XCIter<XCExpr *> EndElement();
    virtual XCConstIter<XCExpr *> BeginElement() const;
    virtual XCConstIter<XCExpr *> EndElement() const;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCConcat

/**
 * event expression
 * paired expression in assignment pattern, such as (key : value)
 * assignment pattern: single and multi
 * streaming concat
 * cond predicate
 * $
 *
 * assignment pattern '{elem1, ..., elemN}
 */
class XCAssignmentPattern : public XCConcat {
 protected:
    virtual ~XCAssignmentPattern() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCAssignmentPattern *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsAssignmentPattern() const override;

    /// get type of this assignment pattern expression.
    virtual XCType *GetType();
    virtual void SetType(XCType *type, bool delete_old = true);

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCAssignmentPattern

/// see LRM 11.4.12.1, multi-concat expression repetition{elem1, ..., elemN}
class XCMultiConcat : public XCConcat {
 public:
    using XCConcat::XCConcat;

 protected:
    virtual ~XCMultiConcat() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCMultiConcat *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsMultiConcat() const override;

    /// get replication constant number.
    virtual XCExpr *GetRepeat() const;
    /// set replication number of this multiple concatenation node.
    virtual void SetRepeat(XCExpr *repeat);

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCMultiConcat

class XCMultiAssignmentPattern : public XCMultiConcat {
 protected:
    virtual ~XCMultiAssignmentPattern() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCMultiAssignmentPattern *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsMultiAssignmentPattern() const override;

    virtual XCType *GetType();
    virtual void SetType(XCType *type, bool delete_old = true);

    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCMultiAssignmentPattern

/// typedef struct {bit b; string s;} sa;    sa s2;    s2 = '{string:"", default:0};
/// string:"" is represent by a XCPatternKeyVal
class XCPatternKeyVal : public XCExpr {
 protected:
    virtual ~XCPatternKeyVal() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCPatternKeyVal *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    /// return true
    bool IsPatternKeyVal() const override;

    /// get key expression of this node, e.g. int:1 => return 'int'
    virtual XCExpr *GetKey();
    /// set key expression of this node.
    virtual void SetKey(XCExpr *key);
    /// get value expression of this node, e.g. int:1 => return 1
    virtual XCExpr *GetVal();
    /// set value expression of this node.
    virtual void SetVal(XCExpr *val);

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCPatternKeyVal

/// see LRM 11.4.14, e.g. { << 4 {6'b11_0101}}
class XCStreamingConcat : public XCConcat {
 protected:
    virtual ~XCStreamingConcat() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCStreamingConcat *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsStreamingConcat() const override;

    /// get streaming operator, maybe kTK_RSHIFT/kTK_LSHIFT
    virtual token_type GetOperator();
    /// set streaming operator for this node.
    virtual void SetOperator(token_type optr);

    /// get slice size
    virtual XCExpr *GetSliceSize();
    /// set slice size of this streaming concatenation
    virtual void SetSliceSize(XCExpr *expr);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCStreamingConcat

/// `new' expression
class XCConstruct : public XCExpr {
 protected:
    virtual ~XCConstruct() = default;

 public:
    XCConstruct *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsConstruct() const override;

    /// set flag value which indicates if the node is shallow copy as v
    virtual void SetShallowCopy(bool v);
    /**
     * @brief return true if this new expression is shallow copy.\n
     * e.g.  \n
     * Packet p1; \n
     * Packet p2;  \n
     * p1 = new;  \n
     * p2 = new p1; => this is a shallow copy.
     */
    virtual const bool IsShallowCopy() const;

    virtual void AppendArg(XCExpr *arg);
    virtual void AppendArgs(XCVector<XCExpr *> &args);
    virtual void RemoveArgs(bool is_delete = true);
    virtual void RemoveArg(XCExpr *arg, bool is_delete = true);
    virtual const XCVector<XCExpr *> &GetArgs();

    virtual XCVecIter<XCExpr *> BeginArg();
    virtual XCVecIter<XCExpr *> EndArg();
    virtual XCVecConstIter<XCExpr *> BeginArg() const;
    virtual XCVecConstIter<XCExpr *> EndArg() const;
    virtual XCVecIter<XCExpr *> InsertArg(XCVecConstIter<XCExpr *> position, XCExpr *arg);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCConstruct

/// class object new expression
class XCClassObjectNew : public XCConstruct {
 protected:
    virtual ~XCClassObjectNew() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCClassObjectNew *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsClassObjectNew() const override;

    /// kTK_CLASS
    token_type GetTypeToken() override;

    /// set object class of this new expresssion.
    virtual void SetObjClass(XCClass *obj_cls, bool update_reflist = true);
    /// get object class of this new expression.
    virtual XCClass *GetObjClass() const;

    virtual void SetClassConstructFlag(bool flag);
    virtual bool GetClassConstructFlag() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCClassObjectNew

/// dynamic array new expression, new [size]
class XCDynamicArrayNew : public XCConstruct {
 protected:
    virtual ~XCDynamicArrayNew() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCDynamicArrayNew *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    /// return true
    bool IsDynamicArrayNew() const override;

    /// get size of this dynamic array new node, e.g. new [size] => return size
    virtual XCExpr *GetSize() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDynamicArrayNew

/// cover group new expression
class XCCoverGroupNew : public XCConstruct {
 protected:
    virtual ~XCCoverGroupNew() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCoverGroupNew *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCoverGroupNew() const override;

    token_type GetTypeToken() override;

    virtual XCCoverGroup *GetObjCovergroup();
    virtual void SetObjCovergroup(XCCoverGroup *obj_cg_);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCCoverGroupNew

/// literal expression
class XCLiteral : public XCExpr {
 protected:
    virtual ~XCLiteral() = default;

 public:
    void Accept(XCVisitor &visitor) override;
    XCLiteral *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsLiteral() const override;

    virtual int GetIntValue() const;
    virtual double GetRealValue() const;
    virtual XCString GetString() const;

    /// return true
    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    // virtual XCLiteral *Adjust(long target_width_sign) = 0;
    XCLiteral *ConstVal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCLiteral

/// Simple decimal number, such as 123.
class XCIntVal : public XCLiteral {
 protected:
    virtual ~XCIntVal() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCIntVal *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsIntVal() const override;

    /// kTK_INT
    token_type GetTypeToken() override;

    /// get decimal number
    int GetIntValue() const override;
    /// cast int value into double and return
    double GetRealValue() const override;
    XCString GetString() const override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCIntVal

/// real literal
class XCRealVal : public XCLiteral {
 protected:
    virtual ~XCRealVal() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCRealVal *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsRealVal() const override;

    /// kTK_REAL
    token_type GetTypeToken() override;

    /// return a nearest int by round-off
    int GetIntValue() const override;
    /// get real value
    double GetRealValue() const override;

    /// return a XCBuiltinType which type is kTK_REAL and kTK_SIGNED.
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCRealVal

/// time literal
class XCTimeLiteral : public XCLiteral {
 protected:
    virtual ~XCTimeLiteral() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTimeLiteral *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return ture.
    bool IsTimeLiteral() const override;
    /// return true if is "step"
    bool IsStep() const;

    /// kTK_TIME
    token_type GetTypeToken() override;

    XCString GetString() const override;

    /// return a real value by scaling this time literal to time unit 'timeunit'
    virtual XCRealVal *Evaluate(frontend::xcdb::XCString timeunit);

    /// return a XCBuiltinType which type is kTK_REALTIME and kTK_SIGNED.
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCTimeLiteral

/// sized/unsized based integral literal, such as 'b1010, 4'b1010, 'ha4, etc.
class XCRadixVal : public XCLiteral {
 protected:
    virtual ~XCRadixVal() = default;

 public:
    // UNSIZED_BIT : '1  'z
    // UNSIZED_NUM : 'bxz10
    // SIZED       :  5'b11010
    enum RADIX_VAL_SIZE_TYPE { SIZED = 0, UNSIZED_BIT, UNSIZED_NUM };

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCRadixVal *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsRadixVal() const override;

    bool HasXZ() override;
    /// if has x/z return kTK_LOGIC otherwise return kTK_BIT
    token_type GetTypeToken() override;

    /// set this expression sized type as v.
    virtual void SetSizedType(RADIX_VAL_SIZE_TYPE v);
    /// return true if sized type is SIZED.
    virtual bool IsSized() const;
    /// get sized type of this expression.
    virtual RADIX_VAL_SIZE_TYPE GetSizedType();

    /// set signedness as v.
    virtual void SetSigned(bool v);
    /// return true if this value is signed.
    virtual bool IsSigned() const;

    int GetIntValue() const override;
    XCString GetString() const override;
    virtual long GetLongValue() const;
    /// get string of this radix value.
    virtual XCString GetRadixAsString() const;
    /// \brief get scalar value at given address.
    /// \return if the address is out of range, the return value is undefined.
    virtual scalar4_t GetScalar(unsigned i) const;
    /// get number of scalars
    virtual unsigned GetScalarCount() const;
    /// set scalar value at given address
    virtual void SetScalar(unsigned i, scalar4_t v);

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCRadixVal

/// string literal
class XCStringVal : public XCLiteral {
 protected:
    virtual ~XCStringVal() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCStringVal *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsStringVal() const override;
    /// kTK_STRING
    token_type GetTypeToken() override;

    XCString GetString() const override;
    /// set string value of this expression as val.
    virtual void SetValue(const XCString &val);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCStringVal

/// binary expression
class XCBinary : public XCExpr {
 public:
    enum BINARY_OP : unsigned { kADD };

 protected:
    virtual ~XCBinary() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCBinary *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsBinary() const override;

    token_type GetTypeToken() override;
    /// only for inside operator, return true if its left side expression is unpacked.
    bool IsUnpacked() override;
    /// only for inside operator, get unpacked dimension count of its left side expression.
    unsigned UnpackedDimCount() override;

    /// Get binary operator, e.g. a + b operator is kTK_PLUS
    virtual token_type GetOperator() const;

    /// set left hand expression as left, delete the old one if delete_old is true.
    virtual void SetLeft(XCExpr *left, unsigned delete_old = true);
    /// get left part of this expr, e.g. a + b => left is a
    virtual XCExpr *GetLeft() const;

    /// set right hand expression as right, delete the old one if delete_old is true.
    virtual void SetRight(XCExpr *right, unsigned delete_old = true);
    /// get right part of this expr, e.g. a + b => right is b
    virtual XCExpr *GetRight() const;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCBinary

/// unary expression
class XCUnary : public XCExpr {
 public:
    enum UNARY_OP : unsigned { kNONE };

 protected:
    virtual ~XCUnary() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCUnary *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsUnary() const override;

    token_type GetTypeToken() override;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    /// get unary operator
    token_type GetOperator() const;

    /// get unary operand
    XCExpr *GetArg() const;
    /// set unary operand
    virtual void SetArg(XCExpr *arg);

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCUnary

/// clocked sequence expression
class XCClockedSequence : public XCUnary {
 public:
    enum ClockedSequence_OP : unsigned { kNONE };

 protected:
    virtual ~XCClockedSequence() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCClockedSequence *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsClockedSequence() const override;

    /// Get the event expression
    virtual XCExpr *GetEventExpression() const;
    void SetArg(XCExpr *arg) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCClockedSequence

/// a XCSequenceConcat implements the expression " <sequence> ##(num_or_range) <sequence>
class XCSequenceConcat : public XCBinary {
 public:
    enum SEQUENCECONCAT_OP : unsigned { kADD };

 protected:
    virtual ~XCSequenceConcat() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSequenceConcat *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsSequenceConcat() const override;

    /// set cycles delay expression
    void SetCycleDelayRange(XCExpr *cycle_delay_range);
    /// get cycles expression defined between left-end and right-start.
    virtual XCExpr *GetCycleDelayRange() const;

    void SetLeft(XCExpr *left, unsigned delete_old = true) override;
    void SetRight(XCExpr *right, unsigned delete_old = true) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSequenceConcat

/// assign in sequence expression
class XCSequenceExpr : public XCUnary {
 protected:
    virtual ~XCSequenceExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSequenceExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSequenceExpr() const override;

    /// Get the event expression
    virtual const XCList<XCStmt *> &GetStmts();
    virtual void SetStatements(const XCList<XCStmt *> &stmts);
    virtual void InsertStmt(XCStmt *stmt);
    virtual void ResetStmts(bool is_delete = true);

    void SetArg(XCExpr *arg) override;

    virtual void SetUpperScope(XCScope *scope);
    XCScope *GetUpperScope() const override;

 public:
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSequenceExpr

/// ternary expression, i.e., conditional expression "?:"
class XCTernary : public XCExpr {
 protected:
    virtual ~XCTernary() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCTernary *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsTernary() const override;

    token_type GetTypeToken() override;
    bool IsUnpacked() override;
    /// return the maximum unpacked dimension number between then and else expression.
    unsigned UnpackedDimCount() override;

    /// get condition expression
    virtual XCExpr *GetIfExpr() const;
    /// set condition expression
    virtual void SetIfExpr(XCExpr *e);

    /// get then-part expression
    virtual XCExpr *GetThenExpr() const;
    /// set then-part expression
    virtual void SetThenExpr(XCExpr *e);

    /// get else-part expression
    virtual XCExpr *GetElseExpr() const;
    /// set else-part expression
    virtual void SetElseExpr(XCExpr *e);

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCTernary

/// conditional expression used as constraint
class XCCstCondExpr : public XCTernary {
 protected:
    virtual ~XCCstCondExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Dump(std::ostream &os, int lv) const override;
    XCCstCondExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsCstCondExpr() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCCstCondExpr

/// see LRM 18.5.4, dist constraint expression, e.g. x dist {100 := 1, 200 := 2, 300 := 5}
class XCDistExpr : public XCUnary {
 protected:
    virtual ~XCDistExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDistExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsDistExpr() const override;

    /// get dist list, e.g. x dist {100 := 1, 200 := 2, 300 := 5}, return {100 := 1, 200 := 2, 300 := 5}
    virtual const XCList<XCExpr *> &GetDistList();

    virtual void AppendExpr(XCExpr *expr, XCNode *dla_ctx);
    virtual void AppendExprs(XCVector<XCExpr *> &exprs, XCNode *dla_ctx);
    virtual void RemoveExpr(XCExpr *expr, XCNode *dla_ctx, bool is_delete = true);
    virtual void RemoveExprs(XCNode *dla_ctx, bool is_delete = true);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDistExpr

/**
 *  "<function_call> with (<expression>)"
 *  "<function_call> with <constraint_block>"
 *  "<expression>    with [ <array_range_expression>]"
 */
class XCWith : public XCExpr {
 protected:
    virtual ~XCWith() = default;

 public:
    XC_CLASS_ID GetClassId() const override = 0;
    const char *GetXCClassName() const override = 0;
    // void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;

 public:
    /// return true
    bool IsWith() const override;

    /// get left side expression of current with expression.
    virtual XCExpr *GetLeft() const;
    /// set left side expression
    virtual void SetLeft(XCExpr *left);

    virtual XCAnonymousScope *GetScope() const;
    virtual void SetScope(XCAnonymousScope *scope);
    XCScope *GetUpperScope() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCWith

/**
 * @brief for built-in randomize function
 * e.g. res = a.randomize() with () {};  res = std::randomize(a, b) with {}
 */
class XCInlineCstExpr : public XCWith {
 protected:
    virtual ~XCInlineCstExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCInlineCstExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsInlineCstExpr() const override;

    virtual bool IsStdRandomize() const;
    /// mark this expr as std randomize expression.
    virtual void SetAsStdRandomize();

    /// get arguments after with, e.g. a.randomize with (b, c) {...}; => return {b, c}
    virtual const XCList<XCExpr *> &GetWithArgs() const;
    /// get constraint expressions.
    virtual const XCList<XCExpr *> &GetCstExprs();

    /// for drive load
    virtual void AppendWithArg(XCExpr *arg);
    virtual void AppendWithArgs(XCVector<XCExpr *> &args);
    virtual void RemoveWithArg(XCExpr *arg, bool is_delete = true);
    virtual void RemoveWithArgs(bool is_delete = true);
    virtual void AppendCstExpr(XCExpr *expr);
    virtual void AppendCstExprs(XCVector<XCExpr *> &exprs);
    virtual void RemoveCstExpr(XCExpr *expr, bool is_delete = true);
    virtual void RemoveCstExprs(bool is_delete = true);

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    XCScope *GetUpperScope() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCInlineCstExpr

/**
 *  "<function_call> with (<expression>)"
 *  "<expression>    with [ <array_range_expression>]"
 */
class XCWithExpr : public XCWith {
 protected:
    virtual ~XCWithExpr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCWithExpr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true.
    bool IsWithExpr() const override;

    /// get right hand expression.
    virtual XCExpr *GetRight() const;

    long WidthSign(XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCWithExpr

/*
 * Modeling bins value i.e the values associated with a bin:
 * XCCoverBinValue implements the construct
 *
 * {<open_range_list>} [if (expression)] |
 * <trans_list> [if (expression)] |
 * default [if (expression)] |
 * default sequence [if (expression)]
 */
class XCCoverBinValue : public XCExpr {
 protected:
    virtual ~XCCoverBinValue() = default;

 public:
    virtual XC_CLASS_ID GetClassId() const = 0;
    void Accept(XCVisitor &visitor) override;

 public:
    bool IsCoverBinValue() const override;

    virtual bool IsDefaultSequence() const;

    // Accessor functions
    virtual XCExpr *GetIffExpression() const;
    virtual XCExpr *GetSelectExpr() const;
    virtual XCExpr *GetWithExpr() const;
    virtual XCExpr *GetRangeExpr() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCCoverBinValue

/**
 * @brief Modeling open range bin value \n
 * XCOpenRangeBinValue implements the construct \n
 * {<open_range_list>} [with (expression)] [if (expression)] \n
 * For example: \n
 * a : coverpoint x { \n
 *     bins mod3[] = { [0:255]} with {item % 3 == 0}; \n
 * }
 */
class XCOpenRangeBinValue : public XCCoverBinValue {
 protected:
    virtual ~XCOpenRangeBinValue() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCOpenRangeBinValue *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

 public:
    bool IsOpenRangeBinValue() const override;

    // Accessor methods
    const XCVector<XCExpr *> &GetOpenRangeList() const;
    XCExpr *GetWithExpr() const override;
    XCExpr *GetRangeExpr() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCOpenRangeBinValue

/*
   Std 1800 addition for modeling select bin value (used in cross cover):
   A XCSelectBinValue implements the construct
     <select_expr> [ iff (expression)]
*/
class XCSelectBinValue : public XCCoverBinValue {
 protected:
    virtual ~XCSelectBinValue() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSelectBinValue *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

 public:
    bool IsSelectBinValue() const override;

    // Get select expression specified in selection bin value
    XCExpr *GetSelectExpr() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSelectBinValue

/* Modeling transition bin value:
 * XCTransBinValue implements the construct
 * <trans_list> [if (expression)]
 */
class XCTransBinValue : public XCCoverBinValue {
 protected:
    virtual ~XCTransBinValue() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTransBinValue *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

 public:
    bool IsTransBinValue() const override;

    const XCVector<XCTransSet *> &GetTransList() const;
    // unsigned HasUnboundedTransition();

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCTransBinValue

/* Modeling default bin value:
 * XCDefaultBinValue implements the construct
 * <default> [iff (expression)]
 * <default sequene> [iff (expression)]
 */
class XCDefaultBinValue : public XCCoverBinValue {
 protected:
    virtual ~XCDefaultBinValue() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCDefaultBinValue *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

 public:
    bool IsDefaultBinValue() const override;

    bool IsDefaultSequence() const override;
    virtual void SetDefaultSequence(bool sequence);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDefaultBinValue

/* Modeling select condition of select bin (cover cross):
 * XCSelectCondition implements the construct
 * binsof (<bins_expression>) [intersect {<open_range_list>}]
 */
class XCSelectCondition : public XCExpr {
 protected:
    virtual ~XCSelectCondition() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSelectCondition *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSelectCondition() const override;

    virtual const XCVector<XCExpr *> &GetOpenRangeList() const;
    virtual void SetOpenRangeList(XCVector<XCExpr *> open_range_list);

    virtual XCExpr *GetBinsExpr() const;
    virtual void SetBinsExpr(XCExpr *bins_expr);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSelectCondition

/* Modeling transition range list:
 * XCTransRangeList implements the construct
 * <trans_item> |
 * <trans_item> [*  <repeat_range>] | // consecutive repeat
 * <trans_item> [-> <repeat_range>] | // goto repeat             1 => 3 [->2] => 5 1...=>3...=>3=>5
 * <trans_item> [=  <repeat_range>] | // non-consecutive repeat  1 => 3 [->2] => 5 1...=>3...=>3...=>5
 */
class XCTransRangeList : public XCExpr {
 protected:
    virtual ~XCTransRangeList() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTransRangeList *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTransRangeList() const override;

    /// Get transition item i.e range list
    virtual const XCVector<XCExpr *> &GetTransItem();
    /// Get repetition (binary operator indicates (non-)consecutive/goto repeat
    virtual XCExpr *GetRepetition() const;

    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCTransRangeList

/**
 *@brief Modeling transition set \n
 * XCTransSet implements the construct \n
 * <trans_list> { => <trans_range_lsit> } \n
 * For example: \n
 * coverpoint v_a { \n
 *     bins sa[] = (4 => 5 => 6), ([7:9], 10 => 11, 12); \n
 *     bins sb[] = (12 => 3 [->1]); \n
 *     bins allother = default sequence; \n
 * }
 */
class XCTransSet : public XCExpr {
 protected:
    virtual ~XCTransSet() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTransSet *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTransSet() const override;

    // Get "=>" token separated transition range list
    const XCVector<XCTransRangeList *> &GetTransRangeList();
    // unsigned HasUnboundedTransition();

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCTransSet

/// expression in the form a.b.c, a::b
class XCSelectedName : public XCExpr {
 protected:
    virtual ~XCSelectedName() = default;

 public:
    class FlattenMode {
     public:
        FlattenMode(const XCSelectedName *name, const XCModule *ref_module = nullptr, bool need_resolve_decl = false);
        FlattenMode(XCNode* node);
        ~FlattenMode();

     public:
        const XCSelectedName *OrigNamedNode() const;
        const XCModule *DeclContext() const;

        const XCNode *NodeAt(unsigned idx) const;
        const XCNode *FirstNode() const;
        const XCNode *LastNode() const;
        const XCVector<XCNode *> &GetNodes() const;

        int FirstInstIndex() const;
        const XCInst *FirstInst() const;
        int LastInstIndex() const;
        const XCInst *LastInst() const;

        //        bool IsRefInDeclContext() const;
        bool IsContainingInst() const;
        /// if not specified class id, module (and derived class like package etc) will be considered
        /// if specified class id, only target class id is considered
        bool IsModuleXmr(XC_CLASS_ID spec_class_id = ID_XCNODE) const;
        /// Convert node list to XCSelectedName/XCIndexedExpr
        /// Memory management:
        ///     1. prefixes: if nodes in prefixes and suffixes are created by callers, caller is responsible for freeing
        ///     them. keyword expr, index expr, sys task/func call and task/func call in the 'prefixes' container will
        ///     be copied.
        ///     2. Caller is responsible for freeing the return var of this API.
        /// Common usages:
        ///     1. ToSelectedName({a.b[i], c[j], loc), indexed expr a.b[i].c[j] will be returned
        ///     2. ToSelectedName({a,b[i], c}, loc), selected name a.b[i].c will be returned
        ///     3. ToSelectedName({a,b.c[i], d}, loc), selected name a.b.c[i].d will be returned
        /// \return New XCSelectedName or XCIndexedExpr created, memory should be handled by caller. nullptr will be
        /// returned, if prefixes are empty containers
        static XCExpr *ToSelectedName(const XCVector<XCNode *> &nodes, const xcu::sourcel::SourceL &loc);

     private:
        void *impl_ = nullptr;
    };

 public:
    // it should
    XC_CLASS_ID GetClassId() const override = 0;
    const char *GetXCClassName() const override = 0;
    void Accept(XCVisitor &visitor) override = 0;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    bool IsSelectedName() const override;

    token_type GetTypeToken() override;
    bool IsUnpacked() override;
    unsigned UnpackedDimCount() override;

    const STRING::StrID &GetName() const override;

    /// get prefix part of this expression. e.g. a.b.c, prefix is a.b.
    /// Note: since prefixExpr is a copy of original selected name prefix nodes,
    /// delete it if prefixExpr is not added to AST.
    XCExpr *GetPrefix() const override;

    bool ContainsVirtualInterfaces() const override;

    virtual void SetTarget(XCNode *target, bool delete_old = true);
    /// get target part of this expression. e.g. a.b.c, target is c
    XCNode *GetTarget() const final;

    /// maintain drive load
    virtual void PushBackNode(XCExpr *node);
    virtual void PushFrontNode(XCExpr *node);
    virtual void PopBackNode(bool is_delete = true);
    virtual void PopFrontNode(bool is_delete = true);
    virtual XCIter<XCExpr *> InsertNode(XCConstIter<XCExpr *> position, XCExpr *expr);
    virtual XCIter<XCExpr *> InsertNodes(XCConstIter<XCExpr *> position, XCConstIter<XCExpr *> first,
                                              XCConstIter<XCExpr *> last);
    virtual XCIter<XCExpr *> EraseNode(XCConstIter<XCExpr *> iterator, bool is_delete = true);
    XCExpr *GetFirstPrefix() const;
    XCExpr *GetLastPrefix() const;

    virtual void SetNodes(const XCList<XCExpr *> &nodes, bool do_del = true);
    const XCList<XCExpr *> &GetNodes() const;
    virtual XCConstIter<XCExpr *> NodeBegin() const;
    virtual XCConstIter<XCExpr *> NodeEnd() const;
    virtual XCConstRevIter<XCExpr *> NodeReverseBegin() const;
    virtual XCConstRevIter<XCExpr *> NodeReverseEnd() const;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    /// The return XCType node is not new, please do not delete explicitly.
    XCType *GetRefTargetXCType() override;
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceNode(XCNode *o, XCNode *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCSelectedName

/// expression is exactly a cross-module-reference
class XCXmr : public XCSelectedName {
 protected:
    virtual ~XCXmr() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCXmr *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsXmr() const override;

    /// for domain compile using
    virtual unsigned IsDCDummyXmr(void) const;
    virtual void SetDCDummyXmr(unsigned flag);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCXmr

/// select class's property or enum/struct/union's member
class XCAggrSel : public XCSelectedName {
 protected:
    virtual ~XCAggrSel() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCAggrSel *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsAggrSel() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCAggrSel

/// expression in the form a::b
class XCScopeName : public XCSelectedName {
 protected:
    virtual ~XCScopeName() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCScopeName *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsScopeName() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCScopeName

/// XCCoverBin in XCCoverSpec
class XCCoverBin : public XCExpr {
 protected:
    virtual ~XCCoverBin() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCoverBin *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCoverBin() const override;
    virtual bool IsCoverPointBin() const;
    virtual bool IsCoverCrossBin() const;
    virtual bool IsDefaultBin();
    virtual bool IsDefaultSequenceBin() const;

    const STRING::StrID &GetName() const override;
    // Return kTK_WILDCARD token if specified in declaration
    virtual token_type GetWildcard() const;
    // Return bins keyword (kTK_BINS, kTK_IGNORE_BINS, kTK_ILLEGAL_BINS)
    virtual token_type GetBinsKeyword() const;

    virtual XCRange *GetRange() const;
    virtual void SetRange(XCRange *bin_range);

    virtual unsigned SetInitialValue(XCExpr *init_bin_value, bool delete_old = true);
    virtual XCExpr *GetInitialValue() const;

    virtual token_type GetBinToken();

    virtual void SetUpperScope(XCCoverSpec *scope);
    XCScope *GetUpperScope() const override;

 public:
    unsigned ReplaceBinRange(XCRange *o, XCRange *n, unsigned delete_old = true) override;
    unsigned ReplaceBinValue(XCCoverBinValue *o, XCCoverBinValue *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCoverBin

class XCCoverOptionKeyword : public XCExpr {
 protected:
    virtual ~XCCoverOptionKeyword() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCCoverOptionKeyword *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCoverOptionKeyword() const override;

    token_type GetTypeToken() override;

    virtual void SetOptionType(token_type option_type);
    virtual bool IsOption() const;
    virtual bool IsTypeOption() const;

    virtual XCCoverOption::mem_identifier GetOptionMemId() const;
    static XCCoverOption::mem_identifier GetOptionEnumId(const std::string &name);

    XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCCoverOptionKeyword

class XCTimingCheckEvent : public XCExpr {
 protected:
    virtual ~XCTimingCheckEvent() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTimingCheckEvent *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsTimingCheckEvent() const override;

    virtual token_type GetEdge() const;
    virtual void SetEdge(token_type edge);

    /// get edge descriptor, maybe 01, 10, [zZxX][01], [01][zZxX]
    virtual STRING::StrID GetEdgeDescStr() const;
    /// set edge descriptor
    virtual void SetEdgeDescStr(STRING::StrID edge_desc_str);

    /// get terminal descriptor
    virtual XCExpr *GetTerminalDesc() const;
    /// set terminal descriptor
    virtual void SetTerminalDesc(XCExpr *terminal_desc, XCSystemTimingCheck *node);

    /// get timing check condition expression
    virtual XCExpr *GetCondition() const;
    /// set timing check condition expression
    virtual void SetCondition(XCExpr *condition, XCSystemTimingCheck *node);

    bool hasPositiveSdfLimit();
    void setPostiveSdfLimitState(bool tf);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCTimingCheckEvent

/// PATHPULSE
class XCPathPulse : public XCExpr {
 protected:
    virtual ~XCPathPulse() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCPathPulse *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsPathPulse() const override;

    /// get the reject-limit value, e.g. PATHPULSE$clk$q = (2,9) => return 2
    virtual XCExpr *GetRejectLimit() const;
    /// set the reject-limit value
    virtual void SetRejectLimit(XCExpr *reject_limit);

    /// get the error-limit value, e.g. PATHPULSE$clk$q = (2,9) => return 9
    virtual XCExpr *GetErrorLimit() const;
    /// set the error-limit value
    virtual void SetErrorLimit(XCExpr *error_limit);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCPathPulse

class XCLetCall : public XCExpr {
 protected:
    virtual ~XCLetCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCLetCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsLetCall() const override;

    /// get target let
    XCLet *GetLet() const;
    /// set target XCLet of this expression as let.
    void SetLet(XCLet *let);

    /// get let arguments
    const XCVector<XCExpr *> &GetArgs();
    void AppendArg(XCExpr *arg);
    void AppendArgs(XCVector<XCExpr *> &args);
    void RemoveArg(XCExpr *arg, bool is_delete = true);
    void RemoveArgs(bool is_delete = true);

    XCVecIter<XCExpr *> BeginArg();
    XCVecIter<XCExpr *> EndArg();
    XCVecConstIter<XCExpr *> BeginArg() const;
    XCVecConstIter<XCExpr *> EndArg() const;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

 public:
    unsigned ReplaceLet(XCLet *o, XCLet *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCLetCall

namespace experimental {

/// This class models aggregate select, XMR, and scoped names.
/// e.g. "a.b.c" given "a" is a class object.
/// e.g. "s1.s2.sig" given "s1" and "s2" are scopes and "sig" is a BaseSig.
class XCSelectedNameV2 : public XCExpr {
 public:
    class NodeIterator final {
        friend XCSelectedNameV2;

     public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = XCExpr *;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type *;
        using reference = value_type &;

        using self_type = NodeIterator;

     private:
        NodeIterator() = default;
        explicit NodeIterator(XCSelectedNameV2 *start);

     public:
        self_type &operator++() {
            st_.pop();
            return *this;
        }
        self_type operator++(int) {
            self_type ans = *this;
            operator++();
            return ans;
        }

        bool operator==(const self_type &other) const {
            return st_ == other.st_;
        }
        bool operator!=(const self_type &other) const {
            return !operator==(other);
        }

        reference operator*() {
            return st_.top();
        }
        pointer operator->() {
            return std::addressof(operator*());
        }

     private:
        static self_type MakeEnd() {
            return self_type{};
        }
        bool ReachEnd() const {
            return st_.empty();
        }

     private:
        std::stack<XCExpr *, std::vector<XCExpr *>> st_;
    };

    class NodeReverseIterator final {
        friend XCSelectedNameV2;

     public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = XCExpr *;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type *;
        using reference = value_type &;

        using self_type = NodeReverseIterator;

     private:
        NodeReverseIterator() = default;
        explicit NodeReverseIterator(XCSelectedNameV2 *start);

     public:
        self_type &operator++();
        self_type operator++(int) {
            self_type ans = *this;
            operator++();
            return ans;
        }

        bool operator==(const self_type &other) const {
            return curr_ == other.curr_;
        }
        bool operator!=(const self_type &other) const {
            return !operator==(other);
        }

        /// \note The return value.
        reference operator*();
        pointer operator->() {
            return std::addressof(operator*());
        }

     private:
        static self_type MakeEnd() {
            self_type ans;
            ans.SetEnd();
            return ans;
        }
        void SetEnd() {
            prev_ = curr_ = nullptr;
        }
        bool ReachEnd() const {
            return !prev_ && !curr_;
        }

     private:
        XCExpr *prev_{nullptr};
        XCExpr *curr_{nullptr};
    };

    class FlattenMode {
        class FlattenModeImpl;

     public:
        FlattenMode(const XCNode *node, const XCModule *ref_module = nullptr, bool need_resolve_decl = false);
        FlattenMode(const FlattenMode &other) = delete;
        FlattenMode(FlattenMode &&other) = default;
        FlattenMode &operator=(FlattenMode other) {
            std::swap(impl_, other.impl_);
            return *this;
        }

        ~FlattenMode();

     public:
        const XCNode *OrigNamedNode() const;
        const XCModule *DeclContext() const;

        const XCNode *NodeAt(unsigned idx) const;
        const XCNode *FirstNode() const;
        const XCNode *LastNode() const;
        const XCVector<XCNode *> &GetNodes() const;
        unsigned NumNodes() const;
        XCVecConstIter<XCNode *> begin() const;
        XCVecConstIter<XCNode *> end() const;

        int FirstInstIndex() const;
        const XCInst *FirstInst() const;
        int LastInstIndex() const;
        const XCInst *LastInst() const;

        // bool IsRefInDeclContext() const;
        bool ContainsInsts() const;
        /// if not specified class id, module (and derived class like package etc) will be considered
        /// if specified class id, only target class id is considered
        bool IsModuleXmr(XC_CLASS_ID spec_class_id = ID_XCNODE) const;

     private:
        FlattenModeImpl *impl_;
    };

 protected:
    ~XCSelectedNameV2() override = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    long WidthSign(XCResolveTable *resolve_table = nullptr) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSelectedNameV2 *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSelectedNameV2() const override;
    bool IsAggrSel() const override;
    bool IsXmr() const override;
    bool IsScopeName() const override;

    token_type GetTypeToken() final;
    bool IsUnpacked() override;
    unsigned UnpackedDimCount() final;

    const STRING::StrID &GetName() const final;

    /// get prefix part of this expression. e.g. a.b.c, prefix is a.b
    XCExpr *GetPrefix() const override;
    void SetPrefix(XCExpr *prefix, bool do_delete = true);

    /// get target part of this expression. e.g. a.b.c, target is c
    XCNode *GetTarget() const override;
    void SetTarget(XCExpr *target, bool do_delete = true);

    /// \addtogroup selname-refact-deprecated
    /// \note It's not recommended to use following APIs in new code: they are
    ///       provided for compatibility, and have semantic difference!
    ///@{
    /// \note Iterators are not invalidated.
    void PushBackNode(XCExpr *node);
    /// \note Be caution with memory of the popped node.
    void PopBackNode();
    void PushFrontNode(XCExpr *node);
    /// \note Be caution with memory of the popped node.
    void PopFrontNode();

    /// They are confusing in the new structure. For the use-pattern "Erase-and-Insert",
    /// use ReplaceExpr instead.
    // NodeIterator InsertNode(NodeIterator position, XCExpr *node);
    // NodeIterator InsertNodes(NodeIterator position, XCConstIter<XCExpr *> first, XCConstIter<XCExpr *> last);
    // NodeIterator EraseNode(NodeIterator iterator, bool is_delete = true);

    /// \note This function returns a value instead of a reference!
    XCList<XCExpr *> GetNodes() const;
    NodeIterator NodeBegin() const;
    NodeIterator NodeEnd() const;
    NodeReverseIterator NodeReverseBegin() const;
    NodeReverseIterator NodeReverseEnd() const;

    XCExpr *GetFirstPrefix() const;
    XCExpr *GetLastPrefix() const;
    ///@}

    /// get fist item of this expression, e.g. a.b.c => return a
    /// may be $unit, $root, local, module, instance, package ...
    const XCNode *GetFirstItem(bool ignore_local_keyword = false) const;
    /// get first module instance exists in this expression, return nullptr if not found.
    const XCInst *GetFirstInst() const;
    /// get last module instance exists in this expression, return nullptr if not found.
    const XCInst *GetLastInst() const;
    /// get item after the last module instance in expression, return nullptr if not found.
    const XCNode *GetItemAfterLastInst() const;
    /// get first module exists in this expression, return nullptr if not found.
    const XCModule *GetFirstModule(XC_CLASS_ID spec_class_id = ID_XCNODE) const;
    /// get last module exists in this expression, return nullptr if not found.
    const XCModule *GetLastModule(XC_CLASS_ID spec_class_id = ID_XCNODE) const;
    /// get first package exists in this expression, return nullptr if not found.
    const XCPackage *GetFirstPackage() const;
    /// get first interface exists in this expression, return nullptr if not found.
    const XCInterface *GetFirstInterface() const;

    // return true if this expression contains module instances.
    bool ContainsInsts() const;
    bool ContainsVirtualInterfaces() const override;

    bool IsModuleXMR(std::initializer_list<XC_CLASS_ID> spec_class_id = {ID_XCNODE}) const;

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    /// The return XCType node is not new, please do not delete explicitly.
    XCType *GetRefTargetXCType() override;
    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    unsigned IsDCDummyXmr() const;
    void SetDCDummyXmr(unsigned flag);

    std::string GetIdentifierSequence() const;

 public:
    // unsigned ReplaceNode(XCNode *o, XCNode *n, unsigned delete_old = true)
    // override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};

class XCScopeNameV2 : public XCSelectedNameV2 {
 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const final;
    void Accept(XCVisitor &visitor) final;
    XCScopeNameV2 *Copy(bool reset_after_copy = true, bool gen_anchor = false) final;

 public:
    /// return true
    bool IsScopeName() const final;
    /// return true
    bool IsScopeNameV2() const final;
};

class XCFunctionCallV2 : public XCExpr {
 protected:
    virtual ~XCFunctionCallV2() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    long WidthSign(XCResolveTable *resolve_table = nullptr) override;
    void Dump(std::ostream &os, int lv) const override;
    XCFunctionCallV2 *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    /// return true
    bool IsFunctionCallV2() const final;
    /// return true if full reference is scopename
    bool IsScopedCall() const;
    /// return true if full reference is xmr
    bool IsXMRCall() const;
    /// return true if full reference is AggrSel
    bool IsMemberCall() const;

    /// get prefix part of this expression. e.g. a.b.c, prefix is a.b
    XCExpr *GetPrefix() const override;
    void SetPrefix(XCExpr *prefix, bool do_delete = true);
    /// get full reference of this function call, e.g. a.b.c.func() => return a.b.c.func
    XCExpr *GetFullRef() const;
    /// set full reference of this function call.
    void SetFullRef(XCExpr *full_ref, bool do_delete = true);

    bool ContainsVirtualInterfaces() const override;

    /// \addtogroup It's not recommended to use following APIs, they are
    ///             provided for compatibility.
    ///@{
    void PushFrontNode(XCExpr *node);
    std::unique_ptr<XCExpr, decltype(&Destroy)> PopFrontNode();
    ///@}

    token_type GetTypeToken() override;
    bool IsUnpacked() override;
    unsigned UnpackedDimCount() override;

    /// get target function of this function call.
    virtual XCFunc *GetFunction() const;
    virtual void SetFunction(XCFunc *function, bool update_reflist = true);

    /// get function type of this node, maybe kTK_METHOD_xxx
    virtual token_type GetFunctionType() const;
    virtual void SetFunctionType(token_type type);

    virtual XCFunctionCallV2 *GetXMRUse() const;

    /// \note This function returns a value instead of a reference!
    // XCList<XCExpr *> GetNodes() const;
    // NodeIterator NodeBegin() const;
    // NodeIterator NodeEnd() const;
    // NodeReverseIterator NodeReverseBegin() const;
    // NodeReverseIterator NodeReverseEnd() const;
    //
    // XCExpr *GetFirstPrefix() const;
    // XCExpr *GetLastPrefix() const;
    //
    // const XCInst *GetFirstInst() const;
    // const XCInst *GetLastInst() const;
    // bool ContainsInsts() const;
    // bool IsModuleXMR(XC_CLASS_ID spec_class_id = ID_XCNODE) const;

    virtual XCVecIter<XCExpr *> BeginArg();
    virtual XCVecIter<XCExpr *> EndArg();
    virtual XCVecConstIter<XCExpr *> BeginArg() const;
    virtual XCVecConstIter<XCExpr *> EndArg() const;

    virtual void AppendArg(XCExpr *arg);
    virtual void AppendArgs(XCVector<XCExpr *> &args);
    virtual void RemoveArg(XCExpr *arg, bool is_delete = true);
    virtual void RemoveArgs(bool is_delete = true);
    /// get arguments of this function call.
    virtual const XCVector<XCExpr *> &GetArgs();
    /// get number of function arguments.
    unsigned NumArgs() const;
    XCVector<XCExpr*> TakeArgs();

    bool IsConstExpr(XCResolveTable *resolve_table = nullptr) const override;
    XCValue *ConstValInternal(long width_sign = 0, XCResolveTable *resolve_table = nullptr) override;

    [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable *resolve_table = nullptr) override;

    unsigned IsDCDummyXmr() const;
    void SetDCDummyXmr(unsigned flag);

 public:
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const override;
    const XCNode *f_4ad9e862() const override;
};

}  // namespace experimental

using XCSelectedNameV2 = experimental::XCSelectedNameV2;
using XCScopeNameV2 = experimental::XCScopeNameV2;
using XCFunctionCallV2 = experimental::XCFunctionCallV2;

}  // namespace frontend::xcdb

```

### 📄 xc_fwd.h (342 字节)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

namespace frontend::xcdb {
#define XCCLASS(C) class C;
#include "ast/node/xc_fwd.inc"
#undef XCCLASS

namespace experimental {
class XCSelectedNameV2;
class XCScopeNameV2;
class XCFunctionCallV2;
class XCTaskCallV2;
}  // namespace experimental
}  // namespace frontend::xcdb

```

### 📄 xc_fwd.inc (4.1 KB)

```text
/* Copyright (c) 2020 XEPIC Corporation Limited */
XCCLASS(XCNode)

XCCLASS(XCDesign)
XCCLASS(XCLibrary)

/// scope
XCCLASS(XCScope)

XCCLASS(XCModule)
XCCLASS(XCPackage)
XCCLASS(XCCompilationUnit)
XCCLASS(XCProgram)
XCCLASS(XCUdp)
XCCLASS(XCConfiguration)
XCCLASS(XCModport)
XCCLASS(XCInterface)

XCCLASS(XCClass)
XCCLASS(XCCoverGroup)
XCCLASS(XCClockingBlock)

XCCLASS(XCSeqProp)
XCCLASS(XCSequence)
XCCLASS(XCProperty)

XCCLASS(XCFunc)
XCCLASS(XCDPIFunc)
XCCLASS(XCTask)
XCCLASS(XCDPITask)

XCCLASS(XCBlock)
XCCLASS(XCLabelScope)
XCCLASS(XCAnonymousScope)
XCCLASS(XCSpecify)
XCCLASS(XCProduction)
XCCLASS(XCLet)
XCCLASS(XCLetCall)
XCCLASS(XCStructUnionScope)
XCCLASS(XCRandSequenceRule)

/// expression
XCCLASS(XCExpr)

XCCLASS(XCAsterisk)
XCCLASS(XCDollar)
XCCLASS(XCNull)

XCCLASS(XCBaseSig)
XCCLASS(XCNet)
XCCLASS(XCVar)
XCCLASS(XCParam)

XCCLASS(XCCast)
XCCLASS(XCCstExprSet)
XCCLASS(XCCstForeachExpr)
XCCLASS(XCControlExpr)
XCCLASS(XCEventExpr)
XCCLASS(XCBuiltInMethodName)
XCCLASS(XCFunctionCall)
XCCLASS(XCSysFunctionCall)
XCCLASS(XCSeqPropCall)
XCCLASS(XCIndexedExpr)
XCCLASS(XCKeywordExpr)
XCCLASS(XCMinTypMaxExpr)
XCCLASS(XCPort)
XCCLASS(XCPortConnect)
XCCLASS(XCRange)
XCCLASS(XCRefExpr)
XCCLASS(XCSolveBefore)
XCCLASS(XCTypeOperator)
XCCLASS(XCCaseOperator)

XCCLASS(XCConcat)
XCCLASS(XCAssignmentPattern)
XCCLASS(XCMultiConcat)
XCCLASS(XCMultiAssignmentPattern)
XCCLASS(XCPatternKeyVal)
XCCLASS(XCStreamingConcat)

XCCLASS(XCConstruct)
XCCLASS(XCClassObjectNew)
XCCLASS(XCDynamicArrayNew)
XCCLASS(XCCoverGroupNew)

XCCLASS(XCLiteral)
XCCLASS(XCIntVal)
XCCLASS(XCRealVal)
XCCLASS(XCTimeLiteral)
XCCLASS(XCRadixVal)
XCCLASS(XCStringVal)

XCCLASS(XCBinary)
XCCLASS(XCUnary)
XCCLASS(XCClockedSequence)
XCCLASS(XCSequenceConcat)
XCCLASS(XCSequenceExpr)
XCCLASS(XCTernary)
XCCLASS(XCCstCondExpr)
XCCLASS(XCDistExpr)

XCCLASS(XCWith)
XCCLASS(XCInlineCstExpr)
XCCLASS(XCWithExpr)

XCCLASS(XCCoverBinValue)
XCCLASS(XCOpenRangeBinValue)
XCCLASS(XCSelectBinValue)
XCCLASS(XCTransBinValue)
XCCLASS(XCDefaultBinValue)
XCCLASS(XCSelectCondition)
XCCLASS(XCTransRangeList)
XCCLASS(XCTransSet)

XCCLASS(XCSelectedName)
XCCLASS(XCXmr)
XCCLASS(XCAggrSel)
XCCLASS(XCScopeName)
XCCLASS(XCPathPulsePorts)

/// type
XCCLASS(XCType)
XCCLASS(XCBuiltInType)
XCCLASS(XCNetType)
XCCLASS(XCPackedArrayType)
XCCLASS(XCUnpackedArrayType)
XCCLASS(XCStructUnionType)
XCCLASS(XCEnumType)
XCCLASS(XCTypeAlias)
XCCLASS(XCNetTypeAlias)
XCCLASS(XCRefType)
XCCLASS(XCUnelaboratedType)

/// statement
XCCLASS(XCStmt)

XCCLASS(XCAssign)
XCCLASS(XCBlockingAssign)
XCCLASS(XCDeAssign)
XCCLASS(XCNonBlockingAssign)
XCCLASS(XCDisable)
XCCLASS(XCForce)
XCCLASS(XCRelease)

XCCLASS(XCCase)
XCCLASS(XCEmpty)
XCCLASS(XCIfElse)
XCCLASS(XCAssertion)
XCCLASS(XCImmediateAssertion)
XCCLASS(XCConcurrentAssertion)

XCCLASS(XCDelayControl)
XCCLASS(XCEventControl)
XCCLASS(XCEventTrigger)

XCCLASS(XCBeginEnd)
XCCLASS(XCForkJoin)
XCCLASS(XCReturn)
XCCLASS(XCSysTaskCall)
XCCLASS(XCTaskCall)
XCCLASS(XCWait)
XCCLASS(XCWaitOrder)
XCCLASS(XCSelectedTaskCall)

XCCLASS(XCLoop)
XCCLASS(XCBreak)
XCCLASS(XCContinue)
XCCLASS(XCDoWhile)
XCCLASS(XCFor)
XCCLASS(XCForeach)
XCCLASS(XCForever)
XCCLASS(XCRepeat)
XCCLASS(XCWhile)

XCCLASS(XCWithStmt)
XCCLASS(XCArrayMethodCall)
XCCLASS(XCInlineCstStmt)
XCCLASS(XCRandSequence)

/// misc
XCCLASS(XCStrength)
XCCLASS(XCProcess)
XCCLASS(XCContAssign)
XCCLASS(XCInst)
XCCLASS(XCGateInst)
XCCLASS(XCTable)
XCCLASS(XCImport)
XCCLASS(XCCaseItem)
XCCLASS(XCCaseOperatorItem)
XCCLASS(XCClockingSigDecl)
XCCLASS(XCClockingSigDir)
XCCLASS(XCDefaultDisableIff)
XCCLASS(XCConstraint)

XCCLASS(XCAttrSpec)
XCCLASS(XCAttrInstance)
XCCLASS(XCComment)

XCCLASS(XCCoverOption)
XCCLASS(XCCoverOptionKeyword)
XCCLASS(XCCoverSpec)
XCCLASS(XCCoverBin)

XCCLASS(XCPathDecl)
XCCLASS(XCPath)
XCCLASS(XCSystemTimingCheck)
XCCLASS(XCTimingCheckEvent)
XCCLASS(XCPulseControl)
XCCLASS(XCPathPulse)

XCCLASS(XCConfigRule)
XCCLASS(XCInstanceConfig)
XCCLASS(XCCellConfig)
XCCLASS(XCDefaultConfig)
XCCLASS(XCUseClause)

XCCLASS(XCNetAlias)

/// below are not ast node
/// utils
XCCLASS(XCResolveTable)
XCCLASS(XCValue)
XCCLASS(XCBaseValueList)
XCCLASS(XCRealValue)
XCCLASS(XCGenerateInfo)

```

### 📄 xc_misc.h (53.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include <bitset>
#include <utility>
#include "ast/node/xc_fwd.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_adapt.h"

namespace frontend::xcdb {
/// XCStrength - strength node class
class XCStrength : public XCNode {
 protected:
    virtual ~XCStrength() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCStrength* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsStrength() const override;

    token_type GetLVal() const;
    token_type GetRVal() const;
    void SetLVal(token_type val);
    void SetRVal(token_type val);

    unsigned IsStrength1(token_type val) const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    void f_e32f840b(XCNode* node);
    XCNode* f_f881e1d4() const override;
};  // class XCStrength

/**
 * @brief represents for Verilog Process, like initial, always or always combo.
 */
class XCProcess : public XCNode {
 protected:
    virtual ~XCProcess() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCProcess* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsProcess() const override;

    bool IsInitital() const;
    /// return process type, maybe initial, always* etc.
    token_type GetType() const;
    void SetType(token_type proc_type);

    /// Get the statement under the process, eg. begin-end statement
    XCStmt* GetStmt() const;
    /// Set the statement under the process
    void SetStmt(XCStmt* stmt);

    XCScope* GetUpperScope() const override;
    void SetUpperScope(XCScope* scope);

    /// No Need To Pay Attention  
    void SetIsGlpCorrupted(bool flag = true);
    /// No Need To Pay Attention  
    bool IsGlpCorrupted() const;
    /// No Need To Pay Attention  
    void SetIsGlpReinit(bool flag = true);
    /// No Need To Pay Attention  
    bool IsGlpReinit() const;

 public:
    unsigned ReplaceStmt(XCStmt* o, XCStmt* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    void f_8b1bd190(int arg1) override;
    int f_95d46225() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<process_uflag_size>& f_bbf1daf2() const;
    XCGenerateInfo* f_bbabf958() const override;
};  // class XCProcess

/// XCContAssign - represent the continuous assignment
class XCContAssign : public XCNode {
 protected:
    virtual ~XCContAssign() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCContAssign* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsContAssign() const override;

    void SetLeft(XCExpr* left);
    XCExpr* GetLeft();

    void SetRight(XCExpr* right);
    XCExpr* GetRight();

    XCStrength* GetStrength() const;
    void SetStrength(XCStrength* strength);

    const XCList<XCExpr*>& GetDelays();
    void SetDelays(const XCList<XCExpr*>& delays);
    void AppendDelay(XCExpr* delay);
    XCConstIter<XCExpr*> DelayBegin() const;
    XCConstIter<XCExpr*> DelayEnd() const;

    void SetUpperScope(XCScope* scope);
    XCScope* GetUpperScope() const override;

 public:
    unsigned ReplaceStrength(XCStrength* o, XCStrength* n, unsigned delete_old = true) override;
    unsigned ReplaceDelay(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<ca_uflag_size>& f_bbf1daf2() const;
    XCGenerateInfo* f_bbabf958() const override;
};  // class XCContAssign

/// XCInst - represent a module instance
class XCInst : public XCNode {
 protected:
    virtual ~XCInst() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCInst* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsInst() const override;

    /// Returns 1 if this instance is added by bind directive syntax
    bool IsAddedByBindDirective() const;

    /// Get the module that is instantiated
    XCModule* GetMaster() const;
    void SetInstedModuleName(STRING::StrID master_name);
    const STRING::StrID GetInstedModuleName() const;

    /// Get the instance identifier
    const STRING::StrID& GetName() const override;
    const STRING::StrID& GetOrigName() const;
    void SetOrigName(STRING::StrID n);

    const XCVector<XCExpr*>& GetDelays();
    void AppendDelay(XCExpr* delay);
    void ResetDelays(bool is_delete = true);

    const XCVector<XCRange*>& GetDimensions();
    XCVecConstIter<XCRange*> DimensionBegin() const;
    XCVecConstIter<XCRange*> DimensionEnd() const;
    void AppendDimension(XCRange* dimension);

    XCStrength* GetStrength();
    void SetStrength(XCStrength* strength);

    void SetContainingModule(XCModule* containing_module);
    XCModule* GetContainingModule() const override;

    const XCList<XCPortConnect*>& GetPortConnects() const;
    void AppendPortConnect(XCPortConnect* pc);
    XCIter<XCPortConnect*> InsertPortConnect(XCConstIter<XCPortConnect*> position, XCPortConnect* port_conn);
    XCIter<XCPortConnect*> InsertPortConnects(XCConstIter<XCPortConnect*> position,
                                                   XCConstIter<XCPortConnect*> first, XCConstIter<XCPortConnect*> last);
    XCIter<XCPortConnect*> ErasePortConnect(XCConstIter<XCPortConnect*> iterator, bool is_delete = true);
    void ResetPortConnects(bool is_delete = true);

    XCConstIter<XCPortConnect*> PortConnectBegin() const;
    XCConstIter<XCPortConnect*> PortConnectEnd() const;

    void SetMasterLibrary(XCLibrary* lib);
    XCLibrary* GetMasterLibrary(void);

    void SetQualifier(token_type qualifier) override;
    bool GetQualifier(token_type qualifier) const;

    STRING::StrID GetVerilogIdentifier() const override;
    STRING::StrID GetVerilogIdentifierAfterElab() const;
    /// Whether this inst is created during elaboration
    /// \return true: this inst is created by elaboration; otherwise, false;
    bool IsGenerateElabCreated() const;

    void ReplaceReferences(const std::function<xcdb::XCNode*(xcdb::XCNode*)>& get_subst);

 public:
    unsigned ReplaceStrength(XCStrength* o, XCStrength* n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceRange(XCRange* o, XCRange* n, unsigned delete_old = true) override;
    unsigned ReplacePortConnect(XCPortConnect* o, XCPortConnect* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCInst* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_8b1bd190(int arg1) override;
    int f_95d46225() const override;
    XCNode* f_f881e1d4() const override;
    const XCHashSet<XCNode*>& f_ee982db5() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<inst_uflag_size>& f_bbf1daf2() const;
    XCGenerateInfo* f_bbabf958() const override;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
};  // class XCInst

/// see LRM 28.3, Gate instantiation
class XCGateInst : public XCNode {
 protected:
    virtual ~XCGateInst() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCGateInst* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsGateInst() const override;

    /// Get/Set the instance identifier
    const STRING::StrID& GetName() const override;
    void SetName(const STRING::StrID& name);

    void SetType(token_type type);
    token_type GetType() const;

    XCStrength* GetStrength();
    void SetStrength(XCStrength* strength);

    void AppendTerminal(XCExpr* terminal);
    /// get terminals of this gate instance, such as output/input/enable... terminal.
    const XCVector<XCExpr*>& GetTerminals();
    void ResetTerminals(bool is_delete = true);

    /// get drive_load_type of terminal expr which index is terminal_idx.
    /// e.g. and(a, b, c) => if terminal_idx=0, return kDLT_DRIVE for output terminal a.
    DRIVE_LOAD_TYPE GetTerminalDLAType(unsigned terminal_idx);

    const XCList<XCExpr*>& GetDelays();
    void AppendDelay(XCExpr* delay);
    void ResetDelays(bool is_delete = true);

    void SetContainingModule(XCModule* containing_module);
    /// get module which contains this node.
    XCModule* GetContainingModule();

    XCScope* GetUpperScope() const override;
    void SetQualifier(token_type qualifier) override;

 public:
    unsigned ReplaceStrength(XCStrength* o, XCStrength* n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceDelay(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCGateInst* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    const XCHashSet<XCNode *> &f_ee982db5() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<inst_uflag_size>& f_bbf1daf2() const;
    XCGenerateInfo* f_bbabf958() const override;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
};  // class XCGateInst

/// TABLE In UDP
class XCTable : public XCNode {
 protected:
    virtual ~XCTable() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCTable* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTable() const override;

    void SetCombinational(bool v);
    bool IsCombinational() const;

    bool IsSequential() const;

    void AppendRow(const XCString& row);
    const XCVector<XCString>& GetRows() const;
    XCVecConstIter<XCString> RowBegin() const;
    XCVecConstIter<XCString> RowEnd() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    void f_e32f840b(XCUdp* node);
    XCNode* f_f881e1d4() const override;
};  // class XCTable

class XCImport : public XCNode {
 protected:
    virtual ~XCImport() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCImport* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsImport() const override;

    const XCList<XCScopeName*>& GetItems();
    XCConstIter<XCScopeName*> ItemBegin() const;
    XCConstIter<XCScopeName*> ItemEnd() const;
    void AddItem(XCScopeName* sn);
    void ClearItems(bool do_delete = true);

    const XCList<experimental::XCSelectedNameV2*>& GetItemsV2();
    XCConstIter<experimental::XCSelectedNameV2*> ItemBeginV2() const;
    XCConstIter<experimental::XCSelectedNameV2*> ItemEndV2() const;
    void AddItemV2(experimental::XCSelectedNameV2* sn);
    void ClearItemsV2(bool do_delete = true);

    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    void f_e32f840b(XCScope* node);
    XCNode* f_f881e1d4() const override;
};  // class XCImport

/**
 * @brief see LRM 12.5, represent items in case statement.
 *
 * e.g.\n
 * case (cond) \n
 *   1 : a = 0;        => this is a XCCaseItem \n
 *   default: a = 1;   => this is a XCCaseItem \n
 * endcase
 */
class XCCaseItem : public XCNode {
 protected:
    virtual ~XCCaseItem() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCCaseItem* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCaseItem() const override;

    void AppendCondition(XCExpr* condition);
    const XCVector<XCExpr*>& GetConditions();

    XCStmt* GetStmt() const;
    void SetStmt(XCStmt* stmt);

    XCVecIter<XCExpr*> BeginCondition();
    XCVecIter<XCExpr*> EndCondition();

    XCVecConstIter<XCExpr*> BeginCondition() const;
    XCVecConstIter<XCExpr*> EndCondition() const;

    XCScope* GetUpperScope() const override;

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt* o, XCStmt* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCCase* node);
    XCNode* f_f881e1d4() const override;
    XCGenerateInfo* f_bbabf958() const override;
};  // class XCCaseItem

/// No Need To Pay Attention
class XCCaseOperatorItem : public XCNode {
 protected:
    virtual ~XCCaseOperatorItem() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCCaseOperatorItem* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCaseOperatorItem() const override;

    XCExpr* GetPropertyExpr();
    void SetPropertyExpr(XCExpr* prop_expr);
    void AppendCondition(XCExpr* condition);
    const XCVector<XCExpr*>& GetConditions();

    XCVecIter<XCExpr*> BeginCondition();
    XCVecIter<XCExpr*> EndCondition();

    XCVecConstIter<XCExpr*> BeginCondition() const;
    XCVecConstIter<XCExpr*> EndCondition() const;

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplacePropExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCCaseOperator * stmt);
    XCNode* f_f881e1d4() const override;
};  // class XCCaseOperatorItem

/// XCClockingSigDecl - clocking block signal declare
class XCClockingSigDecl : public XCNode {
 protected:
    virtual ~XCClockingSigDecl() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCClockingSigDecl* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsClockingSigDecl() const override;

    unsigned IsDefaultSkew();

    void AppendSig(XCBaseSig* sig);
    void RemoveSig(XCBaseSig* sig);
    const XCVector<XCBaseSig*>& GetSigs();

    void SetClkingSigDir(XCClockingSigDir* dir);
    XCClockingSigDir* GetClkingSigDir();

    void SetOutClkingSigDir(XCClockingSigDir* dir);
    XCClockingSigDir* GetOutClkingSigDir();

 public:
    unsigned ReplaceSig(XCBaseSig* o, XCBaseSig* n, unsigned delete_old = true) override;
    unsigned ReplaceClockingDir(XCClockingSigDir* o, XCClockingSigDir* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCClockingSigDecl *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCClockingBlock* node);
    XCNode* f_f881e1d4() const override;
};  // class XCClockingSigDecl

/// XCClockingSigDir - clocking block signal direction
class XCClockingSigDir : public XCNode {
 protected:
    virtual ~XCClockingSigDir() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCClockingSigDir* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsClockingSigDir() const override;

    token_type GetDirection();
    token_type GetEdge();
    void SetDelayControl(XCControlExpr* delayCtrl);
    XCControlExpr* GetDelayControl();

 public:
    unsigned ReplaceControl(XCControlExpr* o, XCControlExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCClockingSigDir *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCClockingSigDecl* node);
    XCNode* f_f881e1d4() const override;
};  // class XCClockingSigDir

/// see LRM 16.15, default disable iff expression_or_dist
class XCDefaultDisableIff : public XCNode {
 public:
    using XCNode::XCNode;

 protected:
    virtual ~XCDefaultDisableIff() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCDefaultDisableIff* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDisableIff() const override;

    /// get expression of this disable iff, e.g. disable iff rst1 => return rst1.
    XCExpr* GetExpr();
    void SetExpr(XCExpr* expr);
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_e32f840b(XCModule* node);
    XCNode* f_f881e1d4() const override;
};  // class XCDefaultDisableIff

/// XCAttrSpec - It represents individual key = value.
class XCAttrSpec : public XCNode {
 protected:
    virtual ~XCAttrSpec() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCAttrSpec* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsAttrSpec() const override;

    void SetAttrInst(XCAttrInstance* inst);
    const XCAttrInstance* GetAttrInst() const;

    const STRING::StrID& GetName() const override;

    XCExpr* Value() const;
    void SetValue(XCExpr* val);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    XCNode * f_f881e1d4() const override;
};  // class XCAttrSpec

/// XCAttrInstance - Attribute instances corresponding to syntax for attributes in LRM
///     attribute_instance ::= (* attr_spec {, attr_spec } *)
///     attr_spec ::= attr_name [ = constant_expression ]
///     attr_name ::= identifier
class XCAttrInstance : public XCNode {
 protected:
    virtual ~XCAttrInstance() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCAttrInstance* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsAttrInstance() const override;

    const XCExpr* GetLastAttrValue(STRING::StrID attr_name) const;
    const XCAttrSpec* GetLastAttrSpec(STRING::StrID attr_name) const;
    unsigned SetAttrValue(STRING::StrID attr_name, XCExpr* value) const;
    const XCVector<XCAttrSpec*>& GetAttrSpecs();
    unsigned AddAttrSpec(XCAttrSpec* attr_spec);

 public:
    unsigned ReplaceAttrSpec(XCAttrSpec* o, XCAttrSpec* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    XCNode * f_f881e1d4() const override;
    void f_e32f840b(XCNode * arg1);
};  // class XCAttrInstance

/// No Need To Pay Attention
class XCComment : public XCNode {
 protected:
    virtual ~XCComment() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCComment* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsComment() const override;
    const XCString& GetCommentStr() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCComment

class XCConstraint : public XCNode {
 protected:
    virtual ~XCConstraint() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCConstraint* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsConstraint() const override;

    const STRING::StrID& GetName() const override;
    const XCList<XCExpr*>& GetCstExprs();

    void SetStatic(bool val);
    bool IsStatic();

    void SetUpperScope(XCClass* node);
    XCScope* GetUpperScope() const override;

    XCConstIter<XCExpr*> ConstraintBegin() const;
    XCConstIter<XCExpr*> ConstraintEnd() const;

    /// for drive load
    virtual void AppendCstExpr(XCExpr* expr);
    virtual void AppendCstExprs(XCVector<XCExpr*>& exprs);
    virtual void RemoveCstExpr(XCExpr* expr, bool is_delete = true);
    virtual void RemoveCstExprs(bool is_delete = true);

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    XCConstraint* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
};  // class XCConstraint

/* Modeling cover option declaration
 * XCCoverOption implements the construct:
 * option.<mem_identifier> = <expression>
 * type_option.<mem_identifier> = <expression>
 */
class XCCoverOption : public XCNode {
 protected:
    virtual ~XCCoverOption() = default;

 public:
    enum mem_identifier : unsigned {
        // option id
        kOPTION_NAME = 0,
        kOPTION_WEIGHT = 1,
        kOPTION_GOAL = 2,
        kOPTION_COMMENT = 3,
        kOPTION_AT_LEAST = 4,
        kOPTION_AUTO_BIN_MAX = 5,
        kOPTION_PER_INSTANCE = 6,
        kOPTION_DETECT_OVERLAP = 7,
        kOPTION_GET_INST_COVERAGE = 8,
        kOPTION_CROSS_NUM_PRINT_MISSING = 9,
        kOPTION_STROBE = 10,
        kOPTION_MERGE_INSTANCES = 11,
        kOPTION_DISTRIBUTE_FIRST = 12,
        kOPTION_CROSS_AUTO_BIN_MAX = 13,
        kOPTION_UNKNOWN
    };

    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCCoverOption* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCoverOption() const override;

    // Accessor methods
    mem_identifier GetOptionMemId() const;
    XCCoverOptionKeyword* GetOptionKeyword() const;
    XCExpr* GetValue() const;

    void SetOptionType(token_type option_type);
    bool IsOption() const;
    bool IsTypeOption() const;

 public:
    unsigned ReplaceCoverOptionKeyword(XCCoverOptionKeyword* o, XCCoverOptionKeyword* n
                                       , unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCScope* node);
    XCNode* f_f881e1d4() const override;
};  // class XCCoverOption

/// see LRM 30.4, item used in specify block
class XCPathDecl : public XCNode {
 protected:
    virtual ~XCPathDecl() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCPathDecl* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPathDecl() const override;

    /// return ture if this node is ifnone path.
    bool IsIfnone() const;

    /// get condition expression if this node is a state-dependent path.
    XCExpr* GetCond() const;
    void SetCond(XCExpr* cond);

    XCPath* GetPath() const;
    void SetPath(XCPath* path);

    XCVecConstIter<XCExpr*> DelayBegin() const;
    XCVecConstIter<XCExpr*> DelayEnd() const;

    const XCVector<XCExpr*>& GetDelays();
    void ResetDelays(bool is_delete = true);
    void AppendDelay(XCExpr* delay);

    void SetUpperScope(XCScope* upper_scope);
    XCScope* GetUpperScope() const override;

 public:
    // unsigned ReplaceDelays(XCExpr* o, XCExpr* n);
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplacePath(XCPath* o, XCPath* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
};  // class XCPathDecl

/// see LRM 30.4, implement path
class XCPath : public XCNode {
 protected:
    virtual ~XCPath() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCPath* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPath() const override;

    /// get polarity operator, such as +/-
    token_type GetPolarityOperator() const;
    void SetPolarityOperator(token_type polarity_operator);

    token_type GetPathToken() const;
    void SetPathToken(token_type path_token);

    token_type GetEdge() const;
    void SetEdge(token_type edge);

    token_type GetOutPoloarityOperator() const;
    void SetOutPoloarityOperator(token_type out_polarity_operator);

    const XCVector<XCExpr*>& GetInTerminals();
    const XCVector<XCExpr*>& GetOutTerminals();
    void ResetInTerminals(bool is_delete = true);
    void ResetOutTerminals(bool is_delete = true);
    void AppendInTerminals(XCExpr* in_terminal);
    void AppendOutTerminals(XCExpr* out_terminal);

    XCVecConstIter<XCExpr*> InTerminalBegin() const;
    XCVecConstIter<XCExpr*> InTerminalEnd() const;

    XCVecConstIter<XCExpr*> OutTerminalBegin() const;
    XCVecConstIter<XCExpr*> OutTerminalEnd() const;

    XCExpr* GetDataSource() const;
    void SetDataSource(XCExpr* data_source);

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCPathDecl* node);
    XCNode* f_f881e1d4() const override;
};  // class XCPath

/// see LRM 31.timing checks, used in specify block.
class XCSystemTimingCheck : public XCNode {
 protected:
    virtual ~XCSystemTimingCheck() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCSystemTimingCheck* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSystemTimingCheck() const override;

    const STRING::StrID& GetName() const override;
    void SetName(STRING::StrID name);

    XCVecConstIter<XCTimingCheckEvent*> ArgBegin() const;
    XCVecConstIter<XCTimingCheckEvent*> ArgEnd() const;

    const XCVector<XCTimingCheckEvent*>& GetArgs();
    void AppendArg(XCTimingCheckEvent* arg);
    XCVecIter<XCTimingCheckEvent*> EraseArg(XCVecConstIter<XCTimingCheckEvent*> iterator, bool is_delete = true);

    token_type GetFunctionType() const;
    void SetFunctionType(token_type function_type);

    void SetUpperScope(XCScope* upper_scope);
    XCScope* GetUpperScope() const override;

 public:
    unsigned ReplaceTimingCheckEvent(XCTimingCheckEvent* o, XCTimingCheckEvent* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
};  // class XCSystemTimingCheck

/// pulse path
class XCPulseControl : public XCNode {
 protected:
    virtual ~XCPulseControl() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCPulseControl* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPulseControl() const override;

    /// get pulse style, kTK_SHOWCANCELLED/ kTK_PULSESTYLE_ONDETECT/ kTK_PULSESTYLE_ONEVENT
    token_type GetPulseControlStyle() const;
    void SetPulseControlStyle(token_type pulse_control_style);

    XCVecConstIter<XCExpr*> PathListBegin();
    XCVecConstIter<XCExpr*> PathListEnd();

    void AppendPath(XCExpr* path);
    const XCVector<XCExpr*>& GetPathList();

    void SetUpperScope(XCScope* upper_scope);
    XCScope* GetUpperScope() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_73400a1c(std::ostream&, int) const override;
    XCNode* f_f881e1d4() const override;
};  // class XCPulseControl


class XCPathPulsePorts : public XCNode {
 protected:
    virtual ~XCPathPulsePorts() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCPathPulsePorts* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPathPulsePorts() const override;

    XCExpr* GetInputPort() const;
    void SetInputPort(XCExpr* input_port);

    XCExpr* GetOutputPort() const;
    void SetOutputPort(XCExpr* input_port);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_e32f840b(XCParam* node);
    XCNode* f_f881e1d4() const override;
};  // class XCPathPulsePorts

/// Base type for verilog signal, including var/net
class XCBaseSig : public XCNode {
 protected:
    virtual ~XCBaseSig() = default;

 public:
    long WidthSign(XCResolveTable* resolve_table = nullptr);
    void Dump(std::ostream& os, int lv) const override;
    XCBaseSig* Copy(bool reset_after_copy = true, bool gen_anchor = false) override = 0;
    struct HashByName {
        size_t operator()(XCBaseSig* key) const noexcept {
            return STRING::StrIDHash()(key->GetName());
        }
    };

 public:
    bool IsBaseSig() const override;

    // ===========APIs same with expr begin============== //
    token_type GetTypeToken();
    unsigned UnpackedDimCount();
    bool IsUnpacked();
    bool IsConstExpr(XCResolveTable* resolve_table = nullptr) const;
    XCValue* ConstValInternal(long width_sign = 0, XCResolveTable* resolve_table = nullptr);
    // XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable* resolve_table);
    // ===========APIs same with expr end============== //

    void SetUpperScope(XCScope* scope);
    XCScope* GetUpperScope() const override;

    const STRING::StrID& GetName() const override;
    void SetName(const STRING::StrID& name);

    XCType* GetSigXCType();
    void SetSigXCType(XCType* type, bool delete_old = true);
    XCType* GetSigOriginalXCType();
    void SetSigOriginalXCType(XCType* type, bool delete_old = true);

    XCExpr* GetInitialValue() const;
    unsigned SetInitialValue(XCExpr* init_val, bool delete_old = true);

    bool IsInvolvingReal();
    static bool TypeTokenIsReal(token_type tp);
    void SetLifetime(token_type xc_token);
    token_type GetLifetime() const;
    void SetDir(token_type dir);
    token_type GetDir() const;
    bool IsUsedInPort() const;
    bool IsUsedInInterfacePort() const;
    void SetConstant(bool flag);
    bool IsConstant() const;
    void SetClassMember(bool flag);
    bool IsClassMember() const;
    void SetClassLocal(bool flag);
    bool IsClassLocal() const;
    void SetClassProtected(bool flag);
    bool IsClassProtected() const;
    void SetIsUsedInModulePort(bool flag);
    bool IsUsedInModulePort() const;
    void SetStaticClassVariable(bool flag);
    bool IsStaticClassVariable() const;
    void SetStructUnionMember(bool flag);
    bool IsStructUnionMember() const;
    void SetFuncRetVariable(bool flag);
    bool IsFuncRetVariable() const;
    void SetRandom(token_type random_qualifier);
    bool IsRandVar() const;
    bool IsRandCVar() const;
    void SetIsTypeImplicit(bool flag = true);
    bool IsTypeImplicit() const;
    void SetIsImplicitNet(bool flag = true);
    bool IsImplicitNet() const;
    void SetIsThisVar(bool flag = true);
    bool IsThisVar() const;
    void SetIsIterator(bool flag = true);
    bool IsIterator();
    void SetIsClockingDeclId(bool flag = true);
    bool IsClockingDeclId() const;
    void SetIsSeqPropLocalVar(bool flag = true);
    bool IsSeqPropLocalVar();
    void SetIsSeqPropFormal(bool flag = true);
    bool IsSeqPropFormal();

    /// No Need To Pay Attention
    void SetIsDCTempSignal(bool flag = true);
    /// No Need To Pay Attention
    bool IsDCTempSignal() const;
    /// No Need To Pay Attention
    void SetIsDCXmrReferee(unsigned int rfr_num = 0);
    /// No Need To Pay Attention
    unsigned int IsDCXmrReferee() const;
    void SetIsPrgXmrReferee(bool flag = true);
    bool IsPrgXmrReferee() const;
    void SetIsGlpInternal(bool flag = true);
    bool IsGlpInternal() const;
    void SetHasAnyEdgeVILoad(bool flag = true);
    bool HasAnyEdgeVILoad() const;
    void SetHasPosEdgeVILoad(bool flag = true);
    bool HasPosEdgeVILoad() const;
    void SetHasNegEdgeVILoad(bool flag = true);
    bool HasNegEdgeVILoad() const;
    void SetHasComplicatedVILoad(bool flag = true);
    bool HasComplicatedVILoad() const;

    /// incl_or_excl: true: get info which type is ctx; false: get all info except ctx
    /// \brief Get all drives, no duplicate
    [[nodiscard]] XCHashSet<XCNode*> GetUniqueDrivers(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                      bool incl_or_excl = true) const;
    /// \brief Get all loads, no duplicate
    [[nodiscard]] XCHashSet<XCNode*> GetUniqueLoads(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                    bool incl_or_excl = true) const;
    /// \brief Get all bi-directs, no duplicate
    [[nodiscard]] XCHashSet<XCNode*> GetUniqueBidirects(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                        bool incl_or_excl = true) const;
    /// \brief Get all drives, loads, and bi-directs, no duplicate
    [[nodiscard]] XCHashSet<XCNode*> GetUniqueDriversLoadsBidirects(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                                    bool incl_or_excl = true) const;
    bool HasMoreThanOneUniqueDrives(EXPR_UPPER_CONTEXT ctx = kEUC_ALL, bool incl_or_excl = true) const;
    // return raw drivers/loads/bidirects, may repeat
    [[nodiscard]] XCVector<std::pair<XCNode*, XCRefExpr*>> GetRawDrivers(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                                         bool incl_or_excl = true) const;
    [[nodiscard]] XCVector<std::pair<XCNode*, XCRefExpr*>> GetRawLoads(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                                       bool incl_or_excl = true) const;
    [[nodiscard]] XCVector<std::pair<XCNode*, XCRefExpr*>> GetRawBidirects(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                                           bool incl_or_excl = true) const;
    [[nodiscard]] XCVector<std::pair<XCNode*, XCRefExpr*>> GetRawDriversLoadsBidirects(
        EXPR_UPPER_CONTEXT ctx = kEUC_ALL, bool incl_or_excl = true) const;
    [[nodiscard]] bool HasReferredAs(EXPR_UPPER_CONTEXT type) const;
    [[nodiscard]] XCHashSet<XCNode*> GetOwnerAs(EXPR_UPPER_CONTEXT type) const;
    void SetQualifier(token_type qualifier) override;
    // [[nodiscard]] XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable * resolve_table = nullptr) override;
    STRING::StrID GetVerilogIdentifier() const override;

    unsigned ReplaceType(XCType* o, XCType* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    XCBaseSig* f_73bd8e69(XCCopyMap& arg1) override;
    struct HashByf_63d84289 {
        size_t operator()(XCBaseSig* key) const noexcept {
            return key->f_63d84289();
        }
    };
    XCNode* f_f881e1d4() const override;
    const XCHashSet<XCNode *> &f_ee982db5() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<basesig_uflag_size> f_bbf1daf2() const;
    void f_8b1bd190(int arg1) override;
    int f_95d46225() const override;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
    unsigned f_f5c981a6(XCVector<const XCScope*>& arg1, bool arg2 = false) const override;
    XCGenerateInfo* f_bbabf958() const override;
};  // class XCBaseSig

/**
 * @brief see LRM 6.6, the net types can represent physical connection between structural entities.
 *
 * There are two kinds of net types: built-in and user-defined. Bellow are built-in net types.\n
 * wire, wand, wor, tri, tri0, triand, trior, tir1, trireg, supply0, supply1, uwire
 */
class XCNet : public XCBaseSig {
 protected:
    virtual ~XCNet() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCNet* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsNet() const override;

    XCStrength* GetStrength() const;
    void SetStrength(XCStrength* strength);

    const XCList<XCExpr*>& GetDelay();
    XCConstIter<XCExpr*> DelayBegin() const;
    XCConstIter<XCExpr*> DelayEnd() const;
    void SetDelay(const XCList<XCExpr*>& delay);

    void SetVectoredScalaredFlag(unsigned int word);
    unsigned int GetVectoredScalaredFlag();

 public:
    unsigned ReplaceStrength(XCStrength* o, XCStrength* n, unsigned delete_old = true) override;
    unsigned ReplaceDelay(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    virtual void f_73400a1c(std::ostream& arg1, int arg2 = 0) const;
    XCNet* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCNet

/// XCVar - variable expression is the base class for var, net, parameter.
/// including variables declaration & scalar data type reference expression.
/// vector or array data type is another expression nodes.
class XCVar : public XCBaseSig {
 protected:
    virtual ~XCVar() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCVar* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsVar() const override;

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    virtual void f_73400a1c(std::ostream& arg1, int arg2 = 0) const;
    XCVar* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCVar

/// Represents parameter
class XCParam : public XCNode {
 protected:
    virtual ~XCParam() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    long WidthSign(XCResolveTable* resolve_table = nullptr);
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCParam* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsParam() const override;

    /// enum id is XCParam, but XCParam is not always a enum id.
    bool IsEnumId() const;
    bool IsGenVar() const;

    token_type GetParamKind() const;
    // spec_param,parameter,localparam
    void SetParamKind(token_type token);
    bool IsLocalParam() const;
    bool IsSpecParam() const;

    // for "type parameter" pointed to an int type, it has a type_ which is the same as its initial value
    bool IsTypeParam() const;
    bool IsParamPort() const;

    token_type GetTypeToken();
    unsigned UnpackedDimCount();
    bool IsUnpacked();

    XCValue* ConstValInternal(long width_sign = 0, XCResolveTable* resolve_table = nullptr);
    bool IsConstExpr(XCResolveTable* resolve_table = nullptr) const;
    XCLiteral* ConstVal(long width_sign, XCResolveTable* resolve_table);

    const STRING::StrID& GetName() const override;
    void SetName(STRING::StrID name);

    // if it's a type param, returns a built-in type with a token of kTK_TYPE
    XCType* GetParamXCType() const;
    void SetParamXCType(XCType* type, bool delete_old = true);

    XCExpr* GetInitialValue() const;
    unsigned SetInitialValue(XCExpr* init_val, bool delete_old = true);

    bool IsInitialValueOverride() const;
    void SetIsInitialValueOverride(bool is_init_value_override = true);

    void SetIsTypeImplicit(bool flag = true);
    bool IsTypeImplicit() const;

    void SetUpperScope(XCScope* scope);
    XCScope* GetUpperScope() const override;

    void SetPathPulsePorts(XCPathPulsePorts* node);
    XCPathPulsePorts* GetPathPulsePorts() const;

    STRING::StrID GetVerilogIdentifier() const override;
    void SetQualifier(token_type qualifier) override;

 public:
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;
    unsigned ReplaceType(XCType* o, XCType* n, unsigned delete_old = true) override;

 public:
    /// \brief Get all loads, no duplicate
    [[nodiscard]] XCHashSet<XCNode*> GetUniqueLoads(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                    bool incl_or_excl = true) const;
    [[nodiscard]] XCVector<std::pair<XCNode*, XCRefExpr*>> GetRawLoads(EXPR_UPPER_CONTEXT ctx = kEUC_ALL,
                                                                       bool incl_or_excl = true) const;
    [[nodiscard]] bool HasReferredAs(EXPR_UPPER_CONTEXT type) const;
    [[nodiscard]] XCHashSet<XCNode*> GetOwnerAs(EXPR_UPPER_CONTEXT type) const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    virtual void f_73400a1c(std::ostream& arg1, int arg2 = 0) const;
    XCParam* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCNode* f_f881e1d4() const override;
    const XCHashSet<XCNode*>& f_ee982db5() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<param_uflag_size> f_bbf1daf2() const;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
    unsigned f_f5c981a6(XCVector<const XCScope*>& arg1, bool arg2 = false) const override;
    XCGenerateInfo* f_bbabf958() const override;
};  // class XCParam

/// see LRM 33.4, this is a base class for implementing config_rule_statement
class XCConfigRule : public XCNode {
 public:
    virtual XC_CLASS_ID GetClassId() const = 0;

 protected:
    virtual ~XCConfigRule() = default;

 public:
    virtual void Dump(std::ostream& os, int lv) const = 0;

 public:
    bool IsConfigRule() const override;

    const XCVector<STRING::StrID>& GetLibList();
    void AppendLib(STRING::StrID lib);

    virtual const XCExpr* GetCellName() const;
    virtual const XCExpr* GetInstanceName() const;
    virtual const XCUseClause* GetUseClause() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_e32f840b(XCConfiguration* node);
    XCNode* f_f881e1d4() const override;
};  // class XCConfigRule

/// see LRM 33.4, instance config rule
class XCInstanceConfig : public XCConfigRule {
 protected:
    virtual ~XCInstanceConfig() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCInstanceConfig* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

 public:
    bool IsInstanceConfig() const override;

    /// get instance name of this config rule.
    const XCExpr* GetInstanceName() const override;
    const XCUseClause* GetUseClause() const override;
    void SetInstanceName(XCExpr* inst_ref);
    void SetUseClause(XCUseClause* use_clause);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCInstanceConfig

/// see LRM 33.4, cell config rule
class XCCellConfig : public XCConfigRule {
 protected:
    virtual ~XCCellConfig() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCCellConfig* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCellConfig() const override;

    const XCExpr* GetCellName() const override;
    const XCUseClause* GetUseClause() const override;
    void SetCellName(XCExpr* cell_ref);
    void SetUseClause(XCUseClause* use_clause);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCCellConfig

/// see LRM 33.4, default config rule
class XCDefaultConfig : public XCConfigRule {
 protected:
    virtual ~XCDefaultConfig() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCDefaultConfig* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDefaultConfig() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCDefaultConfig

/// see LRM 33.4, implement use clause
class XCUseClause : public XCNode {
 protected:
    virtual ~XCUseClause() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCUseClause* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsUseClause() const override;

    const XCExpr* GetCellName() const;
    void SetCellName(XCExpr* cell_ref);

    XCModule* GetCell(XCLibrary* lib, XCDesign* design) const;

    bool IsConfig() const;
    void SetConfigFlag(bool is_config);
    const XCVector<XCExpr*>& GetParamValues() const;
    void AddParamValue(XCExpr* param_val);
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    void f_e32f840b(XCConfigRule* node);
    XCNode* f_f881e1d4() const override;
};  // class XCUseClause

class XCNetAlias : public XCNode {
 protected:
    virtual ~XCNetAlias() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) final;
    void Dump(std::ostream& os, int lv) const override;
    XCNetAlias* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true) override;

 public:
    bool IsNetAlias() const override;

 public:
    const XCVector<XCExpr*>& GetMembers() const;
    void SetMembers(XCVector<XCExpr*>&& members);
    void AppendMember(XCExpr* member);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_e32f840b(XCModule* node);
    XCNode* f_f881e1d4() const override;
};  // class XCNetAlias
}  // namespace frontend::xcdb

```

### 📄 xc_node.h (34.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */
//
// Created by Neo on 3/17/21.
//
//===---------------------------------------------------------------------===//
//
// description of this file...
//
//===---------------------------------------------------------------------===//

#pragma once
#include <vector>
#include <memory>
#include <bitset>
#include <cmath>
#include <filesystem>
#include "ast/node/xc_class_id.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_fwd.h"
#include "ast/node/xc_config.h"
#include "ast/node/xc_adapt.h"
#include "sourcel/sourcel.h"
#include "strid/StrID.hpp"
#include "strid/PredefinedStr.hpp"
#include "misc/AssertUtil.h"
#include "rbs/model.h"
namespace frontend::xcdb {

struct XCNodeImpl;
class XCVisitor;
void Destroy(XCNode *node);
using XCCopyMap = XCHashMap<XCNode*, XCNode*>;
class c_bb51a5f6;
typedef XciLiteStack<c_bb51a5f6> c_190e6bbd;
class c_f6a93d1f;

class XCNode {
    // please call this function to free/delete node, do not use 'delete'
    friend void Destroy(XCNode *node);

 public:
    XCNode();

 protected:
    virtual ~XCNode();

 public:
    /**
     * @brief Get XC_CLASS_ID of current class, each xcdb class has a unique id.
     * See definition of enum XC_CLASS_ID in xc_class_id.h.
     * @return class id enum of current class.
     */
    virtual XC_CLASS_ID GetClassId() const {
        return ID_XC_BEGIN_TABLE;
    }
    /**
     * @brief Get class name of current node.
     */
    virtual const char* GetXCClassName() const = 0;
    /**
     * @brief used for visitor pattern.
     */
    virtual void Accept(XCVisitor& visitor) = 0;
    /**
     * @brief print verilog structure of current node into os
     */
    virtual void Dump(std::ostream& os, int lv) const = 0;
    /**
     * @brief copy current node.
     * @return the copied node.
     */
    virtual XCNode* Copy(bool reset_after_copy = true, bool gen_anchor = false) = 0;

 public:
    /// isXXXX() api, represent which derived node
    virtual bool IsDesign() const;
    virtual bool IsLibrary() const;
    virtual bool IsScope() const;
    virtual bool IsStmt() const;
    virtual bool IsExpr() const;
    virtual bool IsType() const;

    /// for scope
    virtual bool IsModule() const;
    virtual bool IsUDP() const;
    virtual bool IsPackage() const;
    virtual bool IsUnitPackage() const;
    virtual bool IsStdPackage() const;
    virtual bool IsUPFPackage() const;
    virtual bool IsModport() const;
    virtual bool IsProduction() const;
    virtual bool IsProgram() const;
    virtual bool IsAnonymousProgram() const;
    virtual bool IsConfiguration() const;
    virtual bool IsAnonymousScope() const;
    virtual bool IsInterface() const;
    virtual bool IsBlock() const;
    virtual bool IsClass() const;
    virtual bool IsFunction() const;
    virtual bool IsTask() const;
    virtual bool IsDPIFunc() const;
    virtual bool IsDPITask() const;
    virtual bool IsClocking() const;
    virtual bool IsCoverGroup() const;
    virtual bool IsCoverSpec() const;
    virtual bool IsLabelScope() const;
    virtual bool IsLet() const;
    virtual bool IsProperty() const;
    virtual bool IsSeqProp() const;
    virtual bool IsSequence() const;
    virtual bool IsSpecify() const;
    virtual bool IsStructUnionScope() const;
    virtual bool IsRandSequenceRule() const;

    /// for misc node
    virtual bool IsStrength() const;
    virtual bool IsProcess() const;
    virtual bool IsContAssign() const;
    virtual bool IsInst() const;
    virtual bool IsGateInst() const;
    virtual bool IsTable() const;
    virtual bool IsImport() const;
    virtual bool IsCaseItem() const;
    virtual bool IsCaseOperatorItem() const;
    virtual bool IsClockingSigDir() const;
    virtual bool IsClockingSigDecl() const;
    virtual bool IsDisableIff() const;
    virtual bool IsAttrSpec() const;
    virtual bool IsAttrInstance() const;
    virtual bool IsComment() const;
    virtual bool IsConstraint() const;
    virtual bool IsCoverOption() const;
    virtual bool IsPathDecl() const;
    virtual bool IsPath() const;
    virtual bool IsSystemTimingCheck() const;
    virtual bool IsPulseControl() const;
    virtual bool IsPathPulsePorts() const;
    virtual bool IsBaseSig() const;
    virtual bool IsNet() const;
    virtual bool IsVar() const;
    virtual bool IsUsedInInterfacePort() const;
    virtual bool IsParam() const;
    virtual bool IsConfigRule() const;
    virtual bool IsInstanceConfig() const;
    virtual bool IsCellConfig() const;
    virtual bool IsDefaultConfig() const;
    virtual bool IsUseClause() const;
    virtual bool IsExport() const;
    virtual bool IsChecker() const;
    virtual bool IsNetAlias() const;

    /// fot stmt
    virtual bool IsBeginEndStmt() const;
    virtual bool IsForkJoinStmt() const;
    virtual bool IsAssignStmt() const;
    virtual bool IsDeAssignStmt() const;
    virtual bool IsBlockingAssignStmt() const;
    virtual bool IsNonBlockingAssignStmt() const;
    virtual bool IsIfElseStmt() const;
    virtual bool IsCaseStmt() const;
    virtual bool IsReturnStmt() const;
    virtual bool IsBreakStmt() const;
    virtual bool IsContinueStmt() const;
    virtual bool IsDelayControlStmt() const;
    virtual bool IsEventControlStmt() const;
    virtual bool IsEventTriggerStmt() const;
    virtual bool IsTaskCallStmt() const;
    virtual bool IsTaskCallV2Stmt() const;
    virtual bool IsSysTaskCallStmt() const;
    virtual bool IsSelectedTaskCallStmt() const;
    virtual bool IsEmptyStmt() const;
    virtual bool IsWaitStmt() const;
    virtual bool IsDisableStmt() const;
    virtual bool IsAssertionStmt() const;
    virtual bool IsForceStmt() const;
    virtual bool IsReleaseStmt() const;
    virtual bool IsArrayMethodCall() const;
    virtual bool IsInlineCstStmt() const;
    virtual bool IsWithStmt() const;
    virtual bool IsWaitOrderStmt() const;
    virtual bool IsRandSequenceStmt() const;
    virtual bool IsLoopStmt() const;
    virtual bool IsDoWhile() const;
    virtual bool IsFor() const;
    virtual bool IsForeach() const;
    virtual bool IsForever() const;
    virtual bool IsRepeat() const;
    virtual bool IsWhile() const;
    virtual bool IsImmediateAssertionStmt() const;
    virtual bool IsConcurrentAssertionStmt() const;

    /// for expr node
    virtual bool IsAggrSel() const;
    virtual bool IsAssignmentPattern() const;
    virtual bool IsAsterisk() const;
    virtual bool IsBinary() const;
    virtual bool IsBuiltInMethodName() const;
    virtual bool IsCaseOperator() const;
    virtual bool IsCast() const;
    virtual bool IsClassObjectNew() const;
    virtual bool IsClockedSequence() const;
    virtual bool IsConcat() const;
    virtual bool IsConstruct() const;
    virtual bool IsControlExpr() const;
    virtual bool IsCoverBin() const;
    virtual bool IsCoverBinValue() const;
    virtual bool IsCoverGroupNew() const;
    virtual bool IsCoverOptionKeyword() const;
    virtual bool IsCstCondExpr() const;
    virtual bool IsCstExprSet() const;
    virtual bool IsCstForeachExpr() const;
    virtual bool IsDefaultBinValue() const;
    virtual bool IsDistExpr() const;
    virtual bool IsDollar() const;
    virtual bool IsDynamicArrayNew() const;
    virtual bool IsEventExpr() const;
    virtual bool IsFunctionCall() const;
    virtual bool IsFunctionCallV2() const;
    virtual bool IsIndexedExpr() const;
    virtual bool IsInlineCstExpr() const;
    virtual bool IsIntVal() const;
    virtual bool IsKeywordExpr() const;
    virtual bool IsLetCall() const;
    virtual bool IsLiteral() const;
    virtual bool IsMinTypMaxExpr() const;
    virtual bool IsMultiAssignmentPattern() const;
    virtual bool IsMultiConcat() const;
    virtual bool IsNull() const;
    virtual bool IsOpenRangeBinValue() const;
    virtual bool IsPathPulse() const;
    virtual bool IsPatternKeyVal() const;
    virtual bool IsPort() const;
    virtual bool IsPortConnect() const;
    virtual bool IsRadixVal() const;
    virtual bool IsRange() const;
    virtual bool IsRealVal() const;
    virtual bool IsRefExpr() const;
    virtual bool IsScopeName() const;
    virtual bool IsSelectBinValue() const;
    virtual bool IsSelectCondition() const;
    virtual bool IsSelectedName() const;
    virtual bool IsSelectedNameV2() const;
    virtual bool IsScopeNameV2() const;
    virtual bool IsSeqPropCall() const;
    virtual bool IsSequenceConcat() const;
    virtual bool IsSequenceExpr() const;
    virtual bool IsSolveBefore() const;
    virtual bool IsStreamingConcat() const;
    virtual bool IsStringVal() const;
    virtual bool IsSysFunctionCall() const;
    virtual bool IsTernary() const;
    virtual bool IsTimeLiteral() const;
    virtual bool IsTimingCheckEvent() const;
    virtual bool IsTransBinValue() const;
    virtual bool IsTransRangeList() const;
    virtual bool IsTransSet() const;
    virtual bool IsTypeOperator() const;
    virtual bool IsUnary() const;
    virtual bool IsWith() const;
    virtual bool IsWithExpr() const;
    virtual bool IsXmr() const;

    /// for type
    virtual bool IsBuiltInType() const;
    virtual bool IsNetType() const;
    virtual bool IsNetTypeAlias() const;
    virtual bool IsPackedArrayType() const;
    virtual bool IsUnpackedArrayType() const;
    virtual bool IsStructType() const;
    virtual bool IsUnionType() const;
    virtual bool IsStructUnionType() const;
    virtual bool IsPackedStructUnionType() const;
    virtual bool IsEnumType() const;
    virtual bool IsTypeAliasType() const;
    virtual bool IsRefType() const;
    virtual bool IsUnelaboratedType() const;

 public:
    /// AsXXX() APIs
    XCDesign* AsDesign();
    XCLibrary* AsLibrary();
    XCScope* AsScope();
    XCStmt* AsStmt();
    XCExpr* AsExpr();
    XCType* AsType();

    /// for scope
    XCModule* AsModule();
    XCUdp* AsUDP();
    XCPackage* AsPackage();
    XCPackage* AsUnitPackage();
    XCPackage* AsStdPackage();
    XCModport* AsModport();
    XCProduction* AsProduction();
    XCProgram* AsProgram();
    XCProgram* AsAnonymousProgram();
    XCConfiguration* AsConfiguration();
    XCAnonymousScope* AsAnonymousScope();
    XCInterface* AsInterface();
    XCBlock* AsBlock();
    XCClass* AsClass();
    XCFunc* AsFunction();
    XCTask* AsTask();
    XCDPIFunc* AsDPIFunc();
    XCDPITask* AsDPITask();
    XCClockingBlock* AsClocking();
    XCCoverGroup* AsCoverGroup();
    XCCoverSpec* AsCoverSpec();
    XCLabelScope* AsLabelScope();
    XCLet* AsLet();
    XCProperty* AsProperty();
    XCSeqProp* AsSeqProp();
    XCSequence* AsSequence();
    XCSpecify* AsSpecify();
    XCStructUnionScope* AsStructUnionScope();
    XCRandSequenceRule* AsRandSequenceRule();

    /// for misc node
    XCStrength* AsStrength();
    XCProcess* AsProcess();
    XCContAssign* AsContAssign();
    XCInst* AsInst();
    XCGateInst* AsGateInst();
    XCTable* AsTable();
    XCImport* AsImport();
    XCCaseItem* AsCaseItem();
    XCCaseOperatorItem* AsCaseOperatorItem();
    XCClockingSigDir* AsClockingSigDir();
    XCClockingSigDecl* AsClockingSigDecl();
    XCDefaultDisableIff* AsDisableIff();
    XCAttrSpec* AsAttrSpec();
    XCAttrInstance* AsAttrInstance();
    XCComment* AsComment();
    XCConstraint* AsConstraint();
    XCCoverOption* AsCoverOption();
    XCPathDecl* AsPathDecl();
    XCPath* AsPath();
    XCSystemTimingCheck* AsSystemTimingCheck();
    XCPulseControl* AsPulseControl();
    XCPathPulsePorts* AsPathPulsePorts();
    XCBaseSig* AsBaseSig();
    XCNet* AsNet();
    XCVar* AsVar();
    XCParam* AsParam();
    XCConfigRule* AsConfigRule();
    XCInstanceConfig* AsInstanceConfig();
    XCCellConfig* AsCellConfig();
    XCDefaultConfig* AsDefaultConfig();
    XCUseClause* AsUseClause();
    XCNetAlias* AsNetAlias();

    /// fot stmt
    XCBeginEnd* AsBeginEndStmt();
    XCForkJoin* AsForkJoinStmt();
    XCAssign* AsAssignStmt();
    XCDeAssign* AsDeAssignStmt();
    XCBlockingAssign* AsBlockingAssignStmt();
    XCNonBlockingAssign* AsNonBlockingAssignStmt();
    XCIfElse* AsIfElseStmt();
    XCCase* AsCaseStmt();
    XCReturn* AsReturnStmt();
    XCBreak* AsBreakStmt();
    XCContinue* AsContinueStmt();
    XCDelayControl* AsDelayControlStmt();
    XCEventControl* AsEventControlStmt();
    XCEventTrigger* AsEventTriggerStmt();
    XCTaskCall* AsTaskCallStmt();
    experimental::XCTaskCallV2* AsTaskCallV2Stmt();
    XCSysTaskCall* AsSysTaskCallStmt();
    XCSelectedTaskCall* AsSelectedTaskCallStmt();
    XCEmpty* AsEmptyStmt();
    XCWait* AsWaitStmt();
    XCDisable* AsDisableStmt();
    XCAssertion* AsAssertionStmt();
    XCForce* AsForceStmt();
    XCRelease* AsReleaseStmt();
    XCArrayMethodCall* AsArrayMethodCall();
    XCInlineCstStmt* AsInlineCstStmt();
    XCWith* AsWithStmt();
    XCWaitOrder* AsWaitOrderStmt();
    XCRandSequence* AsRandSequenceStmt();
    XCLoop* AsLoopStmt();
    XCDoWhile* AsDoWhile();
    XCFor* AsFor();
    XCForeach* AsForeach();
    XCForever* AsForever();
    XCRepeat* AsRepeat();
    XCWhile* AsWhile();
    XCImmediateAssertion* AsImmediateAssertionStmt();
    XCConcurrentAssertion* AsConcurrentAssertionStmt();

    /// for expr node
    XCAggrSel* AsAggrSel();
    XCAssignmentPattern* AsAssignmentPattern();
    XCAsterisk* AsAsterisk();
    XCBinary* AsBinary();
    XCBuiltInMethodName* AsBuiltInMethodName();
    XCCaseOperator* AsCaseOperator();
    XCCast* AsCast();
    XCClassObjectNew* AsClassObjectNew();
    XCClockedSequence* AsClockedSequence();
    XCConcat* AsConcat();
    XCConstruct* AsConstruct();
    XCControlExpr* AsControlExpr();
    XCCoverBin* AsCoverBin();
    XCCoverBinValue* AsCoverBinValue();
    XCCoverGroupNew* AsCoverGroupNew();
    XCCoverOptionKeyword* AsCoverOptionKeyword();
    XCCstCondExpr* AsCstCondExpr();
    XCCstExprSet* AsCstExprSet();
    XCCstForeachExpr* AsCstForeachExpr();
    XCDefaultBinValue* AsDefaultBinValue();
    XCDistExpr* AsDistExpr();
    XCDollar* AsDollar();
    XCDynamicArrayNew* AsDynamicArrayNew();
    XCEventExpr* AsEventExpr();
    XCFunctionCall* AsFunctionCall();
    experimental::XCFunctionCallV2* AsFunctionCallV2();
    XCIndexedExpr* AsIndexedExpr();
    XCInlineCstExpr* AsInlineCstExpr();
    XCIntVal* AsIntVal();
    XCKeywordExpr* AsKeywordExpr();
    XCLetCall* AsLetCall();
    XCLiteral* AsLiteral();
    XCMinTypMaxExpr* AsMinTypMaxExpr();
    XCMultiAssignmentPattern* AsMultiAssignmentPattern();
    XCMultiConcat* AsMultiConcat();
    XCNull* AsNull();
    XCOpenRangeBinValue* AsOpenRangeBinValue();
    XCPathPulse* AsPathPulse();
    XCPatternKeyVal* AsPatternKeyVal();
    XCPort* AsPort();
    XCPortConnect* AsPortConnect();
    XCRadixVal* AsRadixVal();
    XCRange* AsRange();
    XCRealVal* AsRealVal();
    XCRefExpr* AsRefExpr();
    XCScopeName* AsScopeName();
    XCSelectBinValue* AsSelectBinValue();
    XCSelectCondition* AsSelectCondition();
    XCSelectedName* AsSelectedName();
    experimental::XCSelectedNameV2* AsSelectedNameV2();
    experimental::XCScopeNameV2* AsScopeNameV2();
    XCSeqPropCall* AsSeqPropCall();
    XCSequenceConcat* AsSequenceConcat();
    XCSequenceExpr* AsSequenceExpr();
    XCSolveBefore* AsSolveBefore();
    XCStreamingConcat* AsStreamingConcat();
    XCStringVal* AsStringVal();
    XCSysFunctionCall* AsSysFunctionCall();
    XCTernary* AsTernary();
    XCTimeLiteral* AsTimeLiteral();
    XCTimingCheckEvent* AsTimingCheckEvent();
    XCTransBinValue* AsTransBinValue();
    XCTransRangeList* AsTransRangeList();
    XCTransSet* AsTransSet();
    XCTypeOperator* AsTypeOperator();
    XCUnary* AsUnary();
    XCWith* AsWith();
    XCWithExpr* AsWithExpr();
    XCXmr* AsXmr();

    /// for type
    XCBuiltInType* AsBuiltInType();
    XCNetType* AsNetType();
    XCPackedArrayType* AsPackedArrayType();
    XCUnpackedArrayType* AsUnpackedArrayType();
    XCStructUnionType* AsStructType();
    XCStructUnionType* AsUnionType();
    XCStructUnionType* AsStructUnionType();
    XCEnumType* AsEnumType();
    XCTypeAlias* AsTypeAliasType();
    XCNetTypeAlias* AsNetTypeAlias();
    XCRefType* AsRefType();
    XCUnelaboratedType* AsUnelaboratedType();

 public:
    /// CastToXXX() APIs
    XCDesign* CastToDesign();
    XCLibrary* CastToLibrary();
    XCScope* CastToScope();
    XCStmt* CastToStmt();
    XCExpr* CastToExpr();
    XCType* CastToType();

    /// for scope
    XCModule* CastToModule();
    XCUdp* CastToUDP();
    XCPackage* CastToPackage();
    XCPackage* CastToUnitPackage();
    XCPackage* CastToStdPackage();
    XCModport* CastToModport();
    XCProduction* CastToProduction();
    XCProgram* CastToProgram();
    XCProgram* CastToAnonymousProgram();
    XCConfiguration* CastToConfiguration();
    XCAnonymousScope* CastToAnonymousScope();
    XCInterface* CastToInterface();
    XCBlock* CastToBlock();
    XCClass* CastToClass();
    XCFunc* CastToFunction();
    XCTask* CastToTask();
    XCDPIFunc* CastToDPIFunc();
    XCDPITask* CastToDPITask();
    XCClockingBlock* CastToClocking();
    XCCoverGroup* CastToCoverGroup();
    XCCoverSpec* CastToCoverSpec();
    XCLabelScope* CastToLabelScope();
    XCLet* CastToLet();
    XCProperty* CastToProperty();
    XCSeqProp* CastToSeqProp();
    XCSequence* CastToSequence();
    XCSpecify* CastToSpecify();
    XCStructUnionScope* CastToStructUnionScope();
    XCRandSequenceRule* CastToRandSequenceRule();

    /// for misc node
    XCStrength* CastToStrength();
    XCProcess* CastToProcess();
    XCContAssign* CastToContAssign();
    XCInst* CastToInst();
    XCGateInst* CastToGateInst();
    XCTable* CastToTable();
    XCImport* CastToImport();
    XCCaseItem* CastToCaseItem();
    XCCaseOperatorItem* CastToCaseOperatorItem();
    XCClockingSigDir* CastToClockingSigDir();
    XCClockingSigDecl* CastToClockingSigDecl();
    XCDefaultDisableIff* CastToDisableIff();
    XCAttrSpec* CastToAttrSpec();
    XCAttrInstance* CastToAttrInstance();
    XCComment* CastToComment();
    XCConstraint* CastToConstraint();
    XCCoverOption* CastToCoverOption();
    XCPathDecl* CastToPathDecl();
    XCPath* CastToPath();
    XCSystemTimingCheck* CastToSystemTimingCheck();
    XCPulseControl* CastToPulseControl();
    XCPathPulsePorts* CastToPathPulsePorts();
    XCBaseSig* CastToBaseSig();
    XCNet* CastToNet();
    XCVar* CastToVar();
    XCParam* CastToParam();
    XCConfigRule* CastToConfigRule();
    XCInstanceConfig* CastToInstanceConfig();
    XCCellConfig* CastToCellConfig();
    XCDefaultConfig* CastToDefaultConfig();
    XCUseClause* CastToUseClause();
    XCNetAlias* CastToNetAlias();

    /// fot stmt
    XCBeginEnd* CastToBeginEndStmt();
    XCForkJoin* CastToForkJoinStmt();
    XCAssign* CastToAssignStmt();
    XCDeAssign* CastToDeAssignStmt();
    XCBlockingAssign* CastToBlockingAssignStmt();
    XCNonBlockingAssign* CastToNonBlockingAssignStmt();
    XCIfElse* CastToIfElseStmt();
    XCCase* CastToCaseStmt();
    XCReturn* CastToReturnStmt();
    XCBreak* CastToBreakStmt();
    XCContinue* CastToContinueStmt();
    XCDelayControl* CastToDelayControlStmt();
    XCEventControl* CastToEventControlStmt();
    XCEventTrigger* CastToEventTriggerStmt();
    XCTaskCall* CastToTaskCallStmt();
    experimental::XCTaskCallV2* CastToTaskCallV2Stmt();
    XCSysTaskCall* CastToSysTaskCallStmt();
    XCSelectedTaskCall* CastToSelectedTaskCallStmt();
    XCEmpty* CastToEmptyStmt();
    XCWait* CastToWaitStmt();
    XCDisable* CastToDisableStmt();
    XCAssertion* CastToAssertionStmt();
    XCForce* CastToForceStmt();
    XCRelease* CastToReleaseStmt();
    XCArrayMethodCall* CastToArrayMethodCall();
    XCInlineCstStmt* CastToInlineCstStmt();
    XCWith* CastToWithStmt();
    XCWaitOrder* CastToWaitOrderStmt();
    XCRandSequence* CastToRandSequenceStmt();
    XCLoop* CastToLoopStmt();
    XCDoWhile* CastToDoWhile();
    XCFor* CastToFor();
    XCForeach* CastToForeach();
    XCForever* CastToForever();
    XCRepeat* CastToRepeat();
    XCWhile* CastToWhile();
    XCImmediateAssertion* CastToImmediateAssertionStmt();
    XCConcurrentAssertion* CastToConcurrentAssertionStmt();

    /// for expr node
    XCAggrSel* CastToAggrSel();
    XCAssignmentPattern* CastToAssignmentPattern();
    XCAsterisk* CastToAsterisk();
    XCBinary* CastToBinary();
    XCBuiltInMethodName* CastToBuiltInMethodName();
    XCCaseOperator* CastToCaseOperator();
    XCCast* CastToCast();
    XCClassObjectNew* CastToClassObjectNew();
    XCClockedSequence* CastToClockedSequence();
    XCConcat* CastToConcat();
    XCConstruct* CastToConstruct();
    XCControlExpr* CastToControlExpr();
    XCCoverBin* CastToCoverBin();
    XCCoverBinValue* CastToCoverBinValue();
    XCCoverGroupNew* CastToCoverGroupNew();
    XCCoverOptionKeyword* CastToCoverOptionKeyword();
    XCCstCondExpr* CastToCstCondExpr();
    XCCstExprSet* CastToCstExprSet();
    XCCstForeachExpr* CastToCstForeachExpr();
    XCDefaultBinValue* CastToDefaultBinValue();
    XCDistExpr* CastToDistExpr();
    XCDollar* CastToDollar();
    XCDynamicArrayNew* CastToDynamicArrayNew();
    XCEventExpr* CastToEventExpr();
    XCFunctionCall* CastToFunctionCall();
    experimental::XCFunctionCallV2* CastToFunctionCallV2();
    XCIndexedExpr* CastToIndexedExpr();
    XCInlineCstExpr* CastToInlineCstExpr();
    XCIntVal* CastToIntVal();
    XCKeywordExpr* CastToKeywordExpr();
    XCLetCall* CastToLetCall();
    XCLiteral* CastToLiteral();
    XCMinTypMaxExpr* CastToMinTypMaxExpr();
    XCMultiAssignmentPattern* CastToMultiAssignmentPattern();
    XCMultiConcat* CastToMultiConcat();
    XCNull* CastToNull();
    XCOpenRangeBinValue* CastToOpenRangeBinValue();
    XCPathPulse* CastToPathPulse();
    XCPatternKeyVal* CastToPatternKeyVal();
    XCPort* CastToPort();
    XCPortConnect* CastToPortConnect();
    XCRadixVal* CastToRadixVal();
    XCRange* CastToRange();
    XCRealVal* CastToRealVal();
    XCRefExpr* CastToRefExpr();
    XCScopeName* CastToScopeName();
    XCSelectBinValue* CastToSelectBinValue();
    XCSelectCondition* CastToSelectCondition();
    XCSelectedName* CastToSelectedName();
    experimental::XCSelectedNameV2* CastToSelectedNameV2();
    experimental::XCScopeNameV2* CastToScopeNameV2();
    XCSeqPropCall* CastToSeqPropCall();
    XCSequenceConcat* CastToSequenceConcat();
    XCSequenceExpr* CastToSequenceExpr();
    XCSolveBefore* CastToSolveBefore();
    XCStreamingConcat* CastToStreamingConcat();
    XCStringVal* CastToStringVal();
    XCSysFunctionCall* CastToSysFunctionCall();
    XCTernary* CastToTernary();
    XCTimeLiteral* CastToTimeLiteral();
    XCTimingCheckEvent* CastToTimingCheckEvent();
    XCTransBinValue* CastToTransBinValue();
    XCTransRangeList* CastToTransRangeList();
    XCTransSet* CastToTransSet();
    XCTypeOperator* CastToTypeOperator();
    XCUnary* CastToUnary();
    XCWith* CastToWith();
    XCWithExpr* CastToWithExpr();
    XCXmr* CastToXmr();

    /// for type
    XCBuiltInType* CastToBuiltInType();
    XCNetType* CastToNetType();
    XCPackedArrayType* CastToPackedArrayType();
    XCUnpackedArrayType* CastToUnpackedArrayType();
    XCStructUnionType* CastToStructType();
    XCStructUnionType* CastToUnionType();
    XCStructUnionType* CastToStructUnionType();
    XCEnumType* CastToEnumType();
    XCTypeAlias* CastToTypeAliasType();
    XCRefType* CastToRefType();
    XCUnelaboratedType* CastToUnelaboratedType();

 public:
    /// get verilog string of this node.
    XCString GetPrettyPrintedString() const;
    /// get source location of this node
    const xcu::sourcel::SourceL& GetLoc() const;
    /// get source location of this node.
    xcu::sourcel::SourceL& GetLoc();
    /// set source location of this node.
    void SetLoc(xcu::sourcel::SourceL location);

    XCExpr* GetAttribute(STRING::StrID attr_name) const;
    void AddAttribute(STRING::StrID attr_name, XCExpr* value, unsigned add_into_last_attr_inst = 0,
                      unsigned overwrite_existing_attr = 0);
    void AddAttrInstance(XCAttrInstance* attr_inst, unsigned overwrite_existing_attr);

    const XCVector<XCAttrInstance*>& GetAttrInstances() const;  /// get the list of XCAttrInstance* for this node
    void AddAttrInstances(const XCVector<XCAttrInstance*>& attr_insts);
    void DeleteAttrInstances() const;

 public:
    /// get name of current node.
    virtual const STRING::StrID& GetName() const;
    virtual STRING::StrID GetVerilogIdentifier() const;
    /// get the scope that contains this node.
    virtual XCScope* GetUpperScope() const;
    virtual XCScope* GetUpperNamedScope() const;
    /// get the module which containing this node.
    virtual XCModule * GetContainingModule() const;
    virtual void SetQualifier(token_type qualifier);

 public:
    static void PrintScopeTree(XCNode* node, const xcdb::XCString& fname);
    static void DumpToFile(XCNode* node, const xcdb::XCString& fname);
    static const XCString& PrintVerilogIdentifier(const STRING::StrID& id_name);  /// for escaped name.

 public:
    /// pretty print the node
    static XCString PrintToken(token_type tk);
    static XCString PrintDirection(token_type dir);

 public:
    // for replace
    virtual unsigned ReplaceNode(XCNode* o, XCNode* n, unsigned delete_old = true);
    virtual unsigned ReplaceType(XCType* o, XCType* n, unsigned delete_old = true);
    virtual unsigned ReplaceExpr(XCExpr* o, XCExpr* n, unsigned delete_old = true);
    virtual unsigned ReplaceEventExpr(XCEventExpr* o, XCEventExpr* n,
                                      unsigned delete_old = true);
    virtual unsigned ReplaceStmt(XCStmt* o, XCStmt* n, unsigned delete_old = true);
    virtual unsigned ReplaceSig(XCBaseSig* o, XCBaseSig* n, unsigned delete_old = true);
    virtual unsigned ReplaceParam(XCParam* o, XCParam* n, unsigned delete_old = true);
    virtual unsigned ReplaceTypeAlias(XCTypeAlias* o, XCTypeAlias* n, unsigned delete_old = true);
    virtual unsigned ReplaceNetTypeAlias(XCNetTypeAlias* o, XCNetTypeAlias* n, unsigned delete_old = true);
    virtual unsigned ReplaceConstraint(XCConstraint* o, XCConstraint* n, unsigned delete_old = true);
    virtual unsigned ReplacePort(XCPort* o, XCPort* n, unsigned delete_old = true);
    virtual unsigned ReplaceNetAlias(XCNetAlias* o, XCNetAlias* n, unsigned delete_old = true);
    virtual unsigned ReplaceModport(XCModport* o, XCModport* n, unsigned delete_old = true);
    virtual unsigned ReplaceContAssign(XCContAssign* o, XCContAssign* n, unsigned delete_old = true);
    virtual unsigned ReplaceFunc(XCFunc* o, XCFunc* n, unsigned delete_old = true);
    virtual unsigned ReplaceTask(XCTask* o, XCTask* n, unsigned delete_old = true);
    virtual unsigned ReplaceLet(XCLet* o, XCLet* n, unsigned delete_old = true);
    virtual unsigned ReplaceLetCall(XCLetCall* o, XCLetCall* n, unsigned delete_old = true);
    virtual unsigned ReplaceSeqProp(XCSeqProp* o, XCSeqProp* n, unsigned delete_old = true);
    virtual unsigned ReplaceClass(XCClass* o, XCClass* n, unsigned delete_old = true);
    virtual unsigned ReplaceClockingBlock(XCClockingBlock* o, XCClockingBlock* n, unsigned delete_old = true);
    virtual unsigned ReplaceProcess(XCProcess* o, XCProcess* n, unsigned delete_old = true);
    virtual unsigned ReplaceAssertion(XCAssertion* o, XCAssertion* n, unsigned delete_old = true);
    virtual unsigned ReplaceInst(XCInst* o, XCInst* n, unsigned delete_old = true);
    virtual unsigned ReplaceGateInst(XCGateInst* o, XCGateInst* n, unsigned delete_old = true);
    virtual unsigned ReplaceUdpInst(XCInst* o, XCInst* n, unsigned delete_old = true);
    virtual unsigned ReplaceSelfInst(XCInst* o, XCInst* n, unsigned delete_old = true);
    virtual unsigned ReplaceStrength(XCStrength* o, XCStrength* n, unsigned delete_old = true);
    virtual unsigned ReplaceDelay(XCExpr* o, XCExpr* n, unsigned delete_old = true);
    virtual unsigned ReplaceControl(XCControlExpr* o, XCControlExpr* n, unsigned delete_old = true);
    virtual unsigned ReplaceClockingItem(XCNode* o, XCNode* n, unsigned delete_old = true);
    virtual unsigned ReplaceClockingDir(XCClockingSigDir* o, XCClockingSigDir* n, unsigned delete_old = true);
    virtual unsigned ReplaceCaseItem(XCCaseItem* o, XCCaseItem* n, unsigned delete_old = true);
    virtual unsigned ReplaceCaseItem(XCCaseOperatorItem* o, XCCaseOperatorItem* n, unsigned delete_old = true);
    virtual unsigned ReplacePropExpr(XCExpr* o, XCExpr* n,
                                     unsigned delete_old = true);
    virtual unsigned ReplaceTable(XCTable* o, XCTable* n, unsigned delete_old = true);
    virtual unsigned ReplaceXCSelectedName(XCSelectedName* o, XCSelectedName* n, unsigned delete_old = true);
    virtual unsigned ReplaceRange(XCRange* o, XCRange* n, unsigned delete_old = true);
    virtual unsigned ReplacePortConnect(XCPortConnect* o, XCPortConnect* n, unsigned delete_old = true);
    virtual unsigned ReplaceAttrSpec(XCAttrSpec* o, XCAttrSpec* n, unsigned delete_old = true);
    virtual unsigned ReplaceLib(XCLibrary* o, XCLibrary* n, unsigned delete_old = true);
    virtual unsigned ReplaceModule(XCModule* o, XCModule* n, unsigned delete_old = true);
    virtual unsigned ReplacePathDecl(XCPathDecl* o, XCPathDecl* n, unsigned delete_old = true);
    virtual unsigned ReplacePath(XCPath* o, XCPath* n, unsigned delete_old = true);
    virtual unsigned ReplaceSystemTimingCheck(XCSystemTimingCheck* o, XCSystemTimingCheck* n,
                                              unsigned delete_old = true);
    virtual unsigned ReplacePulseControl(XCPulseControl* o, XCPulseControl* n, unsigned delete_old = true);
    virtual unsigned ReplaceTimingCheckEvent(XCTimingCheckEvent* o, XCTimingCheckEvent* n, unsigned delete_old = true);
    virtual unsigned ReplaceCoverGroup(XCCoverGroup* o, XCCoverGroup* n, unsigned delete_old = true);
    virtual unsigned ReplaceCoverSpec(XCCoverSpec* o, XCCoverSpec* n, unsigned delete_old = true);
    virtual unsigned ReplaceCoverOption(XCCoverOption* o, XCCoverOption* n, unsigned delete_old = true);
    virtual unsigned ReplaceCoverOptionKeyword(XCCoverOptionKeyword* o, XCCoverOptionKeyword* n
                                               , unsigned delete_old = true);
    virtual unsigned ReplaceCoverBin(XCCoverBin* o, XCCoverBin* n, unsigned delete_old = true);
    virtual unsigned ReplaceBinRange(XCRange* o, XCRange* n, unsigned delete_old = true);
    virtual unsigned ReplaceBinValue(XCCoverBinValue* o, XCCoverBinValue* n, unsigned delete_old = true);
    virtual unsigned ReplaceRandSequenceRule(XCRandSequenceRule* o, XCRandSequenceRule* n, unsigned delete_old = true);
    virtual unsigned ReplaceProdution(XCProduction* o, XCProduction* n, unsigned delete_old = true);

 public:
    static unsigned unamed_blk_cnt_;
    static bool dump_more_details_;
    static bool skip_dump_attributes_;
    static bool dump_necessary_comment_;
    static bool disable_driver_load_check_;  // disable driver load info check
                                             // dummy name, just for GetName() return const STRING::StrID &
    static STRING::StrID dummy_name_;
    static bool cls_su_mem_dla_;               // enable analyze class/struct/union member driver load
    static bool disable_driver_load_analyze_;  // disable driver load analyze
    static bool no_collect_gen_info;           // flag to control collect/translate generate block/var info.
    static bool no_delete_design_;             // disable de-constructor of XCDesign
    static bool xcdb_legacy_destructor_;       // delete ast tree use node destructor functions
    static bool enable_glp_dump_;              // enable lowpower internal stuff dumping
    static bool no_escape_id;                  // avoid escape name exist in module/inst name, etc.
    static bool disable_module_split_xmr_;     // disable module split xmr replace
    static bool module_split_delete_mod_;      // display module deleted in module split
    static bool uncompressed_db_;              // save uncompressed data for xcdb
    static bool xcdb_seri_diag_;               // dump log info for xcdb save load
    static bool xcdb_seri_check_;              // module signature check of xcdb serializer
    static bool xcdb_mp_leak_check;            // temp variable for xcdb using mempry pool leak, remove it later
    static bool xcdb_no_release_mem;           // skip the destruction of XCDesign, frontend::Driver and do not release
                                               // the buffer in GZofstream, to improve GA performance
    static bool xcdb_seri_pool_;               // save xcdb by pool

    /// for dump
    static bool dump_to_json_file_;
    static bool dump_by_module_;
    static bool dump_by_compilation_unit_;
    static bool dump_by_library_;
    /// end for dump

    static bool ignore_loc_in_equality_op_;

 public:
    virtual XCNodeImpl* GetImpl() = 0;
    virtual const XCNodeImpl* GetImpl() const = 0;

    /************ internal use only ************/
 public:
    virtual void f_73400a1c(std::ostream& arg1, int arg2 = 0) const;
    virtual XCNode* f_73bd8e69(XCCopyMap& arg1);
    XCNode* f_cbdf40e9(XCScope* arg1, bool arg2 = true, bool arg3 = false);
    virtual unsigned long f_63d84289() const;
    virtual double f_a4b58d85(bool arg1 = false) const = 0;
    virtual c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const;
    bool f_ef808cd9() const;
    xcu::sourcel::SourceL& f_ee2cb3da(xcu::sourcel::SourceL& arg1);
    void f_c2355272(const XCVector<XCAttrInstance*>& arg1);
    const XCVector<XCComment*>& f_3b5b2853() const;
    void f_d7cf5286(const XCVector<XCComment*>& arg1);
    void f_fbd16f34() const;
    void f_4d61fec7(XCGenerateInfo* arg1);
    virtual XCNode * f_f881e1d4() const;
    virtual XCGenerateInfo* f_bbabf958() const;
    [[noreturn]] virtual const XCHashSet<XCNode*>& f_ee982db5() const;
    virtual void f_57a0937b(unsigned arg1, bool arg2);
    virtual bool f_f0ab87ff(unsigned arg1) const;
    virtual void f_8b1bd190(int arg1);
    virtual int f_95d46225() const;
    virtual unsigned f_f5c981a6(XCVector<const XCScope*>& arg1, bool arg2 = false) const;
    virtual XCModule* f_b977286c() const;
    virtual const XCNode* f_4ad9e862() const;
    static XCString f_01e46e95(int arg1);
    static void f_ab67375a(XCString& arg1, xcu::sourcel::SourceL& arg2);
    static void f_01a11327(const XCHashMap<unsigned, double>& arg1);
    static void f_27a11b0b();
    static const XCHashMap<const XCString, XCList<xcu::sourcel::SourceL>> &f_ee2cb3da();
    static void f_23192adb(XCNode * arg1, XCNode * arg2);
    unsigned f_64917633(const XCHashMap<XCNode *, XCNode *> &old2new);
    unsigned f_27311bbf(XCNode * arg1, XCNode * arg2);
    [[nodiscard]] XCVector<XCNode*> f_d655cd16() const;

 protected:
    virtual void f_2bda48d5(XCVector<XCNode*> &nodes) const {
        xunreachable("todo");
    }
};  // class XCNode

bool operator==(const XCNode& lhs, const XCNode& rhs);
bool operator!=(const XCNode& lhs, const XCNode& rhs);
}  // namespace frontend::xcdb

```

### 📄 xc_number.h (2.4 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include "ast/node/xc_adapt.h"
#include "rbs/model.h"

namespace frontend::xcdb {
/// 4-state scalar value
enum scalar4_t { SCALAR4_0 = 0, SCALAR4_1 = 1, SCALAR4_Z = 2, SCALAR4_X = 3 };

inline char ToChar(scalar4_t scalar) {return "01zx"[scalar];}

/**
 * \brief A sequence of 4-state scalar value.
 * \details This class represents scalar values collected into vectors. The
 * vector values can be accessed individually, or treated as a
 * unit. in any case, the elements of the vector are addressed from
 * zero(LSB) to size-1(MSB).
 */
class XCVector4 final {
 public:
    explicit XCVector4(unsigned size);
    XCVector4() = default;

    ~XCVector4();

    // Get the number of scalars
    unsigned GetSize() const {
        return size_;
    }

    long GetVal() const {
        if (size_ > BITS_PER_WORD) {
            if (bbits_ptr_) {
                return *bbits_ptr_ ? 0 : static_cast<long>(*abits_ptr_);
            }
        }
        return bbits_val_ ? 0 : static_cast<long>(abits_val_);
    }

    /// Get the scalar at the specified address
    /// \note If the address is out of range, the return value is undefined.
    scalar4_t GetScalar(unsigned idx) const;

    /// Set the scalar at the specified address
    void SetScalar(unsigned idx, scalar4_t val);

    /// Convert to a string representing the vector value
    XCString ToString() const;

 public:
    bool operator==(XCVector4 const &other) const;
    bool operator!=(XCVector4 const &other) const;

 private:
    void AllocateWords();

 private:
    // Number of scalar4_t bits that can be shoved into a word.
    enum { BITS_PER_WORD = 8 * sizeof(unsigned long) };

    // Values in the XCVector4 are stored split across two
    // arrays. For each bit in the vector, there is an abit and a
    // bbit. the encoding of a XCVector4 is:
    //
    //         abit bbit
    //         ---- ----
    // SCALAR4_0    0    0   (Note that for SCALAR4_0 and SCALAR4_1, the bbit
    // SCALAR4_1    1    0    value is 0. This makes detecting XZ fast.)
    // SCALAR4_X    1    1
    // SCALAR4_Z    0    1

    unsigned size_;
    union {
        unsigned long abits_val_;
        unsigned long* abits_ptr_;
    };
    union {
        unsigned long bbits_val_;
        unsigned long* bbits_ptr_;
    };

    RBS_OBJECT_NF(XCVector4, 0, void);
};

inline XCString ToString(const XCVector4 &vec) {return vec.ToString();}
}  // namespace frontend::xcdb

```

### 📄 xc_scope.h (90.7 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include <utility>
#include <functional>
#include <iostream>
#include "ast/node/xc_fwd.h"
#include "ast/node/xc_adapt.h"
#include "ast/token/xc_token.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_misc.h"
#include "ast/node/xc_config.h"
#include "strid/StrIDMap.hpp"
#include "misc/AssertUtil.h"
#include "xcutil/container/x_ordered_hash.h"

namespace frontend::xcdb {

/// XCScope models SV language-element that defines a scope.
class XCScope : public XCNode {
 protected:
    virtual ~XCScope() = default;

 public:
    XCScope *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    //======== apis for make or add new nodes ========//
    virtual XCProcess *MakeProcess(token_type type, XCStmt *stmt, xcu::sourcel::SourceL loc);
    virtual XCBaseSig *MakeBaseSig(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc,
                                   unsigned position = 0);
    virtual XCVar *MakeVar(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc, unsigned position = 0);
    virtual XCNet *MakeNet(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc, unsigned position = 0);

    virtual XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token,
                               const xcu::sourcel::SourceL &loc, bool used_as_enum_id = false);
    virtual XCParam *MakeParamPort(XCType *type, const STRING::StrID &name, token_type token,
                                   xcu::sourcel::SourceL loc);
    virtual XCClass *MakeClass(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCCoverGroup *MakeCoverGroup(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCCoverOption *MakeCoverOption(xcdb::XCCoverOption::mem_identifier mem_id, XCExpr *value,
                                           xcu::sourcel::SourceL loc);
    virtual XCCoverSpec *MakeCoverSpec(const STRING::StrID &name, token_type type, xcu::sourcel::SourceL loc);
    virtual XCSpecify *MakeSpecify(xcu::sourcel::SourceL loc);
    virtual XCPathDecl *MakePathDecl(bool ifnone, xcu::sourcel::SourceL loc);
    virtual XCSystemTimingCheck *MakeSystemTimingCheck(xcu::sourcel::SourceL loc);
    virtual XCPulseControl *MakePulseControl(xcu::sourcel::SourceL loc);
    virtual XCClockingBlock *MakeClockingBlock(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc);
    virtual XCNetTypeAlias *MakeNetTypeAlias(const STRING::StrID &name, XCType *target_type,
                                             XCFunc *func, xcu::sourcel::SourceL loc);
    virtual XCContAssign *MakeContAssign(XCExpr *left, XCExpr *right, xcu::sourcel::SourceL loc);
    virtual XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCProperty *MakeProperty(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCSequence *MakeSequence(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCFunc *MakeFunc(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc);
    virtual XCTask *MakeTask(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc);
    virtual XCInst *MakeInst(const STRING::StrID &name, XCModule *master, xcu::sourcel::SourceL loc);
    virtual XCGateInst *MakeGateInst(XCVector<XCExpr *> terminals, xcu::sourcel::SourceL loc, xcdb::token_type type);
    virtual XCInst *MakeUdpInst(const STRING::StrID &name, XCUdp *master, xcu::sourcel::SourceL loc);
    virtual XCBlock *MakeBlock(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCLabelScope *MakeLabelScope(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCAnonymousScope *MakeXCAnonymousScope(xcu::sourcel::SourceL loc);
    virtual XCConstraint *MakeConstraint(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCModport *MakeModport(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCProduction *MakeProduction(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCRandSequenceRule *MakeRandSequenceRule(xcu::sourcel::SourceL loc);
    virtual XCLet *MakeLet(const STRING::StrID &name, xcu::sourcel::SourceL loc);
    virtual XCStructUnionScope *MakeStructUnionScope(const xcu::sourcel::SourceL &loc, bool is_struct, bool is_packed,
                                                     bool is_tagged, bool is_sign);

    //======== apis for add spec node ========//
    void AddSubItem(XCNode *item);     // add a sub-item which can be a *property* of the scope
    virtual void AddHeadImportDecl(XCImport *i);
    void AddImportDecl(XCImport *i);
    virtual void AddDisableIffDecl(XCDefaultDisableIff *d);
    virtual void AddBaseSig(XCBaseSig *sig);
    virtual void AddParam(XCParam *param);
    virtual void AddFunc(XCFunc *func);
    virtual void AddFuncs(const XCList<XCFunc *> &funcs);
    virtual void AddTask(XCTask *task);
    virtual void AddTasks(const XCList<XCTask *> &tasks);
    virtual void AddClass(XCClass *cls);
    virtual void AddLet(XCLet *let);
    virtual void AddLets(const XCList<XCLet *> &lets);
    virtual void AddTypeAlias(XCTypeAlias *ta);
    virtual void AddStructUnionScope(XCStructUnionScope *su);

    //======== apis for remove spec node ========//
    unsigned RemoveSubItem(XCNode *item, bool is_delete = true);
    virtual unsigned RemoveProcess(XCProcess *process, bool is_delete = true);
    virtual unsigned RemoveBaseSig(XCBaseSig * sig, bool is_delete = true);
    virtual unsigned RemoveBaseSig(STRING::StrID sig, bool is_delete = true);
    virtual unsigned RemoveParam(XCParam * param, bool is_delete = true);
    virtual unsigned RemoveParam(STRING::StrID param, bool is_delete = true);
    virtual unsigned RemoveParamPort(XCParam * param, bool is_delete = true);
    virtual unsigned RemoveParamPort(STRING::StrID param_port_name, bool is_delete = true);
    virtual unsigned RemoveClass(frontend::xcdb::XCClass *xc_class, bool is_delete = true);
    virtual unsigned RemoveClockingBlock(STRING::StrID cb_name, bool is_delete = true);
    virtual unsigned RemoveTypeAlias(XCTypeAlias* type, bool is_delete = true);
    virtual unsigned RemoveNetTypeAlias(XCNetTypeAlias* type, bool is_delete = true);
    virtual unsigned RemoveContAssign(XCContAssign *ca, bool is_delete = true);
    virtual unsigned RemoveContAssign(XCConstIter<XCContAssign *> iter, bool is_delete = true);
    virtual unsigned RemoveContAssignIf(std::function<bool(XCContAssign *)> f, bool is_delete = true);
    virtual unsigned RemovePort(STRING::StrID port_name, bool is_delete = true);
    virtual unsigned RemovePort(XCPort* port, bool is_delete = true);
    virtual unsigned RemoveFunc(STRING::StrID func_name, bool is_delete = true);
    virtual unsigned RemoveFunc(XCFunc *func, bool is_delete = true);
    virtual unsigned RemoveTask(STRING::StrID task_name, bool is_delete = true);
    virtual unsigned RemoveTask(XCTask *task, bool is_delete = true);
    virtual unsigned RemoveInst(STRING::StrID inst_name, bool is_delete = true);
    virtual unsigned RemoveInst(XCInst *inst, bool is_delete = true);
    virtual unsigned RemoveGateInst(XCGateInst *gate_inst, bool is_delete = true);
    virtual unsigned RemoveUdpInst(XCInst *udp_inst, bool is_delete = true);
    virtual void RemoveSelfInst(XCInst *xc_inst, bool is_delete = true);
    virtual unsigned RemoveBlock(XCBlock *blk_scope, bool is_del_assoc_stmt = false, bool is_delete = true);
    virtual unsigned RemoveLet(XCLet *let, bool is_delete = true);
    virtual unsigned RemoveStructUnionScope(XCStructUnionScope *item, bool is_delete = true);
    virtual unsigned RemoveOtherItem(XCNode *item, bool is_delete = true);

    // ================apis for ResetXXXX()====================== //
    virtual void ResetTypeAlias(bool is_delete = true);

    //======== apis for IsXXXX() ========//
    bool IsScope() const override;
    virtual bool IsLoopScope() const;                      /// for XCAnonymousScope
    virtual bool IsExprScope() const;                      /// for XCAnonymousScope
    virtual bool IsBlockTransparent() const;               /// for XCBlock.
    virtual bool IsClassMember() const;                    /// for XCFunc, XCTask
    virtual bool IsStaticElaborated() const;               /// for XCModule, XCClass
    virtual void SetIsStaticElaborated(bool flag = true);  /// for XCModule, XCClass

    //======== apis for scope tree ========//
    /// get root node of this scope in the scope tree
    XCScope *GetRoot();
    /// get upper scope of this scope
    XCScope *GetUpperScope() const override;
    /// set upper scope of this scope
    void SetUpperScope(XCScope *parent);
    /// get children scopes of this scope
    const XCOrderedHash<XCScope *> &GetChildrenScope() const;
    /// get all symbols declared in this scope
    const XCHashMap<STRING::StrID, XCNode *, STRING::StrIDHash> &GetSymbolTable() const;
    /// check if there is sym in this scope
    bool HasSymbol(const STRING::StrID &sym);

    //======== apis for getter/setter ========//
    /// get scope name
    const STRING::StrID &GetName() const override;
    /// set scope name
    virtual void SetName(const STRING::StrID &name);
    /// set scope life time, e.g. automatic, static
    void SetLifetime(token_type lifetime);
    /// get scope life time, e.g. automatic, static
    token_type GetLifetime() const;

    /// get signals of this scope
    virtual const XCVector<XCBaseSig *> &GetSigs();
    /// erase the signal of this scope
    virtual XCVecIter<XCBaseSig *> EraseBaseSig(XCVecConstIter<XCBaseSig *> iterator, bool is_delete = true);
    /// insert a new signal at position
    virtual XCVecIter<XCBaseSig *> InsertBaseSig(XCVecConstIter<XCBaseSig *> position, XCBaseSig *sig);
    /// pop the last signal
    virtual void PopBackBaseSig(bool is_delete = true);

    /// get port of this scope, e.g. inouts/outputs of a scope
    virtual const XCVector<XCPort *> &GetPorts();
    /// add a port to this scope in the front or the back
    virtual unsigned AddPort(XCPort *port, bool is_insert_to_first = false);
    /// insert a new port at position
    virtual XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port);
    /// insert new ports at position
    virtual XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                                 XCVecConstIter<XCPort *> last);
    /// erase the port
    virtual XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true);
    /// clear all recorded ports
    virtual void ResetPorts(bool is_delete = true);

    /// insert a new continuous assign at position
    virtual XCIter<XCContAssign *> InsertAssign(XCConstIter<XCContAssign *> position, XCContAssign *assign);
    /// erase the XXX
    virtual XCIter<XCContAssign *> EraseContAssign(XCConstIter<XCContAssign *> position, bool is_delete = true);
    virtual XCIter<XCImport *> EraseImport(XCConstIter<XCImport *> position, bool is_delete = true);
    virtual XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true);
    virtual XCIter<XCParam *> EraseParamPort(XCConstIter<XCParam *> iterator, bool is_delete = true);
    virtual XCIter<XCCoverGroup *> EraseCoverGroup(XCConstIter<XCCoverGroup *> iterator, bool is_delete = true);
    virtual XCIter<XCSpecify *> EraseSpecify(XCConstIter<XCSpecify *> iterator, bool is_delete = true);
    virtual XCIter<XCFunc *> EraseFunc(XCConstIter<XCFunc *> iterator, bool is_delete = true);
    virtual XCIter<XCTask *> EraseTask(XCConstIter<XCTask *> iterator, bool is_delete = true);
    virtual XCIter<XCClass *> EraseClass(XCConstIter<XCClass *> iterator, bool is_delete = true);
    virtual XCIter<XCClockingBlock *> EraseClockingBlock(XCConstIter<XCClockingBlock *> iterator,
                                                              bool is_delete = true);
    virtual XCIter<XCProcess *> EraseProcess(XCConstIter<XCProcess *> iterator, bool is_delete = true);
    virtual XCIter<XCModport *> EraseModportDecl(XCConstIter<XCModport *> iterator, bool is_delete = true);
    virtual XCIter<XCTypeAlias *> InsertTypeAlias(XCConstIter<XCTypeAlias *> position, XCTypeAlias* type);

    /// get XXX under this scope
    virtual const XCList<XCParam *> &GetParameters();
    virtual const XCList<XCParam *> &GetParamPorts();
    virtual const XCList<XCContAssign *> &GetContAssigns();
    virtual const XCList<XCFunc *> &GetFuncs();
    virtual const XCList<XCCoverGroup *> &GetCoverGroups();
    virtual const XCList<XCSpecify *> &GetSpecifys();
    virtual const XCList<XCLet *> &GetLets();
    virtual const XCList<XCTask *> &GetTasks();
    virtual const XCList<XCSeqProp *> &GetSeqProps();
    virtual const XCList<XCClass *> &GetClasses();
    virtual const XCList<XCClockingBlock *> &GetClockingBlocks();
    virtual const XCList<XCTypeAlias *> &GetTypeAlias();
    virtual const XCList<XCNetTypeAlias *> &GetNetTypeAlias();
    virtual const XCList<XCProcess *> &GetProcesses();
    virtual const XCList<XCAssertion *> &GetAssertions();
    virtual const XCList<XCInst *> &GetInsts();
    virtual const XCList<XCGateInst *> &GetGateInsts();
    virtual const XCList<XCInst *> &GetUdpInsts();
    virtual const XCSet<XCInst *> &GetSelfInsts();
    virtual const XCList<XCImport *> &GetImportDecls();
    virtual const XCList<XCDefaultDisableIff *> &GetDefaultDisableIffs();
    virtual const XCList<XCModport *> &GetModportDecls();
    virtual const XCList<XCModule *> &GetNestedModules();
    const XCList<XCNode *> GetDecls();

    /// get specific member
    virtual XCPort *GetPort(unsigned index) const;
    virtual XCPort *GetPort(const STRING::StrID &name) const;
    virtual XCBaseSig *GetSig(const STRING::StrID &name) const;
    virtual XCInst *GetInst(const STRING::StrID &name) const;
    virtual XCTable *GetTable() const;
    /// set UDP table
    virtual void SetTable(XCTable *table, bool delete_old = true);

    //======== iterator for members ========//
    virtual XCVecConstIter<XCPort *> PortBegin() const;
    virtual XCVecConstIter<XCPort *> PortEnd() const;
    virtual XCConstIter<XCParam *> ParamBegin() const;
    virtual XCConstIter<XCParam *> ParamEnd() const;
    virtual XCConstIter<XCParam *> ParamPortBegin() const;
    virtual XCConstIter<XCParam *> ParamPortEnd() const;
    virtual XCVecConstIter<XCBaseSig *> VarBegin() const;
    virtual XCVecConstIter<XCBaseSig *> VarEnd() const;
    virtual XCConstIter<XCContAssign *> ContAssignBegin() const;
    virtual XCConstIter<XCContAssign *> ContAssignEnd() const;
    virtual XCConstIter<XCFunc *> FuncBegin() const;
    virtual XCConstIter<XCFunc *> FuncEnd() const;
    virtual XCConstIter<XCTask *> TaskBegin() const;
    virtual XCConstIter<XCTask *> TaskEnd() const;
    virtual XCConstIter<XCCoverGroup *> CoverGroupBegin() const;
    virtual XCConstIter<XCCoverGroup *> CoverGroupEnd() const;
    virtual XCConstIter<XCSeqProp *> SeqPropBegin() const;
    virtual XCConstIter<XCSeqProp *> SeqPropEnd() const;
    virtual XCConstIter<XCClass *> ClassBegin() const;
    virtual XCConstIter<XCClass *> ClassEnd() const;
    virtual XCConstIter<XCClockingBlock *> ClockingBlockBegin() const;
    virtual XCConstIter<XCClockingBlock *> ClockingBlockEnd() const;
    virtual XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    virtual XCConstIter<XCTypeAlias *> TypeAliasEnd() const;
    virtual XCConstIter<XCNetTypeAlias *> NetTypeAliasBegin() const;
    virtual XCConstIter<XCNetTypeAlias *> NetTypeAliasEnd() const;
    virtual XCConstIter<XCProcess *> ProcessBegin() const;
    virtual XCConstIter<XCProcess *> ProcessEnd() const;
    virtual XCConstIter<XCInst *> InstBegin() const;
    virtual XCConstIter<XCInst *> InstEnd() const;
    virtual XCConstIter<XCGateInst *> GateInstBegin() const;
    virtual XCConstIter<XCGateInst *> GateInstEnd() const;
    virtual XCConstIter<XCInst *> SelfInstBegin() const;
    virtual XCConstIter<XCInst *> SelfInstEnd() const;
    virtual XCConstIter<XCImport *> ImportBegin() const;
    virtual XCConstIter<XCImport *> ImportEnd() const;
    virtual XCConstIter<XCModport *> ModportBegin() const;
    virtual XCConstIter<XCModport *> ModportEnd() const;

    /// replace old nodes "o" with "n"
    virtual unsigned ReplaceSig(XCBaseSig *o, XCBaseSig *n, unsigned delete_old = true);
    /// clear all recorded signals
    virtual void ResetSigs(bool is_delete = true);

    //======== utility apis ========//
    /// generate unique name
    STRING::StrID GenerateUniqueSymbolName(const std::string &prefix);
    /// find one object by name in this very scope OR import scope OR upper scope
    XCNode *Find(const STRING::StrID &name);
    /// find one object by name in this very scope
    XCNode *FindLocal(const STRING::StrID &name);
    /// find one object ny name in base class, used for class
    virtual XCNode *FindInBaseClass(const STRING::StrID &name, bool find_local = true);
    /// find one object ny name in import package
    XCNode *FindInPackage(const STRING::StrID &name, bool find_local = true);

    void SetQualifier(token_type qualifier) override;
    STRING::StrID GetVerilogIdentifier() const override;
    bool GetQualifier(token_type qualifier) const;

 public:
    //======== static apis ========//
    // print contents of xc_scope and its children to os by depth
    static void PrintScopeHierarchy(XCScope *xc_scope, unsigned depth = 0, std::ostream &os = std::cout);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    unsigned long GetSignatureHierPath() const;
    virtual double f_a4b58d85(bool arg1 = false) const;
    XCScope *f_73bd8e69(XCCopyMap& arg1) override;
    void f_91894bf5(XCNode* arg1, XCScope* arg2);
    XCNode *f_f881e1d4() const override;
    XCModule *f_b977286c() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<scope_uflag_size> f_bbf1daf2() const;
    void f_8b1bd190(int arg1) override;
    int f_95d46225() const override;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
    unsigned f_f5c981a6(XCVector<const XCScope*>& arg1, bool arg2 = false) const override;
    XCGenerateInfo *f_bbabf958() const override;
    const XCHashSet<XCNode *> &f_ee982db5() const override;
};  // class XCScope

/// XCModule - This is the class represent module in verilog/sverilog.
/// it also represent the base of some other design element:
///     checker, configuration, interface, package, primitive, program
class XCModule : public XCScope {
 protected:
    virtual ~XCModule() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    void Dump(std::ostream &os, int lv) const override;
    XCModule *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    //======== create member nodes ========//
    XCProcess *MakeProcess(token_type type, XCStmt *stmt, xcu::sourcel::SourceL loc) override;
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCParam *MakeParamPort(XCType *type, const STRING::StrID &name, token_type token,
                           xcu::sourcel::SourceL loc) override;
    XCClass *MakeClass(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCCoverGroup *MakeCoverGroup(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCSpecify *MakeSpecify(xcu::sourcel::SourceL loc) override;
    XCClockingBlock *MakeClockingBlock(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;
    XCNetTypeAlias *MakeNetTypeAlias(const STRING::StrID &name, XCType *target_type,
                                     XCFunc* func, xcu::sourcel::SourceL loc) override;
    XCContAssign *MakeContAssign(XCExpr *left, XCExpr *right, xcu::sourcel::SourceL loc) override;
    XCProperty *MakeProperty(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCSequence *MakeSequence(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCFunc *MakeFunc(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCTask *MakeTask(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCInst *MakeInst(const STRING::StrID &name, XCModule *master, xcu::sourcel::SourceL loc) override;
    XCGateInst *MakeGateInst(XCVector<XCExpr *> terminals, xcu::sourcel::SourceL loc, xcdb::token_type type) override;
    XCInst *MakeUdpInst(const STRING::StrID &name, XCUdp *master, xcu::sourcel::SourceL loc) override;
    XCLet *MakeLet(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;

    /// clear all recorded xxx
    void ResetImportDecls(bool is_delete = true);
    void ResetTypeAlias(bool is_delete = true) final;
    void ResetNetTypeAlias();
    void ResetParameters(bool is_delete = true);
    void ResetParamPorts(bool is_delete = true);
    void ResetNestedModules(bool is_delete = true);
    void ResetClasses(bool is_delete = true);
    void ResetDefaultDisableIffs(bool is_delete = true);
    void ResetClockingBlocks(bool is_delete = true);
    void ResetSpecifys(bool is_delete = true);
    void ResetFuncs(bool is_delete = true);
    void ResetTasks(bool is_delete = true);
    void ResetSeqProps(bool is_delete = true);
    void ResetInsts(bool is_delete = true);
    void ResetGateInsts(bool is_delete = true);
    void ResetUdpInsts(bool is_delete = true);
    void ResetAssertions(bool is_delete = true);
    void ResetOtherItems(bool is_delete = true);
    void ResetCoverGroups(bool is_delete = true);
    void ResetContAssigns(bool is_delete = true);
    void ResetProcesses(bool is_delete = true);
    void ResetLets(bool is_delete = true);
    void ResetSelfInsts();

 public:
    bool IsModule() const override;
    /// get specific token, e.g. get "kTK_MODULE" for XCModule
    virtual token_type GetToken() const;
    /// check if this module contains no item
    virtual bool IsEmpty() const;

    /// No Need To Pay Attention
    bool IsFromYDir() const;
    /// No Need To Pay Attention
    bool IsFromVFile() const;
    /// No Need To Pay Attention
    bool IsStaticElaborated() const override;
    /// No Need To Pay Attention
    void SetIsStaticElaborated(bool flag = true) override;
    /// No Need To Pay Attention
    bool IsCompileAsBlackbox() const;
    /// No Need To Pay Attention
    void SetIsCompileAsBlackbox(bool flag = false);
    /// No Need To Pay Attention
    bool IsCellDefine() const;
    /// No Need To Pay Attention
    void SetIsCellDefine(bool flag = true);

    /// check if this module is the top module
    unsigned IsTopModule() const;

    /// No Need To Pay Attention
    unsigned long GetModId() const;
    /// No Need To Pay Attention
    void SetModId(unsigned long id);

    /// check if this module is extern module
    unsigned IsExtern() const;
    void SetExtern(bool flag);

    /// set name of this module
    void SetName(const STRING::StrID &name) override;
    /// No Need To Pay Attention
    const STRING::StrID &GetOrigName() const;
    /// No Need To Pay Attention
    void SetOrigName(STRING::StrID n);
    /// No Need To Pay Attention
    void SetCompilationUnit(XCModule* cu);
    /// No Need To Pay Attention
    XCModule* GetCompilationUnit() const;
    /// No Need To Pay Attention
    STRING::StrID GetVerilogIdentifier() const override;
    /// No Need To Pay Attention
    STRING::StrID GetVerilogIdentifierAfterElab() const;

    /// get the library that owns this module
    XCLibrary *GetParentLibrary() const;
    void SetParentLibrary(XCLibrary *lib);

    /// No Need To Pay Attention
    unsigned IsDCWrapperModule(void) const;
    /// No Need To Pay Attention
    void SetDCWrapperModule(unsigned flag);
    /// No Need To Pay Attention
    unsigned IsDCDummyModule(void) const;
    /// No Need To Pay Attention
    void SetDCDummyModule(unsigned flag);
    /// No Need To Pay Attention
    unsigned IsIntfReferencedByVI() const;
    /// No Need To Pay Attention
    void SetIntfReferencedByVI(unsigned flag);

 public:
    /// No Need To Pay Attention
    bool HasAnsiPorts() const;
    /// No Need To Pay Attention
    bool HasInterfacePorts() const;

 public:
    /// get/add/remove/clear
    const XCList<XCParam *> &GetParameters() override;
    void AddParam(XCParam *param) override;
    XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) final;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(STRING::StrID param_port_name, bool is_delete = true) final;
    XCConstIter<XCParam *> ParamBegin() const;
    XCConstIter<XCParam *> ParamEnd() const;

    const XCList<XCParam *> &GetParamPorts() override;
    XCIter<XCParam *> EraseParamPort(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    XCConstIter<XCParam *> ParamPortBegin() const;
    XCConstIter<XCParam *> ParamPortEnd() const;

    const XCList<XCFunc *> &GetFuncs() override;
    void AddFunc(XCFunc *func) override;
    void AddFuncs(const XCList<XCFunc *> &funcs) override;
    unsigned RemoveFunc(XCFunc *func, bool is_delete = true) override;
    XCIter<XCFunc *> EraseFunc(XCConstIter<XCFunc *> iterator, bool is_delete = true) final;
    XCConstIter<XCFunc *> FuncBegin() const;
    XCConstIter<XCFunc *> FuncEnd() const;

    const XCList<XCTask *> &GetTasks() override;
    void AddTask(XCTask *task) override;
    void AddTasks(const XCList<XCTask *> &tasks) override;
    unsigned RemoveTask(XCTask *task, bool is_delete = true) override;
    XCIter<XCTask *> EraseTask(XCConstIter<XCTask *> iterator, bool is_delete = true) final;
    XCConstIter<XCTask *> TaskBegin() const;
    XCConstIter<XCTask *> TaskEnd() const;

    const XCVector<XCPort *> &GetPorts() override;
    XCPort *GetPort(unsigned index) const override;  /// Get the port at given position starting from 0
    XCPort *GetPort(const STRING::StrID &name) const override;
    unsigned RemovePort(XCPort* port, bool is_delete = true) override;
    unsigned RemovePort(STRING::StrID port, bool is_delete = true) override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;
    int GetChildInstIndex(XCInst *xc_inst);  // Get index of instances instantiated in this module
    int GetPortIndex(XCPort *xc_port, bool only_out_port = false);
    int GetRefPortIndex(XCPort *xc_port);
    XCVecConstIter<XCPort *> PortBegin() const;
    XCVecConstIter<XCPort *> PortEnd() const;

    const XCList<XCProcess *> &GetProcesses() override;
    void AppendProcess(XCProcess *process);
    unsigned RemoveProcess(XCProcess *process, bool is_delete = true) override;
    XCIter<XCProcess *> EraseProcess(XCConstIter<XCProcess *> iterator, bool is_delete = true) final;
    /* if block_name is empty, return the first unnamed-blocked process
     * if proc_token is given, only find the spec type process (always, always_comb, initial, always_latch, always_ff)
     * */
    const XCProcess *GetProcessWithNamedBlock(const XCString &block_name, token_type proc_token = kTK_UNDEF);
    XCConstIter<XCProcess *> ProcessBegin() const;
    XCConstIter<XCProcess *> ProcessEnd() const;
    /// No Need To Pay Attention
    const XCVector<xcu::sourcel::SourceL> &GetDisabledGenScopeLocs();
    XCVecConstIter<xcu::sourcel::SourceL> DisabledGenScopeLocBegin() const;
    XCVecConstIter<xcu::sourcel::SourceL> DisabledGenScopeLocEnd() const;
    void InsertDisabledGenScopeLoc(xcu::sourcel::SourceL loc);

    /// No Need To Pay Attention
    const XCList<XCImport *> &GetImportDecls();
    /// No Need To Pay Attention
    const XCList<XCImport *> &GetHeaderImportDecls();
    void AddHeadImportDecl(XCImport *i) override;
    XCConstIter<XCImport *> HeaderImportBegin() const;
    XCConstIter<XCImport *> HeaderImportEnd() const;
    XCIter<XCImport *> EraseHeaderImport(XCConstIter<XCImport *> position, bool is_delete = true);

    const XCList<XCDefaultDisableIff *> &GetDefaultDisableIffs() override;
    void AddDisableIffDecl(XCDefaultDisableIff *d) override;
    XCConstIter<XCDefaultDisableIff *> DDIffBegin() const;
    XCConstIter<XCDefaultDisableIff *> DDIffEnd() const;

    /// get instances instantiated in this module
    const XCList<XCInst *> &GetInsts() override;
    XCInst *GetInst(const STRING::StrID &name) const override;
    unsigned RemoveInst(XCInst *inst, bool is_delete = true) override;
    XCIter<XCInst *> EraseInst(XCConstIter<XCInst *> pos, bool is_delete = true);
    XCConstIter<XCInst *> InstBegin() const;
    XCConstIter<XCInst *> InstEnd() const;

    const XCList<XCGateInst *> &GetGateInsts() override;
    unsigned RemoveGateInst(XCGateInst *gate_inst, bool is_delete = true) override;
    XCIter<XCGateInst *> EraseGateInst(XCConstIter<XCGateInst *> iter, bool is_delete = true);
    XCConstIter<XCGateInst *> GateInstBegin() const;
    XCConstIter<XCGateInst *> GateInstEnd() const;

    const XCList<XCInst *> &GetUdpInsts() override;
    unsigned RemoveUdpInst(XCInst *udp_inst, bool is_delete = true) override;
    XCIter<XCInst *> EraseUdpInst(XCConstIter<XCInst *> iter, bool is_delete = true);
    XCConstIter<XCInst *> UdpInstBegin() const;
    XCConstIter<XCInst *> UdpInstEnd() const;

    const XCList<XCAssertion *> &GetAssertions() override;
    void AppendAssertion(XCAssertion *assertion);
    void RemoveAssertion(XCAssertion *assertion, bool is_delete = true);
    XCIter<XCAssertion *> EraseAssertion(XCConstIter<XCAssertion *> iter, bool is_delete = true);
    XCConstIter<XCAssertion *> AssertionBegin() const;
    XCConstIter<XCAssertion *> AssertionEnd() const;

    /// get continuous assigns in this module
    const XCList<XCContAssign *> &GetContAssigns() override;
    unsigned int RemoveContAssign(XCContAssign *ca, bool is_delete = true) override;
    unsigned int RemoveContAssign(XCConstIter<XCContAssign *> iter, bool is_delete = true) override;
    unsigned int RemoveContAssignIf(std::function<bool(XCContAssign *)> f, bool is_delete = true) override;
    XCIter<XCContAssign *> InsertAssign(XCConstIter<XCContAssign *> position, XCContAssign *assign) override;
    XCIter<XCContAssign *> EraseContAssign(XCConstIter<XCContAssign *> position, bool is_delete = true) override;
    XCConstIter<XCContAssign *> ContAssignBegin() const;
    XCConstIter<XCContAssign *> ContAssignEnd() const;

    const XCList<XCModule *> &GetNestedModules() override;
    void AppendNestedModule(XCModule *mod);
    void RemoveNestedModule(XCModule *mod, bool is_delete = true);
    XCConstIter<XCModule *> NestedModsBegin() const;
    XCConstIter<XCModule *> NestedModsEnd() const;

    const XCVector<XCNetAlias *> &GetNetAliases();
    void AddNetAlias(XCNetAlias *net_alias);
    void RemoveNetAlias(XCNetAlias *net_alias, bool is_delete = true);

    const XCList<XCClockingBlock *> &GetClockingBlocks() override;
    XCClockingBlock *GetDefaultClockingBlock();
    XCIter<XCClockingBlock *> EraseClockingBlock(XCConstIter<XCClockingBlock *> iterator,
                                                      bool is_delete = true) final;
    XCConstIter<XCClockingBlock *> ClockingBlockBegin() const;
    XCConstIter<XCClockingBlock *> ClockingBlockEnd() const;

    const XCList<XCClass *> &GetClasses() override;
    void AddClass(XCClass *cls) override;
    unsigned RemoveClass(frontend::xcdb::XCClass *xc_class, bool is_delete = true) override;
    XCIter<XCClass *> EraseClass(XCConstIter<XCClass *> iterator, bool is_delete = true) override;
    XCConstIter<XCClass *> ClassBegin() const;
    XCConstIter<XCClass *> ClassEnd() const;

    const XCList<XCCoverGroup *> &GetCoverGroups() override;
    XCIter<XCCoverGroup *> EraseCoverGroup(XCConstIter<XCCoverGroup *> iterator, bool is_delete = true) override;

    const XCList<XCSpecify *> &GetSpecifys() override;
    XCIter<XCSpecify *> EraseSpecify(XCConstIter<XCSpecify *> iterator, bool is_delete = true) final;

    const XCList<XCLet *> &GetLets() override;
    void AddLet(XCLet *let) override;
    void AddLets(const XCList<XCLet *> &lets) override;
    unsigned RemoveLet(XCLet *let, bool is_delete = true) override;

    const XCList<XCSeqProp *> &GetSeqProps() override;
    XCConstIter<XCSeqProp *> SeqPropBegin() const;
    XCConstIter<XCSeqProp *> SeqPropEnd() const;

    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;
    void AddTypeAlias(XCTypeAlias *ta) override;
    unsigned RemoveTypeAlias(XCTypeAlias* type, bool is_delete = true) override;
    XCIter<XCTypeAlias *> InsertTypeAlias(XCConstIter<XCTypeAlias *> position, XCTypeAlias* type) override;

    const XCList<XCNetTypeAlias *> &GetNetTypeAlias() override;
    XCConstIter<XCNetTypeAlias *> NetTypeAliasBegin() const;
    XCConstIter<XCNetTypeAlias *> NetTypeAliasEnd() const;
    unsigned RemoveNetTypeAlias(XCNetTypeAlias *type, bool is_delete = true) override;

    XCConstIter<XCModport *> ModportBegin() const override;
    XCConstIter<XCModport *> ModportEnd() const override;

    XCConstIter<XCCoverGroup *> CoverGroupBegin() const override;
    XCConstIter<XCCoverGroup *> CoverGroupEnd() const override;

    const XCList<XCNode *> &GetOtherItems();
    void AddOtherItems(XCNode *node);
    unsigned RemoveOtherItem(XCNode *item, bool is_delete = true) override;

    const XCSet<XCInst *> &GetSelfInsts() override;
    void AppendSelfInst(XCInst *xc_inst);
    void RemoveSelfInst(XCInst *xc_inst, bool is_delete = true);
    XCSet<XCInst *>::const_iterator GetSelfInstBegin() const;
    XCSet<XCInst *>::const_iterator GetSelfInstEnd() const;

 public:
    /// for replace
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceNetAlias(XCNetAlias *o, XCNetAlias *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceContAssign(XCContAssign *o, XCContAssign *n, unsigned delete_old = true) override;
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;
    unsigned ReplaceLet(XCLet *o, XCLet *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverGroup(XCCoverGroup *o, XCCoverGroup *n, unsigned delete_old = true) override;
    unsigned ReplaceTask(XCTask *o, XCTask *n, unsigned delete_old = true) override;
    unsigned ReplaceSeqProp(XCSeqProp *o, XCSeqProp *n, unsigned delete_old = true) override;
    unsigned ReplaceClass(XCClass *o, XCClass *n, unsigned delete_old = true) override;
    unsigned ReplaceClockingBlock(XCClockingBlock *o, XCClockingBlock *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;
    unsigned ReplaceNetTypeAlias(XCNetTypeAlias *o, XCNetTypeAlias *n, unsigned delete_old = true) override;
    unsigned ReplaceProcess(XCProcess *o, XCProcess *n, unsigned delete_old = true) override;
    unsigned ReplaceAssertion(XCAssertion *o, XCAssertion *n, unsigned delete_old = true) override;
    unsigned ReplaceInst(XCInst *o, XCInst *n, unsigned delete_old = true) override;
    unsigned ReplaceGateInst(XCGateInst *o, XCGateInst *n, unsigned delete_old = true) override;
    unsigned ReplaceUdpInst(XCInst *o, XCInst *n, unsigned delete_old = true) override;
    unsigned ReplaceSelfInst(XCInst *o, XCInst *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCModule *f_73bd8e69(XCCopyMap& arg1) override;
    virtual double f_a4b58d85(bool arg1 = false) const;
    unsigned long f_63d84289() const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCString f_c0506fb2() const;
    void f_91e54f44(XCString t);
    XCString f_b9825ab5() const;
    void f_298f4168(XCString t);
    void f_33dec8bb(XCGenerateInfo *gen_info);
    XCGenerateInfo *f_c30b46e8(const XCString &name);
    unsigned f_d0742c04(XCGenerateInfo *gen_info, bool is_delete = true);
};  // class XCModule

class XCPackage : public XCModule {
 protected:
    virtual ~XCPackage() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    XCPackage *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPackage() const override;
    token_type GetToken() const override;
    bool IsUnitPackage() const override;
    bool IsStdPackage() const override;
    bool IsUPFPackage() const override;
    bool IsEmpty() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCPackage
class XCCompilationUnit : public XCPackage {
 protected:
    virtual ~XCCompilationUnit() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCCompilationUnit *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    token_type GetToken() const override;
    bool IsUnitPackage() const override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const override;
};  // class XCCompilationUnit

class XCProgram : public XCModule {
 protected:
    virtual ~XCProgram() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCProgram *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsProgram() const override;
    token_type GetToken() const final;
    bool IsAnonymousProgram() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
};  // class XCProgram

class XCUdp : public XCModule {
 protected:
    virtual ~XCUdp() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCUdp *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsUDP() const override;
    token_type GetToken() const final;

    XCTable *GetTable() const override;
    void SetTable(XCTable *table, bool delete_old = true) override;

 public:
    unsigned ReplaceTable(XCTable *o, XCTable *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    XCUdp *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCUdp

class XCConfiguration : public XCModule {
 protected:
    virtual ~XCConfiguration() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCConfiguration *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsConfiguration() const override;
    token_type GetToken() const final;
    /// No Need To Pay Attention
    const XCVector<XCExpr *> &GetTopModuleNames();
    /// No Need To Pay Attention
    void GetDesignModules(XCVector<XCModule *> &design_mods, XCDesign *xc_design);
    /// No Need To Pay Attention
    const XCVector<XCModule *> &GetDesignModules();
    /// No Need To Pay Attention
    void AddDesignModules(XCModule *node);
    /// No Need To Pay Attention
    void AddTopModuleName(XCExpr *top_mod_name);
    /// No Need To Pay Attention
    const XCVector<XCConfigRule *> &GetConfigRules();
    /// No Need To Pay Attention
    void AddConfigRule(XCConfigRule *rule);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCConfiguration *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCConfiguration

/// XCModport - SV modport used in interface
class XCModport : public XCScope {
 protected:
    virtual ~XCModport() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCModport *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsModport() const override;

    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCPort *GetPort(unsigned index) const override;
    const XCVector<XCPort *> &GetPorts() override;
    unsigned RemovePort(XCPort* port, bool is_delete = true) override;
    unsigned RemovePort(STRING::StrID port, bool is_delete = true) override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;
    XCVecConstIter<XCPort *> PortBegin() const override;
    XCVecConstIter<XCPort *> PortEnd() const override;

 public:
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCModport *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCModport

class XCInterface : public XCModule {
 protected:
    virtual ~XCInterface() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCInterface *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsInterface() const override;
    token_type GetToken() const final;

    XCModport *MakeModport(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    const XCList<XCModport *> &GetModportDecls() override;
    XCIter<XCModport *> EraseModportDecl(XCConstIter<XCModport *> iterator, bool is_delete = true) final;
    void ResetModports(bool is_delete = true);
    XCConstIter<XCModport *> ModportBegin() const override;
    XCConstIter<XCModport *> ModportEnd() const override;

 public:
    unsigned ReplaceModport(XCModport *o, XCModport *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    XCInterface *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCInterface

class XCClass : public XCScope {
 protected:
    virtual ~XCClass() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCClass *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

    XCNode *FindInBaseClass(const STRING::StrID &name, bool find_local = true) override;

 public:
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCParam *MakeParamPort(XCType *type, const STRING::StrID &name, token_type token,
                           xcu::sourcel::SourceL loc) override;
    XCFunc *MakeFunc(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCTask *MakeTask(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCClass *MakeClass(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCCoverGroup *MakeCoverGroup(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;
    XCConstraint *MakeConstraint(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;

    /// apis for add spec node
    void AddParam(XCParam *param) override;
    void AddFunc(XCFunc *func) override;
    void AddFuncs(const XCList<XCFunc *> &funcs) override;
    void AddTask(XCTask *task) override;
    void AddTasks(const XCList<XCTask *> &tasks) override;
    void AddOtherItems(XCNode *node);

    /// apis for remove spec node
    unsigned RemoveFunc(XCFunc *func, bool is_delete = true) override;
    unsigned RemoveTask(XCTask *task, bool is_delete = true) override;
    unsigned RemoveOtherItem(XCNode *item, bool is_delete = true) override;
    unsigned RemoveClass(frontend::xcdb::XCClass *xc_class, bool is_delete = true) override;
    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) final;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(STRING::StrID param_port_name, bool is_delete = true) final;
    unsigned RemoveTypeAlias(XCTypeAlias* type, bool is_delete = true) override;

    /// apis for reset
    void ResetTypeAlias(bool is_delete = true) final;

    bool IsClass() const override;
    bool IsStaticElaborated() const override;
    void SetIsStaticElaborated(bool flag = true) override;
    void SetVirtualClass(bool flag);
    bool IsVirtualClass() const;
    void SetInterfaceClass(bool flag);
    bool IsInterfaceClass() const;
    void SetHasStaticMembers(bool flag);
    bool HasStaticMembers() const;
    void SetIsInstantiated(bool flag);
    bool IsInstantiated() const;

    STRING::StrID GetVerilogIdentifier() const override;
    STRING::StrID GetVerilogIdentifierAfterElab() const;

    XCExpr *GetExtendsExpr();
    XCClass *GetBaseClass();

    void SetExtendsExpr(XCExpr *extends_expr);
    void AddInterfaceClass(XCExpr *inf_class);

    const STRING::StrID &GetOrigName() const;
    void SetOrigName(STRING::StrID n);

    XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    XCIter<XCParam *> EraseParamPort(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    XCIter<XCCoverGroup *> EraseCoverGroup(XCConstIter<XCCoverGroup *> iterator, bool is_delete = true) final;
    XCIter<XCFunc *> EraseFunc(XCConstIter<XCFunc *> iterator, bool is_delete = true) final;
    XCIter<XCTask *> EraseTask(XCConstIter<XCTask *> iterator, bool is_delete = true) final;
    XCIter<XCClass *> EraseClass(XCConstIter<XCClass *> iterator, bool is_delete = true) final;

    const XCList<XCParam *> &GetParameters() override;
    const XCList<XCParam *> &GetParamPorts() override;
    const XCList<XCFunc *> &GetFuncs() override;
    const XCList<XCCoverGroup *> &GetCoverGroups() override;
    const XCList<XCTask *> &GetTasks() override;
    const XCList<XCClass *> &GetClasses() override;
    const XCList<XCExpr *> &GetInterClasses();
    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    const XCList<XCConstraint *> &GetConstraints();
    const XCList<XCNode *> &GetOtherItems() const;
    XCFunc *GetNewFunction();

    XCConstIter<XCParam *> ParamBegin() const;
    XCConstIter<XCParam *> ParamEnd() const;

    XCConstIter<XCParam *> ParamPortBegin() const;
    XCConstIter<XCParam *> ParamPortEnd() const;

    XCConstIter<XCFunc *> FuncBegin() const;
    XCConstIter<XCFunc *> FuncEnd() const;

    XCConstIter<XCTask *> TaskBegin() const;
    XCConstIter<XCTask *> TaskEnd() const;

    XCConstIter<XCCoverGroup *> CoverGroupBegin() const final;
    XCConstIter<XCCoverGroup *> CoverGroupEnd() const final;

    XCConstIter<XCClass *> ClassBegin() const;
    XCConstIter<XCClass *> ClassEnd() const;

    XCConstIter<XCExpr *> InterfaceClassBegin() const;
    XCConstIter<XCExpr *> InterfaceClassEnd() const;

    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceClass(XCClass *o, XCClass *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverGroup(XCCoverGroup *o, XCCoverGroup *n, unsigned delete_old = true) override;
    unsigned ReplaceTask(XCTask *o, XCTask *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;
    unsigned ReplaceConstraint(XCConstraint *o, XCConstraint *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCClass *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCClass

/// No Need To Pay Attention
class XCCoverGroup : public XCScope {
 protected:
    virtual ~XCCoverGroup() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCoverGroup *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCFunc *MakeFunc(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCCoverOption *MakeCoverOption(xcdb::XCCoverOption::mem_identifier mem_id, XCExpr *value,
                                   xcu::sourcel::SourceL loc) override;
    XCCoverSpec *MakeCoverSpec(const STRING::StrID &name, token_type type, xcu::sourcel::SourceL loc) override;

 public:
    bool IsCoverGroup() const override;

    XCEventExpr *GetCoverageEvent() const;
    void SetCoverageEvent(XCEventExpr *event_expr);
    void SetSampleFunction(XCFunc *func);
    XCFunc *GetSampleFunction() const;
    const XCVector<XCCoverOption *> &GetOptions();  // Return array of coverage option items
    bool GetIsEmbeddedCovergroup();

    XCPort *GetPort(unsigned index) const override;

    const XCVector<XCPort *> &GetPorts() override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;

    const XCVector<XCCoverSpec *> &GetSpecs();      // Return array of coverage spec items
    XCVecIter<XCCoverSpec *> InsertCoverSpec(XCVecConstIter<XCCoverSpec *> cover_spec_iter, STRING::StrID name,
                                                  token_type type, xcu::sourcel::SourceL loc);
    XCVecIter<XCCoverSpec *> EraseCoverSpec(XCVecConstIter<XCCoverSpec *> iter, bool is_delete = true);

    XCVecConstIter<XCPort *> PortBegin() const override;
    XCVecConstIter<XCPort *> PortEnd() const override;

    XCVecConstIter<XCCoverSpec *> CoverSpecBegin() const;
    XCVecConstIter<XCCoverSpec *> CoverSpecEnd() const;

 public:
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceEventExpr(XCEventExpr *o, XCEventExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverSpec(XCCoverSpec *o, XCCoverSpec *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverOption(XCCoverOption *o, XCCoverOption *n, unsigned delete_old = true) override;
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCCoverGroup *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCoverGroup

/// No Need To Pay Attention
class XCCoverSpec : public XCScope {
 protected:
    virtual ~XCCoverSpec() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCoverSpec *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCCoverOption *MakeCoverOption(xcdb::XCCoverOption::mem_identifier mem_id, XCExpr *value,
                                   xcu::sourcel::SourceL loc);
    XCCoverBin *MakeCoverBin(const STRING::StrID &name, token_type wildcard, token_type bins_keyword,
                             token_type bin_token, xcu::sourcel::SourceL loc);
    XCFunc *MakeFunc(const STRING::StrID &name, bool isDPI, xcu::sourcel::SourceL loc) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;

    /// apis for add spec node
    void AddFunc(XCFunc *func) override;
    void AddFuncs(const XCList<XCFunc *> &funcs) override;

    /// apis for remove spec node
    unsigned RemoveFunc(XCFunc *func, bool is_delete = true) override;

 public:
    bool IsCoverSpec() const override;
    bool IsCoverPoint() const;
    bool IsCoverCross() const;

    // Accessor methods
    token_type GetBinType() const;  // Type of coverage point or cross

    // Get coverpoint specific expression (array size = 1) for coverpoint or coverpoint list for cross
    const XCVector<XCExpr *> &GetPointList();
    void SetPointList(XCVector<XCExpr *> &point_list);

    XCExpr *GetIffExpression() const;
    void SetIffExpression(XCExpr *iff_expr);

    const XCVector<XCCoverBin *> &GetBins() const;
    void SetBins(XCVector<XCCoverBin *> &bins);

    const XCVector<XCCoverOption *> &GetOptions() const;
    void SetOptions(XCVector<XCCoverOption *> &option);

    const XCList<XCFunc *> &GetFuncs() override;
    XCIter<XCFunc *> EraseFunc(XCConstIter<XCFunc *> iterator, bool is_delete = true) final;

    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;
    void ResetTypeAlias(bool is_delete = true) final;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverBin(XCCoverBin *o, XCCoverBin *n, unsigned delete_old = true) override;
    unsigned ReplaceFunc(XCFunc *o, XCFunc *n, unsigned delete_old = true) override;
    unsigned ReplaceCoverOption(XCCoverOption *o, XCCoverOption *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCCoverSpec *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCoverSpec

class XCClockingBlock : public XCScope {
 protected:
    virtual ~XCClockingBlock() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCClockingBlock *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCProperty *MakeProperty(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCSequence *MakeSequence(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCLet *MakeLet(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    void ResetClkingItems(bool is_delete = true);
    void AddLet(XCLet *let) override;
    void AddLets(const XCList<XCLet *> &lets) override;
    unsigned RemoveLet(XCLet *let, bool is_delete = true) override;
    void ResetLets(bool is_delete = true);

 public:
    bool IsClocking() const override;

    /// No Need To Pay Attention
    void SetGlobal();
    /// No Need To Pay Attention
    unsigned GetGlobal() const;

    /// No Need To Pay Attention
    void SetDefault();
    /// No Need To Pay Attention
    unsigned GetDefault() const;

    /// No Need To Pay Attention
    void SetModified();
    /// No Need To Pay Attention
    unsigned GetModified() const;
    /// No Need To Pay Attention
    void SetUsed();
    /// No Need To Pay Attention
    unsigned GetUsed() const;

    void SetClkingEvent(XCExpr *clking_evt);
    XCExpr *GetClkingEvent();

    void SetClkingItems(std::vector<XCNode *> clking_items);
    const XCVector<XCNode *> &GetClkingItems();
    void AppendClkingItem(XCNode *item);

    const XCList<XCLet *> &GetLets() override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceClockingItem(XCNode *o, XCNode *n, unsigned delete_old = true) override;
    unsigned ReplaceLet(XCLet *o, XCLet *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCClockingBlock *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCClockingBlock

/// No Need To Pay Attention
class XCSeqProp : public XCScope {
 protected:
    virtual ~XCSeqProp() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    void Dump(std::ostream &os, int lv) const override;
    XCSeqProp *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;

 public:
    bool IsSeqProp() const override;

    void SetSpec(XCExpr *spec);
    XCExpr *GetSpec();

    /// Get the port at given position starting from 0
    XCPort *GetPort(unsigned index) const override;
    const XCVector<XCPort *> &GetPorts() override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;

 public:
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
    void f_73400a1c(std::ostream&, int) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSeqProp

/// No Need To Pay Attention
class XCProperty : public XCSeqProp {
 protected:
    virtual ~XCProperty() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCProperty *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsProperty() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCProperty *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCProperty

/// No Need To Pay Attention
class XCSequence : public XCSeqProp {
 protected:
    virtual ~XCSequence() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSequence *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSequence() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCSequence *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCSequence

/// sv function
class XCFunc : public XCScope {
 protected:
    virtual ~XCFunc() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    void Dump(std::ostream &os, int lv) const override;
    void DumpExternDeclInClass(std::ostream &os, int lv) const;
    XCFunc *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;

    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) final;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(STRING::StrID param_port_name, bool is_delete = true) final;
    void AddParam(XCParam *param) override;
    void ResetSigs(bool is_delete = true) override;

 public:
    bool IsFunction() const override;

    XCPort *GetPort(unsigned index) const override;  // Get the port at given position starting from 0
    XCBaseSig *GetReturnVar() const;

    void SetCanBeConst(bool flag);
    bool CanBeConst() const;
    void SetIsStatic(bool flag);
    bool IsStatic() const;
    void SetIsPrivate(bool flag);
    bool IsPrivate() const;
    void SetIsProtected(bool flag);
    bool IsProtected() const;
    void SetIsLocal(bool flag);
    bool IsLocal() const;
    void SetIsClassMember(bool flag);
    bool IsClassMember() const override;
    /// check if it's function "new" of class
    bool IsClassNew() const;
    void SetIsPure(bool flag);
    bool IsPure() const;
    void SetIsVirtual(bool flag);
    bool IsVirtual() const;
    void SetExternDeclLoc(xcu::sourcel::SourceL location);
    xcu::sourcel::SourceL & GetExternDeclLoc();
    bool IsExtern() const;
    void SetIsProtoTypeTF(bool flag);
    bool IsProtoTypeTF() const;
    void SetRetType(XCType *ret_type, bool delete_old = true);
    XCType *GetRetType() const;

    /// get function body statements
    const XCList<XCStmt *> &GetStatements() const;
    void SetStatements(XCList<XCStmt *> stmts);
    void InsertStmt(XCStmt *stmt);
    XCIter<XCStmt *> InsertStmt(XCConstIter<XCStmt *> position, XCStmt *stmt);
    XCIter<XCStmt *> InsertStmts(XCConstIter<XCStmt *> position, XCConstIter<XCStmt *> first,
                                      XCConstIter<XCStmt *> last);
    XCIter<XCStmt *> EraseStmt(XCConstIter<XCStmt *> iterator, bool is_delete = true);
    void ResetStmts(bool is_delete = true);

    const XCVector<XCPort *> &GetPorts() override;
    unsigned RemovePort(XCPort* port, bool is_delete = true) override;
    unsigned RemovePort(STRING::StrID port, bool is_delete = true) override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;

    const XCList<XCParam *> &GetParameters() override;
    const XCList<XCParam *> &GetParamPorts() override;
    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    void ResetTypeAlias(bool is_delete = true) final;
    unsigned RemoveTypeAlias(XCTypeAlias *type, bool is_delete = true) override;

    XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    XCIter<XCParam *> EraseParamPort(XCConstIter<XCParam *> iterator, bool is_delete = true) final;

    /// No Need To Pay Attention
    void SetPrefixRef(XCRefExpr *ref);
    /// No Need To Pay Attention
    XCRefExpr *GetPrefixRef();

    /// return token of this function, e.g. kTK_SYS_CALL_XXX OR kTK_METHOD_XXX
    token_type GetFunctionType();
    void SetFunctionType(token_type type);

    XCVecConstIter<XCPort *> PortBegin() const;
    XCVecConstIter<XCPort *> PortEnd() const;

    XCConstIter<XCParam *> ParamBegin() const;
    XCConstIter<XCParam *> ParamEnd() const;

    XCConstIter<XCParam *> ParamPortBegin() const;
    XCConstIter<XCParam *> ParamPortEnd() const;

    XCConstIter<XCStmt *> StmtBegin() const;
    XCConstIter<XCStmt *> StmtEnd() const;

    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;

    /// get count of called only in func-call & task-call's api
    unsigned GetCalledCount();

    /// No Need To Pay Attention
    unsigned IsDCDummyFunc(void) const;
    /// No Need To Pay Attention
    void SetDCDummyFunc(unsigned flag);
    /// No Need To Pay Attention
    void SetIsDCXmrReferee(bool flag);
    /// No Need To Pay Attention
    bool IsDCXmrReferee();

 public:
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCFunc *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCFunc

/// No Need To Pay Attention
class XCDPIFunc : public XCFunc {
 protected:
    virtual ~XCDPIFunc() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDPIFunc *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDPIFunc() const override;

    void SetDPIType(token_type type);
    token_type GetDPIType() const;

    void SetDPISpecString(XCString spec);
    XCString GetDPISpecString() const;

    void SetDPIProperty(token_type property);
    token_type GetDPIProperty() const;

    void SetDPIIdentifier(STRING::StrID spec);
    STRING::StrID GetDPIIdentifier() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCDPIFunc *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCDPIFunc

/// sv task
class XCTask : public XCScope {
 protected:
    virtual ~XCTask() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) override;
    void Dump(std::ostream &os, int lv) const override;
    void DumpExternDeclInClass(std::ostream &os, int lv) const;
    XCTask *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;

    void AddParam(XCParam *param) override;
    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) final;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(XCParam * param, bool is_delete = true) final;
    unsigned RemoveParamPort(STRING::StrID param_port_name, bool is_delete = true) final;
    void ResetSigs(bool is_delete) override;

 public:
    bool IsTask() const override;

    /// Get the port at given position starting from 0
    XCPort *GetPort(unsigned index) const override;
    void SetIsContainDlyEvtCtrl(bool flag);
    bool IsContainDlyEvtCtrl() const;
    void SetIsStatic(bool flag);
    bool IsStatic() const;
    void SetIsPrivate(bool flag);
    bool IsPrivate() const;
    void SetIsProtected(bool flag);
    bool IsProtected() const;
    void SetIsLocal(bool flag);
    bool IsLocal() const;
    void SetIsClassMember(bool flag);
    bool IsClassMember() const override;
    void SetIsPure(bool flag);
    bool IsPure() const;
    void SetIsVirtual(bool flag);
    bool IsVirtual() const;
    void SetExternDeclLoc(xcu::sourcel::SourceL location);
    xcu::sourcel::SourceL & GetExternDeclLoc();
    bool IsExtern() const;
    void SetIsProtoTypeTF(bool flag);
    bool IsProtoTypeTF() const;

    /// get body statements
    const XCList<XCStmt *> &GetStatements() const;
    void InsertStmt(XCStmt *stmt);
    XCIter<XCStmt *> InsertStmt(XCConstIter<XCStmt *> position, XCStmt *stmt);
    XCIter<XCStmt *> InsertStmts(XCConstIter<XCStmt *> position, XCConstIter<XCStmt *> first,
                                      XCConstIter<XCStmt *> last);
    XCIter<XCStmt *> EraseStmt(XCConstIter<XCStmt *> iterator, bool is_delete = true);
    void ResetStmts(bool is_delete = true);

    const XCVector<XCPort *> &GetPorts() override;
    unsigned RemovePort(XCPort* port, bool is_delete = true) override;
    unsigned RemovePort(STRING::StrID port, bool is_delete = true) override;
    unsigned AddPort(XCPort *port, bool is_insert_to_first = false) override;
    XCVecIter<XCPort *> InsertPort(XCVecConstIter<XCPort *> position, XCPort *port) override;
    XCVecIter<XCPort *> InsertPorts(XCVecConstIter<XCPort *> position, XCVecConstIter<XCPort *> first,
                                         XCVecConstIter<XCPort *> last) override;
    XCVecIter<XCPort *> ErasePort(XCVecConstIter<XCPort *> iterator, bool is_delete = true) override;
    void ResetPorts(bool is_delete = true) final;

    const XCList<XCParam *> &GetParameters() override;
    const XCList<XCParam *> &GetParamPorts() override;
    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    void ResetTypeAlias(bool is_delete = true) final;
    unsigned RemoveTypeAlias(XCTypeAlias *type, bool is_delete = true) override;

    XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true) final;
    XCIter<XCParam *> EraseParamPort(XCConstIter<XCParam *> iterator, bool is_delete = true) final;

    void SetPrefixRef(XCRefExpr *ref);
    XCRefExpr *GetPrefixRef();

    XCVecConstIter<XCPort *> PortBegin() const;
    XCVecConstIter<XCPort *> PortEnd() const;

    XCConstIter<XCParam *> ParamBegin() const;
    XCConstIter<XCParam *> ParamEnd() const;

    XCConstIter<XCParam *> ParamPortBegin() const;
    XCConstIter<XCParam *> ParamPortEnd() const;

    XCConstIter<XCStmt *> StmtBegin() const;
    XCConstIter<XCStmt *> StmtEnd() const;

    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;

    /// get count of called only in func-call & task-call's api
    unsigned GetCalledCount();

    /// No Need To Pay Attention
    unsigned IsDCDummyTask(void);
    /// No Need To Pay Attention
    void SetDCDummyTask(unsigned flag);
    /// No Need To Pay Attention
    void SetIsDCXmrReferee(bool flag);
    /// No Need To Pay Attention
    bool IsDCXmrReferee();

 public:
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCTask *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCTask

/// No Need To Pay Attention
class XCDPITask : public XCTask {
 protected:
    virtual ~XCDPITask() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDPITask *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDPITask() const override;

    void SetDPIType(token_type type);
    token_type GetDPIType() const;

    void SetDPISpecString(XCString spec);
    XCString GetDPISpecString() const;

    void SetDPIProperty(token_type property);
    token_type GetDPIProperty() const;

    void SetDPIIdentifier(STRING::StrID spec);
    STRING::StrID GetDPIIdentifier() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCDPITask *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCDPITask

/// It models the scope defined by begin-end or fork-join
class XCBlock : public XCScope {
 protected:
    virtual ~XCBlock() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCBlock *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    // MakeProduction only if this block is associated with XCRandSequence
    XCProduction *MakeProduction(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCTypeAlias *MakeTypeAlias(const STRING::StrID &name, XCType *target_type, xcu::sourcel::SourceL loc) override;
    XCLet *MakeLet(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCVar *MakeVar(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc, unsigned position = 0) override;
    XCNet *MakeNet(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc, unsigned position = 0) override;

 public:
    bool IsBlock() const override;
    /// check if current statement if a loop
    bool IsLoopScope() const override;

    unsigned int RemoveBaseSig(STRING::StrID sig, bool is_delete) override;
    unsigned int RemoveBaseSig(XCBaseSig * sig, bool is_delete) override;
    void AddBaseSig(XCBaseSig *sig) override;
    XCVecIter<XCBaseSig *> EraseBaseSig(XCVecConstIter<XCBaseSig *> iterator, bool is_delete = true) override;
    XCVecIter<XCBaseSig *> InsertBaseSig(XCVecConstIter<XCBaseSig *> position, XCBaseSig *sig) override;
    void PopBackBaseSig(bool is_delete = true) override;
    void ResetSigs(bool is_delete) override;
    void AddLet(XCLet *let) override;
    void AddLets(const XCList<XCLet *> &lets) override;
    unsigned RemoveLet(XCLet *let, bool is_delete = true) override;
    void ResetLets(bool is_delete = true);

    const XCList<XCParam *> &GetParameters() override;
    void AddParam(XCParam *param) override;
    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) final;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    XCIter<XCParam *> EraseParam(XCConstIter<XCParam *> iterator, bool is_delete = true) final;

    const XCList<XCLet *> &GetLets() override;

    void SetName(const STRING::StrID &name) override;

    XCStmt *GetStmt() const;
    void SetStmt(XCStmt *stmt);

    const XCList<XCTypeAlias *> &GetTypeAlias() override;
    void ResetTypeAlias(bool is_delete = true) final;

    void SetTransparent(bool flag);
    bool IsBlockTransparent() const override;

    void SetIsBlkWithLabel(bool flag = true);
    bool IsBlkWithLabel() const;

    XCConstIter<XCParam *> ParamBegin() const;
    XCConstIter<XCParam *> ParamEnd() const;

    XCConstIter<XCTypeAlias *> TypeAliasBegin() const;
    XCConstIter<XCTypeAlias *> TypeAliasEnd() const;

 public:
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCBlock *f_73bd8e69(XCCopyMap& arg1) override;
    XCGenerateInfo *f_bbabf958() const override;
};  // class XCBlock

/// it models the label scope for labeled-statement
class XCLabelScope : public XCScope {
 protected:
    virtual ~XCLabelScope() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCLabelScope *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
 public:
    bool IsLabelScope() const override;

    /// get current statement of this scope
    XCStmt *GetStmt() const;
    void SetStmt(XCStmt *stmt);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCLabelScope *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCLabelScope

/// it represents with_expr scope
class XCAnonymousScope : public XCScope {
 protected:
    virtual ~XCAnonymousScope() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCAnonymousScope *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsAnonymousScope() const override;
    virtual bool IsExprScope() const;

    /// get a name of an unnamed scope
    STRING::StrID GetSerialNumName() const;
    /// get related node for this scope, may be stmt or expr
    XCNode *GetAssociativeNode() const;
    void SetAssociativeNode(XCNode *node);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCAnonymousScope *f_73bd8e69(XCCopyMap& arg1) override;
};  // class XCAnonymousScope

/// No Need To Pay Attention
class XCSpecify : public XCScope {
 protected:
    virtual ~XCSpecify() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSpecify *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCParam *MakeParam(XCType *type, const STRING::StrID &name, token_type token, const xcu::sourcel::SourceL &loc,
                       bool used_as_enum_id = false) override;
    XCPathDecl *MakePathDecl(bool ifnone, xcu::sourcel::SourceL loc) override;
    XCSystemTimingCheck *MakeSystemTimingCheck(xcu::sourcel::SourceL loc) override;
    XCPulseControl *MakePulseControl(xcu::sourcel::SourceL loc) override;
    unsigned RemoveParam(STRING::StrID param, bool is_delete = true) override;
    unsigned RemoveParam(XCParam * param, bool is_delete = true) final;
    void AddParam(XCParam *param) override;

 public:
    bool IsSpecify() const override;

    const XCVector<XCSystemTimingCheck *> &GetSystemTimingChecked();
    const XCVector<XCPulseControl *> &GetPulseControl();
    const XCVector<XCParam *> &GetSpecParams();

    const XCVector<XCPathDecl *> &GetPathDecls();
    void SetPathDecls(const XCVector<XCPathDecl *> &decls);

    void ResetSystemTimingChecked(bool is_delete = true);
    void ResetSpecParams(bool is_delete = true);
    void ResetPathDecls(bool is_delete = true);
    void ResetPulseControls(bool is_delete = true);
    XCVecIter<XCSystemTimingCheck *> InsertSystemTimingChecked(XCVecConstIter<XCSystemTimingCheck *> iter,
                                                                    XCSystemTimingCheck *check);
    XCVecIter<XCPathDecl *> InsertPathDecl(XCVecConstIter<XCPathDecl *> iter, XCPathDecl *path_decl);
    XCVecIter<XCPulseControl *> InsertPulseControl(XCVecConstIter<XCPulseControl *> iter,
                                                          XCPulseControl *pulse_control);
    XCVecIter<XCSystemTimingCheck *> EraseSystemTimingChecked(XCVecConstIter<XCSystemTimingCheck *> iter,
                                                                   bool is_delete = true);
    XCVecIter<XCPathDecl *> ErasePathDecl(XCVecConstIter<XCPathDecl *> iter, bool is_delete = true);

    XCVecConstIter<XCParam *> SpecParamBegin() const;
    XCVecConstIter<XCParam *> SpecParamEnd() const;

    XCVecConstIter<XCPathDecl *> PathDeclBegin() const;
    XCVecConstIter<XCPathDecl *> PathDeclEnd() const;

    XCVecConstIter<XCSystemTimingCheck *> SystemTimingCheckBegin() const;
    XCVecConstIter<XCSystemTimingCheck *> SystemTimingCheckEnd() const;

    XCVecConstIter<XCPulseControl *> PulseControlBegin() const;
    XCVecConstIter<XCPulseControl *> PulseControlEnd() const;

 public:
    unsigned ReplacePathDecl(XCPathDecl *o, XCPathDecl *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceSystemTimingCheck(XCSystemTimingCheck *o, XCSystemTimingCheck *n,
                                      unsigned delete_old = true) override;
    unsigned ReplacePulseControl(XCPulseControl *o, XCPulseControl *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCSpecify *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSpecify

/// No Need To Pay Attention
class XCProduction : public XCScope {
 protected:
    virtual ~XCProduction() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCProduction *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;
    XCRandSequenceRule *MakeRandSequenceRule(xcu::sourcel::SourceL loc) override;

 public:
    bool IsProduction() const override;

    void SetRetType(XCType *ret_type, bool delete_old = true);
    XCType *GetRetType() const;

    const XCVector<XCPort *> &GetPorts() override;
    XCPort *GetPort(unsigned index) const override;
    unsigned RemovePort(STRING::StrID port_name, bool is_delete = true) override;
    unsigned RemovePort(XCPort * tgt_port, bool is_delete = true) override;

    const XCVector<XCRandSequenceRule *> &GetRandSequenceRules() const;
    void AddRandSequenceRule(XCRandSequenceRule *rs_rule);
    unsigned RemoveRandSequenceRule(XCRandSequenceRule *rs_rule, bool is_delete = true);

    // called only in func-call & task-call's api
    unsigned GetCalledCount();

 public:
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;
    unsigned ReplacePort(XCPort *o, XCPort *n, unsigned delete_old = true) override;
    unsigned ReplaceRandSequenceRule(XCRandSequenceRule *o, XCRandSequenceRule *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCProduction *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCProduction

/// No Need To Pay Attention
class XCRandSequenceRule : public XCScope {
 protected:
    virtual ~XCRandSequenceRule() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCRandSequenceRule* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsRandSequenceRule() const override;

    bool IsRandJoin() const;
    void SetRandJoin(bool is_rand_join);

    XCExpr *GetRandExpr() const;
    void SetRandExpr(XCExpr *rand_expr);

    void AddStmt(XCStmt *stmt);
    const XCList<XCStmt *> &GetStmts() const;
    void ResetStmts(bool is_delete = true);

    XCExpr *GetWeight() const;
    void SetWeight(XCExpr *weight);

    XCBeginEnd *GetCodeBlock() const;
    void SetCodeBlock(XCBeginEnd *code_block);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCRandSequenceRule *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCRandSequenceRule

// let declaration, see LRM 11.12
class XCLet : public XCScope {
 protected:
    virtual ~XCLet() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCLet *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    XCPort *MakePort(const STRING::StrID &name, xcu::sourcel::SourceL loc) override;

 public:
    bool IsLet() const override;

    void SetExpr(XCExpr *expr);
    /// get body expression of this let
    XCExpr *GetExpr() const;

    const XCVector<XCPort *> &GetPorts() override;
    XCPort *GetPort(unsigned index) const override;
    XCPort *GetPort(const STRING::StrID &name) const override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCLet *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCLet

/// sv struct/union
class XCStructUnionScope : public XCScope {
 protected:
    virtual ~XCStructUnionScope() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCStructUnionScope *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    XCVar *MakeVar(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc, unsigned position = 0) override;

 public:
    bool IsStructUnionScope() const override;
    bool IsStruct() const;
    bool IsUnion() const;
    bool IsPackedStructUnion() const;
    bool IsPacked() const;
    bool IsTagged() const;
    bool IsSigning() const;

    long WidthSign(XCResolveTable *resolve_table);
    /// No Need To Pay Attention
    bool IsDynamicMemberIn(XCType *type = nullptr) const;
    unsigned NumOfMembers() const;
    const XCVector<XCBaseSig *> &GetMembers() const;
    void AddMember(XCBaseSig *member);
    XCBaseSig *AddMember(XCType *type, const STRING::StrID &name, xcu::sourcel::SourceL loc);
    void SetSigning(token_type tk);

    /// erase the member but not free
    void DetachMember(XCBaseSig *member);

    XCBaseSig *GetMemberAt(unsigned pos) const;
    XCBaseSig *GetMember(const STRING::StrID &name) const;

    XCType *GetMemberTypeAt(unsigned pos) const;
    XCType *GetMemberType(const STRING::StrID &name) const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    XCStructUnionScope *f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};
}  // namespace frontend::xcdb

```

### 📄 xc_stmt.h (48.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

#include <utility>
#include "ast/node/xc_fwd.h"
#include "ast/node/xc_adapt.h"
#include "ast/node/xc_node.h"
#include "ast/node/xc_type.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"

namespace frontend::xcdb {

class XCStmt : public XCNode {
 public:
    using XCNode::XCNode;

 protected:
    virtual ~XCStmt() = default;

 public:
    void Accept(XCVisitor &visitor) override;
    XCStmt *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsStmt() const override;
    XCScope *GetUpperScope() const override;

    virtual void SetLabelScope(XCLabelScope *scope);
    XCLabelScope *GetLabelScope() const;
    const STRING::StrID GetLabel() const;

    //======== virtual interface for derived classes ========//
    /// add sub statements into current statement
    virtual unsigned AddStmt(XCStmt *stmt, bool is_insert_to_first = false);
    /// insert sub statement into specific position of the current statement
    virtual XCIter<XCStmt *> InsertStmt(XCConstIter<XCStmt *> position, XCStmt *stmt);
    /// insert sub statements into specific position of the current statement
    virtual XCIter<XCStmt *> InsertStmts(XCConstIter<XCStmt *> position, XCConstIter<XCStmt *> first,
                                              XCConstIter<XCStmt *> last);
    /// erase specific sub statement 
    virtual XCIter<XCStmt *> EraseStmt(XCConstIter<XCStmt *> iterator, bool is_delete = true);
    /// delete all sub statements
    virtual void ResetStmts(bool is_delete = true);
    /// get all sub statements
    virtual const XCList<XCStmt *> &GetStmts() const;

 public:
    /// associate a scope/scopes with the statement, applicable to begin-end/fork-join
    ///     for begin...end & fork...join, associative with XCBlock scope;
    ///     for loop stmt, associative with XCAnonymous scope (loop scope);
    ///     for with stmt, associative with XCAnonymous scope.
    ///     if/case stmt, may have MORE than 1 scopes
    static void GetAssociateScopeList(XCStmt *stmt, XCList<XCScope *> &scopes);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual void f_e32f840b(XCNode *node);
    XCNode *f_f881e1d4() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    const std::bitset<stmt_uflag_size> f_bbf1daf2() const;
    XCGenerateInfo *f_bbabf958() const override;
};  // class XCStmt

/// procedural continuous assignment
class XCAssign : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCAssign() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCAssign *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsAssignStmt() const override;

    void SetLeft(XCExpr *left, unsigned delete_old = true);
    XCExpr *GetLeft() const;

    void SetRight(XCExpr *right, unsigned delete_old = true);
    XCExpr *GetRight() const;

 public:
    /**
     * @brief replace the sub expression, maybe left or right expression
     * @param o the original expression, can be left or right expression
     * @param n the new expression which used to replace the original expression
     */
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCAssign

class XCBlockingAssign : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCBlockingAssign() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCBlockingAssign *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsBlockingAssignStmt() const override;

    void SetLeft(XCExpr *left, unsigned delete_old = true);
    XCExpr *GetLeft() const;

    void AddControl(XCExpr *ctrl);
    XCControlExpr *GetControl() const;

    void SetRight(XCExpr *right, unsigned delete_old = true);
    XCExpr *GetRight() const;

    token_type GetOpType() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceControl(XCControlExpr *o, XCControlExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCBlockingAssign

/// procedural deassign statement
class XCDeAssign : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCDeAssign() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDeAssign *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDeAssignStmt() const override;

    XCExpr *GetLeft() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDeAssign

class XCNonBlockingAssign : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCNonBlockingAssign() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCNonBlockingAssign *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceControl(XCControlExpr *o, XCControlExpr *n, unsigned delete_old = true) override;

 public:
    bool IsNonBlockingAssignStmt() const override;

    void SetLeft(XCExpr *left, unsigned delete_old = true);
    XCExpr *GetLeft() const;

    void AddControl(XCExpr *ctrl);
    XCControlExpr *GetControl() const;

    void SetRight(XCExpr *right, unsigned delete_old = true);
    XCExpr *GetRight() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCNonBlockingAssign

/// disable statement
class XCDisable : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCDisable() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDisable *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDisableStmt() const override;

    XCExpr *GetTarget() const;
    void SetTarget(XCExpr *target);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDisable

// procedural force statement
class XCForce : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCForce() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    XCForce *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    void Dump(std::ostream &os, int lv) const override;

 public:
    bool IsForceStmt() const override;

    XCExpr *GetLeft() const;
    XCExpr *GetRight() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCForce

// procedural release statement
class XCRelease : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCRelease() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCRelease *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsReleaseStmt() const override;

    XCExpr *GetLeft() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCRelease

/**
 * @brief see LRM 12.5, implement case statement
 *
 * e.g.\n
 * case (cond) \n
 *   1 : a = 0;  \n
 *   default: a = 1; \n
 * endcase
 */
class XCCase : public XCStmt {
 protected:
    virtual ~XCCase() = default;

 public:
    enum style_t { kCASE, kCASE_Z, kCASE_X };

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCCase *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsCaseStmt() const override;

    /// get style of this case statement, such as kTK_CASE/kTK_CASEX/kTK_CASEZ/kTK_RANDCASE
    token_type GetStyle() const;
    void SetStyle(token_type style);

    /// get type of this case statement, kTK_INSIDE or kTK_MATCHES
    token_type GetCaseType() const;
    void SetCaseType(token_type type);

    /// get case qualifier, kTK_UNIQUE0/kTK_UNIQUE/kTK_PRIORITY
    token_type GetCaseQualifier() const;
    void SetCaseQualifier(token_type qualifier);

    /// get condition expression of this case statement. e.g. case(cond)... => return cond.
    XCExpr *GetCondition() const;
    void SetCondition(XCExpr *condition);

    XCIter<XCCaseItem *> BeginCaseItem();
    XCIter<XCCaseItem *> EndCaseItem();
    XCConstIter<XCCaseItem *> BeginCaseItem() const;
    XCConstIter<XCCaseItem *> EndCaseItem() const;

    const XCList<XCCaseItem *> &GetCaseItems();
    void AppendCaseItem(XCCaseItem *case_item);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceCaseItem(XCCaseItem *o, XCCaseItem *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCCase

/// empty/null statement
class XCEmpty : public XCStmt {
 public:
    using XCStmt::XCStmt;

 protected:
    virtual ~XCEmpty() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCEmpty *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsEmptyStmt() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCEmpty

/// if-else statement
class XCIfElse : public XCStmt {
 protected:
    virtual ~XCIfElse() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCIfElse *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsIfElseStmt() const override;

    XCExpr *GetIfExpr() const;
    void SetIfExpr(XCExpr *if_expr);

    XCStmt *GetThenStmt() const;
    void SetThenStmt(XCStmt *then_stmt);

    XCStmt *GetElseStmt() const;
    void SetElseStmt(XCStmt *else_stmt);

    /// get unique priority type of this if-else statement, kTK_UNIQUE0/kTK_UNIQUE/kTK_PRIORITY
    token_type GetVioCheckType();
    void SetVioCheckType(token_type type);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCIfElse

/// delay-control statement
class XCDelayControl : public XCStmt {
 protected:
    virtual ~XCDelayControl() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDelayControl *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDelayControlStmt() const override;

    /// return true if this stmt is cycle delay, like ## number
    bool IsCycleDelay() const;
    void SetIsCycleDelay();

    XCExpr *GetDelay() const;
    XCStmt *GetStmt() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCDelayControl

/// event-control statement
class XCEventControl : public XCStmt {
 protected:
    virtual ~XCEventControl() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCEventControl *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsEventControlStmt() const override;

    XCStmt *GetStmt() const;
    void SetStmt(XCStmt *stmt);

    const XCList<XCExpr *> &GetSens();
    void AddSen(XCExpr *sens);
    void ResetSens(bool delete_sens = true);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCEventControl

/**
 * @brief see LRM 15.5.1, An event is made to occur by the activation of an event trigger statement.
 *
 * e.g. \n
 * -> event_identifier;
 * ->> [delay_or_event_control] event_identifier;
 */
class XCEventTrigger : public XCStmt {
 protected:
    virtual ~XCEventTrigger() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCEventTrigger *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsEventTriggerStmt() const override;

    void SetTrigType(token_type type);
    /// get trigger type of this statement, kTK_RIGHTARROW/kTK_RIGHTARRAW_ARROW
    token_type GetTrigType();

    /// get delay_or_event_control of this event trigger statement.
    XCControlExpr *GetControl() const;
    XCExpr *GetEventName() const;

 public:
    unsigned ReplaceControl(XCControlExpr *o, XCControlExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCEventTrigger

/// begin-end statement
class XCBeginEnd : public XCStmt {
 protected:
    virtual ~XCBeginEnd() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;

    XCBeginEnd *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsBeginEndStmt() const override;

    void SetLabelScope(XCLabelScope *scope) override;
    void SetBlockScope(XCBlock *scope);
    XCBlock *GetBlockScope() const;

    const XCList<XCStmt *> &GetStmts() const override;
    unsigned AddStmt(XCStmt *stmt, bool is_insert_to_first = false) override;
    XCIter<XCStmt *> InsertStmt(XCConstIter<XCStmt *> position, XCStmt *stmt) override;
    XCIter<XCStmt *> InsertStmts(XCConstIter<XCStmt *> position, XCConstIter<XCStmt *> first,
                                      XCConstIter<XCStmt *> last) override;
    XCIter<XCStmt *> EraseStmt(XCConstIter<XCStmt *> iterator, bool is_delete = true) override;
    void ResetStmts(bool is_delete = true) override;

    XCIter<XCStmt *> BeginStmt();
    XCIter<XCStmt *> EndStmt();
    XCConstIter<XCStmt *> BeginStmt() const;
    XCConstIter<XCStmt *> EndStmt() const;

 public:
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;
    unsigned ReplaceSig(XCBaseSig *o, XCBaseSig *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCBeginEnd

/// fork-join statement
class XCForkJoin : public XCStmt {
 protected:
    virtual ~XCForkJoin() = default;

 public:
    enum style_t { kJOIN, kJOIN_ANY, kJOIN_NONE };

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCForkJoin *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsForkJoinStmt() const override;

    void SetLabelScope(XCLabelScope *scope) override;
    void SetBlockScope(XCBlock *scope);
    XCBlock *GetBlockScope() const;

    const XCList<XCStmt *> &GetStmts() const override;
    unsigned AddStmt(XCStmt *stmt, bool is_insert_to_first = false) override;
    XCIter<XCStmt *> InsertStmt(XCConstIter<XCStmt *> position, XCStmt *stmt) override;
    XCIter<XCStmt *> InsertStmts(XCConstIter<XCStmt *> position, XCConstIter<XCStmt *> first,
                                      XCConstIter<XCStmt *> last) override;
    XCIter<XCStmt *> EraseStmt(XCConstIter<XCStmt *> iterator, bool is_delete = true) override;
    void ResetStmts(bool is_delete = true) override;

    XCIter<XCStmt *> BeginStmt();
    XCIter<XCStmt *> EndStmt();
    XCConstIter<XCStmt *> BeginStmt() const;
    XCConstIter<XCStmt *> EndStmt() const;

    token_type GetStyle() const;
    void SetStyle(token_type style);

 public:
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;
    unsigned ReplaceSig(XCBaseSig *o, XCBaseSig *n, unsigned delete_old = true) override;
    unsigned ReplaceParam(XCParam *o, XCParam *n, unsigned delete_old = true) override;
    unsigned ReplaceTypeAlias(XCTypeAlias *o, XCTypeAlias *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCForkJoin

/// return statement
class XCReturn : public XCStmt {
 protected:
    virtual ~XCReturn() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCReturn *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsReturnStmt() const override;

    void SetExpr(XCExpr *ret);
    XCExpr *GetExpr() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCReturn

/// sys task call
class XCSysTaskCall : public XCStmt {
 protected:
    virtual ~XCSysTaskCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSysTaskCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSysTaskCallStmt() const override;

    const STRING::StrID &GetName() const override;
    void SetName(const STRING::StrID &name);

    token_type GetFunctionType();
    void SetFunctionType(token_type type);

    void SetIsVoidCast();

    bool IsVoidCast();

    const XCVector<XCExpr *> &GetArgs();
    void AppendArg(XCExpr *arg);
    void AppendArgs(XCVector<XCExpr *> &args);
    void RemoveArgs(bool is_delete = true);

    XCVecIter<XCExpr *> BeginArg();
    XCVecIter<XCExpr *> EndArg();
    XCVecConstIter<XCExpr *> BeginArg() const;
    XCVecConstIter<XCExpr *> EndArg() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCSysTaskCall

/// usr task call
class XCTaskCall : public XCStmt {
 protected:
    virtual ~XCTaskCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTaskCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTaskCallStmt() const override;

    XCScope *GetDecl() const;
    void SetDecl(XCScope *decl, bool update_reflist = true);

    token_type GetMethodType() const;
    void SetMethodType(token_type type);
    void SetIsVoidCast();
    bool IsVoidCast();

    XCVecIter<XCExpr *> BeginArg();
    XCVecIter<XCExpr *> EndArg();
    XCVecConstIter<XCExpr *> BeginArg() const;
    XCVecConstIter<XCExpr *> EndArg() const;
    XCVecIter<XCExpr *> InsertArg(XCVecConstIter<XCExpr *> position, XCExpr *arg);

    const XCVector<XCExpr *> &GetArgs();
    void AppendArg(XCExpr *arg);
    void AppendArgs(XCVector<XCExpr *> &args);
    void RemoveArg(XCExpr *arg, bool is_delete = true);
    void RemoveArgs(bool is_delete = true);

 public:
    unsigned ReplaceTask(XCScope *o, XCScope *n, unsigned delete_old = true);
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCTaskCall

/// wait statement
class XCWait : public XCStmt {
 protected:
    virtual ~XCWait() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCWait *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsWaitStmt() const override;

    XCExpr *GetCondition() const;

    XCStmt *GetStmt() const;
    void SetStmt(XCStmt *stmt);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCWait

/**
 * @brief see LRM 15.5.4, the wait_order construct suspends the calling process until all of the specified events are
 * triggered in the given order.
 *
 * wait_order (identifier1, identifier2, ...) pass_stmt else fail_stmt
 */
class XCWaitOrder : public XCStmt {
 protected:
    virtual ~XCWaitOrder() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCWaitOrder *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsWaitOrderStmt() const override;

    const XCVector<XCExpr *> &GetEvent() const;
    void AddEvent(XCExpr *e);

    XCStmt *GetPassStmt() const;
    XCStmt *GetFailStmt() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCWaitOrder

/// a.b.task()
class XCSelectedTaskCall : public XCStmt {
 protected:
    virtual ~XCSelectedTaskCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCSelectedTaskCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsSelectedTaskCallStmt() const override;

    XCSelectedName *GetSelectedName() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceXCSelectedName(XCSelectedName *o, XCSelectedName *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCSelectedTaskCall

/// loop statement
class XCLoop : public XCStmt {
 protected:
    virtual ~XCLoop() = default;

 public:
    bool IsLoopStmt() const override;

    XCStmt *GetBody() const;
    void SetBody(XCStmt *stmt);

 public:
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
};  // class XCLoop

/// break statement
class XCBreak : public XCStmt {
 protected:
    virtual ~XCBreak() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCBreak *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsBreakStmt() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCBreak

/// continue statement
class XCContinue : public XCStmt {
 protected:
    virtual ~XCContinue() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCContinue *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsContinueStmt() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCContinue

/// do...while statement
class XCDoWhile : public XCLoop {
 protected:
    virtual ~XCDoWhile() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCDoWhile *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsDoWhile() const override;

    XCExpr *GetCondition() const;
    void SetCondition(XCExpr *condition);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};                                                       // class XCDoWhile

/// for statement
class XCFor : public XCLoop {
 protected:
    virtual ~XCFor() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCFor *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsFor() const override;

    void SetLoopScope(XCBlock *scope);
    XCBlock *GetLoopScope() const;

    void AppendInit(XCStmt *init);
    const XCList<XCStmt *> &GetInits();
    void ResetInits(bool is_delete = true);

    void AppendStep(XCStmt *step);
    const XCList<XCStmt *> &GetSteps();
    void ResetSteps(bool is_delete = true);

    void SetCondition(XCExpr *condition);
    XCExpr *GetCondition() const;

    XCIter<XCStmt *> BeginInit();
    XCIter<XCStmt *> EndInit();
    XCIter<XCStmt *> BeginStep();
    XCIter<XCStmt *> EndStep();

    XCConstIter<XCStmt *> BeginInit() const;
    XCConstIter<XCStmt *> EndInit() const;
    XCConstIter<XCStmt *> BeginStep() const;
    XCConstIter<XCStmt *> EndStep() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCFor

/// foreach statement
class XCForeach : public XCLoop {
 protected:
    virtual ~XCForeach() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCForeach *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsForeach() const override;

    void SetLoopScope(XCBlock *scope);
    XCBlock *GetLoopScope() const;

    XCExpr *GetArray() const;
    void SetArray(XCExpr *array);

    void AppendIndex(XCVar *var);
    const XCList<XCBaseSig *> &GetIndexes();

    XCIter<XCBaseSig *> BeginIndex();
    XCIter<XCBaseSig *> EndIndex();
    XCConstIter<XCBaseSig *> BeginIndex() const;
    XCConstIter<XCBaseSig *> EndIndex() const;

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceSig(XCBaseSig *o, XCBaseSig *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCForeach

/// forever statement
class XCForever : public XCLoop {
 protected:
    virtual ~XCForever() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCForever *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsForever() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCForever

/// repeat statement
class XCRepeat : public XCLoop {
 protected:
    virtual ~XCRepeat() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCRepeat *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsRepeat() const override;

    XCExpr *GetCondition() const;
    void SetCondition(XCExpr *condition);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCRepeat

/// while statement
class XCWhile : public XCLoop {
 protected:
    virtual ~XCWhile() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCWhile *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsWhile() const override;

    XCExpr *GetCondition() const;
    void SetCondition(XCExpr *condition);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCWhile

// procedural release statement
class XCWithStmt : public XCStmt {
 protected:
    virtual ~XCWithStmt() = default;

 public:
    XC_CLASS_ID GetClassId() const override = 0;
    void Accept(XCVisitor &visitor) override;

 public:
    bool IsWithStmt() const override;

    XCStmt *GetLeft() const;
    void SetLeft(XCStmt *left);

    void SetWithScope(XCAnonymousScope *scope);
    XCAnonymousScope *GetWithScope() const;

 public:
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
};  // class XCWithStmt

/// Implements array method call with 'with' expression, "<tf_call> with ( <expression>)"
class XCArrayMethodCall : public XCWithStmt {
 protected:
    virtual ~XCArrayMethodCall() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCArrayMethodCall *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsArrayMethodCall() const override;

    /// get right hand side expression of 'with' keyword
    XCExpr *GetRight() const;
    void SetRight(XCExpr *right);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCArrayMethodCall

/// assertion statement
class XCAssertion : public XCStmt {
 protected:
    virtual ~XCAssertion() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;

 public:
    bool IsAssertionStmt() const override;

    virtual bool IsConcurrentAssertionStmt() const;
    virtual bool IsImmediateAssertionStmt() const;

    unsigned GetAssertCoverProperty() const;
    void SetAssertCoverProperty(unsigned property);

    /// Get condition expression of if-else statement
    XCExpr *GetPropertySpec() const;
    void SetPropertySpec(XCExpr *property_spec, bool del_old = false);

    /// Get if-part of conditional statement
    XCStmt *GetThenStmt() const;
    void SetThenStmt(XCStmt *then_stmt);

    /// Get else-part of conditional statement
    XCStmt *GetElseStmt() const;
    void SetElseStmt(XCStmt *else_stmt);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;
    unsigned ReplaceStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true);
    unsigned ReplaceThenStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true);
    unsigned ReplaceElseStmt(XCStmt *o, XCStmt *n, unsigned delete_old = true);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    virtual double f_a4b58d85(bool arg1 = false) const;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCAssertion

/// immediate assertion statement
class XCImmediateAssertion : public XCAssertion {
 protected:
    virtual ~XCImmediateAssertion() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Dump(std::ostream &os, int lv) const override;
    XCImmediateAssertion *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsImmediateAssertionStmt() const override;

    unsigned IsDeferred() const;
    void SetIsDeferred(unsigned is_deferred);

    unsigned IsFinal() const;
    void SetIsFinal(unsigned is_final);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCImmediateAssertion

/// concurrent assertion statement
class XCConcurrentAssertion : public XCAssertion {
 protected:
    virtual ~XCConcurrentAssertion() = default;

 public:
    XC_CLASS_ID GetClassId() const override;
    const char *GetXCClassName() const override;
    void Dump(std::ostream &os, int lv) const override;
    XCConcurrentAssertion *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsConcurrentAssertionStmt() const override;

    // Get the resolved clock expression
    XCExpr *GetSvaClkExpr() const;
    void SetSvaClkExpr(XCExpr *expr);

    unsigned GetSeqPropToken();
    void SetSeqPropToken(unsigned token);

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
};  // class XCConcurrentAssertion

class XCInlineCstStmt : public XCWithStmt {
 protected:
    virtual ~XCInlineCstStmt() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCInlineCstStmt *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsInlineCstStmt() const override;

    bool IsStdRandomize() const;
    void SetAsStdRandomize();

    /// get arguments after keyword 'with'
    const XCList<XCExpr *> &GetWithArgs() const;
    /// get constraints expressions after keyword 'with'
    const XCList<XCExpr *> &GetCstExprs();


    virtual void AppendWithArg(XCExpr *arg);
    virtual void AppendWithArgs(XCVector<XCExpr *> &args);
    virtual void RemoveWithArg(XCExpr *arg, bool is_delete = true);
    virtual void RemoveWithArgs(bool is_delete = true);
    virtual void AppendCstExpr(XCExpr *expr);
    virtual void AppendCstExprs(XCVector<XCExpr *> &exprs);
    virtual void RemoveCstExpr(XCExpr *expr, bool is_delete = true);
    virtual void RemoveCstExprs(bool is_delete = true);

 public:
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCInlineCstStmt

// see LRM 18.17, XCRandSequence, XCProduction, XCRandSequenceRule
class XCRandSequence : public XCStmt {
 protected:
    virtual ~XCRandSequence() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCRandSequence *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsRandSequenceStmt() const override;

    void SetBlockScope(XCBlock *scope);
    XCBlock *GetBlock() const;

    void SetMainProduction(XCProduction *production);
    XCProduction *GetMainProduction();

    const XCList<XCProduction *> &GetProductions() const;
    void AddProduction(XCProduction *production);

 public:
    unsigned ReplaceProdution(XCProduction *o, XCProduction *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
};  // class XCRandSequence

namespace experimental {
/// Most apis in this class are same with XCFunctionCallV2,
/// you can refer to XCFunctionCallV2 in xc_expr.h
class XCTaskCallV2 : public XCStmt {
 protected:
    virtual ~XCTaskCallV2() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char *GetXCClassName() const override;
    void Accept(XCVisitor &visitor) final;
    void Dump(std::ostream &os, int lv) const override;
    XCTaskCallV2 *Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTaskCallV2Stmt() const override;
    bool IsScopedCall() const;
    bool IsXMRCall() const;
    bool IsMemberCall() const;

    XCExpr *GetPrefix() const;
    void SetPrefix(XCExpr *prefix, bool do_delete = true);
    XCExpr *GetFullRef() const;
    void SetFullRef(XCExpr *full_ref, bool do_delete = true);

    bool ContainsVirtualInterfaces() const;

    XCScope *GetDecl() const;
    void SetDecl(XCScope *decl, bool update_reflist = true);

    /// \note This function returns a value instead of a reference!
    // XCList<XCExpr *> GetNodes() const;
    // NodeIterator NodeBegin() const;
    // NodeIterator NodeEnd() const;
    // NodeReverseIterator NodeReverseBegin() const;
    // NodeReverseIterator NodeReverseEnd() const;
    //
    // XCExpr *GetFirstPrefix() const;
    // XCExpr *GetLastPrefix() const;
    //
    // const XCInst *GetFirstInst() const;
    // const XCInst *GetLastInst() const;
    // bool ContainsInsts() const;
    // bool IsModuleXMR(XC_CLASS_ID spec_class_id = ID_XCNODE) const;

    token_type GetMethodType() const;
    void SetMethodType(token_type type);
    void SetIsVoidCast();
    bool IsVoidCast();

    XCVecIter<XCExpr *> BeginArg();
    XCVecIter<XCExpr *> EndArg();
    XCVecConstIter<XCExpr *> BeginArg() const;
    XCVecConstIter<XCExpr *> EndArg() const;

    const XCVector<XCExpr *> &GetArgs();
    void AppendArg(XCExpr *arg);
    void AppendArgs(XCVector<XCExpr *> &args);
    void RemoveArg(XCExpr *arg, bool is_delete = true);
    void RemoveArgs(bool is_delete = true);
    unsigned NumArgs() const;
    XCVector<XCExpr*> TakeArgs();

    unsigned IsDCDummyXmr() const;
    void SetDCDummyXmr(unsigned flag);

 public:
    unsigned ReplaceTask(XCScope *o, XCScope *n, unsigned delete_old = true);
    unsigned ReplaceExpr(XCExpr *o, XCExpr *n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream &arg1, int arg2 = 0) const override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    XCModule *f_b977286c() const final;
    const XCNode *f_4ad9e862() const final;
};  // class XCTaskCallV2

}  // namespace experimental

using XCTaskCallV2 = experimental::XCTaskCallV2;

}  // namespace frontend::xcdb

```

### 📄 xc_type.h (27.1 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once
#include <vector>
#include <map>
#include "ast/node/xc_node.h"
#include "ast/node/xc_expr.h"
#include "misc/AssertUtil.h"

namespace frontend::xcdb {

/// XCType - Base Class to represent full type definition of any expression or variable.
/// XCType is also a XCExpr, for case: reg [3:0] a[string][myClass], "string" and "myClass" are also type(s).
class XCType : public XCExpr {
 protected:
    virtual ~XCType() = default;

 public:
    void Accept(XCVisitor& visitor) override;
    XCType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsType() const override;
    virtual bool IsFixedUnpackedArrayType() const;
    virtual bool IsDynamicArrayType() const;
    virtual bool IsAssociativeArrayType() const;
    virtual bool IsQueueType() const;
    virtual bool IsTypeDefType() const;
    virtual bool IsTypeParameterType() const;
    virtual bool IsClassType() const;
    virtual bool IsInterfaceType() const;
    virtual bool IsVirtualInterfaceType() const;
    virtual bool IsModportType() const;
    virtual bool IsCoverGroupType() const;

    virtual bool IsScalarType() const;
    virtual bool IsVoidType() const;
    virtual bool IsChandleType() const;
    virtual bool IsIntegerType() const;
    virtual bool IsStringType() const;
    virtual bool IsEventType() const;
    virtual bool IsEmbeddedCovergroup() const;
    /// If the bits of type can change dynamically, the type should be seen as a dynamic type.
    /// Such as: string, dynamic array(contains un-sized dims, associative array, queue), struct/union(member is
    /// dynamic type), class, fixed array with dynamic type as element, etc.
    virtual bool IsDynamicType() const;

    bool IsUnpackedType();
    bool Is2StateType();
    bool Is4StateType();
    bool IsRealType();

    /// No Need To Pay Attention
    virtual bool IsCanonicalType() const;

 public:
    token_type GetTypeToken() final;

    // for array
    virtual void SetPackedDims(const XCVector<XCRange*>& ranges);
    virtual void AppendDim(XCRange*);
    /// get all packed dimension ranges of array type
    virtual const XCVector<XCRange*>& PackedDims() const;
    virtual XCVecIter<XCRange*> InsertPackedDim(XCVecConstIter<XCRange*> position, XCRange* rng);
    virtual XCVecIter<XCRange*> InsertPackedDims(XCVecConstIter<XCRange*> position, XCVecConstIter<XCRange*> first,
                                                      XCVecConstIter<XCRange*> last);
    virtual XCVecIter<XCRange*> ErasePackedDim(XCVecConstIter<XCRange*> iterator, bool is_delete = true);
    virtual void ClearPackedDims(bool is_delete = true);

    virtual void SetUnpackedDims(const XCVector<XCRange*>& ranges);
    /// get all unpacked dimension ranges of array type
    virtual const XCVector<XCRange*>& UnpackedDims() const;
    virtual XCVecIter<XCRange*> InsertUnpackedDim(XCVecConstIter<XCRange*> position, XCRange* rng);
    virtual XCVecIter<XCRange*> InsertUnpackedDims(XCVecConstIter<XCRange*> position,
                                                        XCVecConstIter<XCRange*> first, XCVecConstIter<XCRange*> last);
    virtual XCVecIter<XCRange*> EraseUnpackedDim(XCVecConstIter<XCRange*> iterator, bool is_delete = true);
    virtual void ClearUnpackedDims(bool is_delete = true);

    /// get base type, e.g. get "int" for type of "int arr[4]"
    virtual XCType* BaseType() const;
    virtual void SetBaseType(XCType* ele_type, bool delete_old = true);
    unsigned ReplaceType(XCType *o, XCType *n, unsigned delete_old = true) override;

    // struct/union:
    virtual unsigned NumOfMembers() const;
    virtual const XCVector<XCBaseSig*>& GetMembers() const;
    virtual XCBaseSig* GetMemberAt(unsigned pos) const;
    virtual XCBaseSig* GetMember(const STRING::StrID& name) const;
    virtual XCType* GetMemberTypeAt(unsigned pos) const;
    virtual XCType* GetMemberType(const STRING::StrID& name) const;
    virtual bool IsPacked() const;
    virtual bool IsTagged() const;

    /// check if this type can be seen as bit-vector
    virtual bool IsOrEqualSimpleBitVector(bool in_enum = false) const;

    // enum:
    virtual XCType* GetEnumIdType() const;
    virtual void SetEnumIdType(XCType*, bool delete_old = true);
    virtual void SetEnumIds(const XCVector<XCParam*>& enum_ids);
    virtual const XCVector<XCParam*>& GetEnumIds() const;
    virtual XCParam* GetEnumId(const STRING::StrID& name) const;
    virtual XCParam* GetEnumIdAt(unsigned idx) const;
    virtual void SetIsImplicitBase(bool flag);
    /// check if the base type of this enum type is implicit "int"
    virtual bool IsImplicitBase() const;

    // ref and typealias
    virtual XCClass* GetRefClass() const;
    virtual XCInterface* GetRefInterface(bool* isVirtual = nullptr) const;

    /// net type token (wire, tri, trireg etc.)
    virtual token_type Kind() const;
    /// data type token (reg, int, etc.)
    virtual token_type Type() const;
    virtual token_type GetSigning() const;
    virtual XCType* SetSigning(token_type tk);

    virtual const XCRange* GetSpecDim(unsigned dim = 0) const;
    virtual XCType* ReduceDims(unsigned dim = 0) const;
    virtual XCType* ReduceDims(const XCList<XCExpr*>& indexes);
    virtual bool ContainsUnsizedDims() const;
    virtual bool ContainsAssociativeDims() const;
    virtual bool ContainsQueueDims() const;

    XCSharedPtr<XCType> GetExprTypeInfo(XCResolveTable* resolve_table = nullptr) override;

 public:
    /// see LRM 6.22.1: Matching types
    bool IsTypeMatching(XCType const& other) const;
    /// see LRM 6.22.2: Equivalent types
    bool IsTypeEquivalent(XCType const& other);
    /// see LRM 6.22.3: Assignment Compatible
    bool IsTypeAssignmentCompatible(XCType const& other) const;
    /// see LRM 6.22.4: Cast Compatible
    bool IsTypeCastCompatible(XCType const& other) const;
    /// strictly equal, eg: bit [7:0] and byte is type_match and type_equivalent, but not type_equal
    bool IsTypeEqual(XCType const& other) const;

 public:
    /// get width and sign of builtin type, return value is negative if it's signed
    static int GetSizeOfBuiltInType(token_type type);

    /// No Need To Pay Attention
    [[nodiscard]] static XCType* GetCanonicalType(XCType* xc_type, unsigned is_thoroughly = false);

    /************ internal use only ************/
 public:
    XCType* f_73bd8e69(XCCopyMap& arg1) override = 0;
    unsigned long f_63d84289() const override;
    void f_8b1bd190(int arg1) override;
    int f_95d46225() const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
    void f_e32f840b(XCNode* arg1);
};  // XCType

/// XCBuiltInType - Represents a reference to a builtin data type.
class XCBuiltInType : public XCType {
 protected:
    virtual ~XCBuiltInType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    void Dump(std::ostream& os, int lv) const override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    XCBuiltInType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsBuiltInType() const override;
    bool IsScalarType() const override;
    bool IsVoidType() const override;
    bool IsChandleType() const override;
    bool IsIntegerType() const override;
    bool IsStringType() const override;
    bool IsEventType() const override;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;
    bool IsImplicitType() const;

    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;

    token_type Type() const override;
    token_type GetSigning() const override;
    XCType* SetSigning(token_type tk) override;
    token_type SigningToken() const;

    [[nodiscard]] XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2) const override;
    XCBuiltInType* f_73bd8e69(XCCopyMap& arg1) override;
    void f_e32f840b(XCNode* arg1) override;
    XCNode * f_f881e1d4() const override;
};  // XCBuiltInType

/// net type include:
///         wire, wand, wor, tri, triand, trior, tri0, tri1, trireg, supply0, supply1, uwire, wreal
class XCNetType : public XCType {
 protected:
    virtual ~XCNetType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    void Dump(std::ostream& os, int lv) const override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    XCNetType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsNetType() const override;
    bool IsScalarType() const override;
    bool IsIntegerType() const override;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;
    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;

    XCType* BaseType() const override;
    void SetBaseType(XCType* type, bool delete_old = true) override;

    token_type Type() const override;

    token_type Kind() const override;
    void SetKind(token_type kind);

    token_type GetSigning() const override;
    XCType* SetSigning(token_type tk) override;

    bool IsImplicitNet() const;
    void SetIsImplicitNet(bool flag);

    const XCRange* GetSpecDim(unsigned dim = 0) const override;
    [[nodiscard]] XCType* ReduceDims(unsigned dim = 0) const override;
    [[nodiscard]] XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCNetType* f_73bd8e69(XCCopyMap& arg1) override;
};  // XCNetType

class XCPackedArrayType : public XCType {
 protected:
    virtual ~XCPackedArrayType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    void Dump(std::ostream& os, int lv) const override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    bool IsOverflowOrOverLimited(long bits, XCResolveTable* resolve_table = nullptr);
    XCPackedArrayType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsPackedArrayType() const override;
    bool IsIntegerType() const override;
    bool IsCanonicalType() const override;
    bool IsPacked() const override;
    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;

    void SetPackedDims(const XCVector<XCRange*>& packed_dims) override;
    const XCVector<XCRange*>& PackedDims() const override;
    void AppendDim(XCRange* range) override;
    XCVecIter<XCRange*> InsertPackedDim(XCVecConstIter<XCRange*> position, XCRange* rng) override;
    XCVecIter<XCRange*> InsertPackedDims(XCVecConstIter<XCRange*> position, XCVecConstIter<XCRange*> first,
                                              XCVecConstIter<XCRange*> last) override;
    XCVecIter<XCRange*> ErasePackedDim(XCVecConstIter<XCRange*> iterator, bool is_delete = true) override;
    void ClearPackedDims(bool is_delete = true) override;
    XCVecConstIter<XCRange*> DimBegin() const;
    XCVecConstIter<XCRange*> DimEnd() const;

    XCType* BaseType() const override;
    void SetBaseType(XCType* type, bool delete_old = true) override;

    token_type Kind() const override;
    token_type Type() const override;

    token_type GetSigning() const override;
    XCType* SetSigning(token_type tk) override;

    /// for example: reg [1:2][3:4][5:6];
    ///     0 - [1:2]
    ///     1 - [3:4]
    ///     2 - [5:6]
    const XCRange* GetSpecDim(unsigned dim = 0) const override;

    /// for example: reg [1:2][3:4][5:6];
    ///     0 ==> reg [3:4][5:6];
    ///     1 ==> reg [5:6];
    ///     2 ==> reg;
    /// caller should delete the return type pointer
    [[nodiscard]] XCType* ReduceDims(unsigned dim = 0) const override;
    [[nodiscard]] XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    bool ContainsUnsizedDims() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCPackedArrayType* f_73bd8e69(XCCopyMap& arg1) override;
};  // XCPackedArrayType

/// XCUnpackedArrayType - Base class for unpacked array types
class XCUnpackedArrayType : public XCType {
 protected:
    virtual ~XCUnpackedArrayType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Dump(std::ostream& os, int lv) const override;
    XCUnpackedArrayType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsUnpackedArrayType() const override;
    bool IsIntegerType() const override;
    bool IsFixedUnpackedArrayType() const override;
    bool IsDynamicArrayType() const override;
    bool IsAssociativeArrayType() const override;
    bool IsQueueType() const override;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;

    unsigned UnpackedDimCount() override;

    XCClass* GetRefClass() const override;
    virtual XCInterface* GetRefInterface(bool* isVirtual = nullptr) const;

    void SetUnpackedDims(const XCVector<XCRange*>& ranges) override;
    void AppendDim(XCRange* range) override;
    const XCVector<XCRange*>& UnpackedDims() const override;
    XCVecIter<XCRange*> InsertUnpackedDim(XCVecConstIter<XCRange*> position, XCRange* rng) override;
    XCVecIter<XCRange*> InsertUnpackedDims(XCVecConstIter<XCRange*> position, XCVecConstIter<XCRange*> first,
                                                XCVecConstIter<XCRange*> last) override;
    XCVecIter<XCRange*> EraseUnpackedDim(XCVecConstIter<XCRange*> iterator, bool is_delete = true) override;
    void ClearUnpackedDims(bool is_delete = true) override;
    XCVecConstIter<XCRange*> UnpackedDimBegin() const;
    XCVecConstIter<XCRange*> UnpackedDimEnd() const;

    XCType* BaseType() const override;
    void SetBaseType(XCType* type, bool delete_old = true) override;

    token_type Kind() const override;
    token_type Type() const override;

    /// for example: reg a [1:2][3:4][5:6];
    ///     0 - [1:2]
    ///     1 - [3:4]
    ///     2 - [5:6]
    const XCRange* GetSpecDim(unsigned dim = 0) const override;

    /// for example: reg a [1:2][3:4][5:6];
    ///     0 ==> reg a [3:4][5:6];
    ///     1 ==> reg a [5:6];
    ///     2 ==> reg;
    /// caller should delete the return type pointer
    [[nodiscard]] XCType* ReduceDims(unsigned dim = 0) const override;
    [[nodiscard]] XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    bool ContainsUnsizedDims() const override;
    bool ContainsAssociativeDims() const override;
    bool ContainsQueueDims() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCUnpackedArrayType* f_73bd8e69(XCCopyMap& arg1) override;
};  // XCUnpackedArrayType

class XCStructUnionType : public XCType {
 protected:
    virtual ~XCStructUnionType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Dump(std::ostream& os, int lv) const override;
    XCStructUnionType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsStructType() const override;
    bool IsUnionType() const override;
    bool IsStructUnionType() const;
    bool IsPackedStructUnionType() const;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;
    bool IsPacked() const override;
    bool IsUnpacked() override;
    bool IsTagged() const override;

    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;

    token_type Type() const override;

    XCNode* GetTarget() const override;
    void SetTarget(XCStructUnionScope*);

    unsigned NumOfMembers() const final;
    const XCVector<XCBaseSig*>& GetMembers() const;
    void AddMember(XCBaseSig* member);
    XCBaseSig* AddMember(XCType* type, const STRING::StrID& name, xcu::sourcel::SourceL loc);
    // notes: the member will be removed from vector but not free
    void DetachMember(XCBaseSig* member);
    XCBaseSig* GetMemberAt(unsigned pos) const override;
    XCBaseSig* GetMember(const STRING::StrID& name) const override;
    XCType* GetMemberTypeAt(unsigned pos) const override;
    XCType* GetMemberType(const STRING::StrID& name) const override;

    [[nodiscard]] XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    bool IsDynamicMemberIn(XCType* type = nullptr) const;

    token_type GetSigning() const override;
    XCType* SetSigning(token_type tk) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCStructUnionType* f_73bd8e69(XCCopyMap& arg1) override;
    c_bb51a5f6* f_561ce3c1(c_190e6bbd& arg1, c_f6a93d1f* arg2) const override;
    void f_57a0937b(unsigned arg1, bool arg2) override;
    bool f_f0ab87ff(unsigned arg1) const override;
};  // XCStructUnionType

class XCEnumType : public XCType {
 protected:
    virtual ~XCEnumType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Dump(std::ostream& os, int lv) const override;
    /// by this API, the enum-ids won't be copied. The copied enum-type has a different address from
    /// the original one but share the same enum-ids.
    /// This API assumes enum-ids belong to the scope when copying this enum-type
    XCEnumType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;
    /// by this API, the enum-ids will also be copied to a scope. So the return-value is an absolutely-new node
    /// This API assumes enum-ids belong to this enum-type when copying this enum-type
    XCEnumType* DeepCopyToScope(XCScope *tgt_scope);

 public:
    bool IsEnumType() const override;
    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;
    bool IsIntegerType() const override;
    bool IsCanonicalType() const override;

    XCType* BaseType() const override;

    XCType* GetEnumIdType() const final;
    void SetEnumIdType(XCType* type, bool delete_old = true) final;
    void SetEnumIds(const XCVector<XCParam*>& enum_ids) final;
    const XCVector<XCParam*>& GetEnumIds() const override;
    XCParam* GetEnumId(const STRING::StrID& name) const final;
    XCParam* GetEnumIdAt(unsigned idx) const final;
    void AddEnumId(XCParam* id);
    XCParam* MakeEnumId(const STRING::StrID& name);
    void ResetEnumIds();

    XCVecConstIter<XCParam*> EnumIdBegin() const;
    XCVecConstIter<XCParam*> EnumIdEnd() const;

    token_type Kind() const override;
    token_type Type() const override;

    void SetIsImplicitBase(bool flag) override;
    bool IsImplicitBase() const override;

    void SetTypeExpr(XCExpr* type_expr);
    XCExpr* GetTypeExpr();

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCEnumType* f_73bd8e69(XCCopyMap& arg1) override;
};  // XCEnumType

/// only for typedef
class XCTypeAlias : public XCType {
 protected:
    virtual ~XCTypeAlias() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Dump(std::ostream& os, int lv) const override;
    XCTypeAlias* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsTypeAliasType() const override;
    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;
    bool IsScalarType() const override;
    bool IsVoidType() const override;
    bool IsChandleType() const override;
    bool IsIntegerType() const override;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;
    bool IsStringType() const override;
    bool IsEventType() const override;
    bool IsUnpacked() override;

    unsigned UnpackedDimCount() override;
    const XCVector<XCRange*>& UnpackedDims() const override;
    const XCRange* GetSpecDim(unsigned dim = 0) const override;
    XCType* ReduceDims(unsigned dim = 0) const override;
    XCType* ReduceDims(const XCList<XCExpr*>& indexes) override;

    const STRING::StrID& GetName() const override;
    XCClass* GetRefClass() const override;
    virtual XCInterface* GetRefInterface(bool* isVirtual = nullptr) const;

    token_type Kind() const override;
    token_type Type() const override;

    XCType* BaseType() const override;
    void SetBaseType(XCType* target_type, bool delete_old = true) override;

    void SetForwardDefType(token_type type);
    void SetQualifier(token_type qualifier) override;

    void SetUpperScope(XCScope* scope);
    XCScope* GetUpperScope() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCTypeAlias* f_73bd8e69(XCCopyMap& arg1) override;
    XCModule * f_b977286c() const override;
    void f_1831b438(std::bitset<qualifier_size> qualifier);
    std::bitset<qualifier_size> f_79af41b5();
    XCNode * f_f881e1d4() const override;
    unsigned f_f5c981a6(XCVector<const XCScope*>& arg1, bool arg2 = false) const override;
    XCGenerateInfo* f_bbabf958() const override;
    const XCHashSet<XCNode*>& f_ee982db5() const override;
};  // XCTypeAlias

class XCNetTypeAlias : public XCType {
 protected:
    virtual ~XCNetTypeAlias() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    void Accept(XCVisitor& visitor) override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Dump(std::ostream& os, int lv) const override;
    XCNetTypeAlias* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    const STRING::StrID& GetName() const override;

    bool IsNetTypeAlias() const override;
    bool IsIntegerType() const override;
    bool IsDynamicType() const override;
    bool IsCanonicalType() const override;
    token_type Kind() const override;
    token_type Type() const override;

    XCType* BaseType() const override;
    void SetBaseType(XCType* target_type, bool delete_old = true) override;

    void SetUpperScope(XCScope* scope);
    XCScope* GetUpperScope() const override;

    void SetResolutionFunc(XCFunc* func);
    bool HasResolutionFunc();
    XCFunc* GetResolutionFunc() const;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCNetTypeAlias* f_73bd8e69(XCCopyMap& arg1) override;
    XCNode * f_f881e1d4() const override;
    const XCHashSet<XCNode*>& f_ee982db5() const override;
};

class XCRefType : public XCType {
 protected:
    virtual ~XCRefType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    long WidthSign(XCResolveTable* resolve_table = nullptr) override;
    void Accept(XCVisitor& visitor) override;
    void Dump(std::ostream& os, int lv) const override;
    XCRefType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsRefType() const override;
    bool IsDynamicType() const override;
    bool IsModportType() const override;
    bool IsInterfaceType() const override;
    bool IsCoverGroupType() const override;
    bool IsCanonicalType() const override;
    bool IsUnpacked() override;

    bool IsOrEqualSimpleBitVector(bool in_enum = false) const override;

    token_type Kind() const override;
    token_type Type() const override;

    void SetIsClassRefWithParam();
    bool IsClassRefWithParam() const;

    XCType* BaseType() const override;
    unsigned UnpackedDimCount() override;
    const XCVector<XCRange*>& UnpackedDims() const override;
    const XCRange* GetSpecDim(unsigned dim = 0) const override;
    XCType* ReduceDims(unsigned dim = 0) const override;
    XCType* ReduceDims(const XCList<XCExpr*> &indexes) override;

    /// get nullptr if it's not reference of a xxx
    XCClass* GetRefClass() const override;
    XCCoverGroup* GetRefCoverGroup() const;
    XCTypeAlias* GetRefTypeAlias() const;
    XCNetTypeAlias* GetRefNetTypeAlias() const;
    XCParam* GetRefParam() const;
    virtual XCInterface* GetRefInterface(bool* isVirtual = nullptr) const;
    XCModport* GetRefModport() const;
    XCSelectedName* GetRefSelectedName() const;
    experimental::XCSelectedNameV2* GetRefSelectedNameV2() const;

    const XCVector<XCExpr*>& GetParamList() const;
    void SetRefTarget(XCNode* target, bool update_reflist = true);
    XCNode* GetTarget() const override;

    bool IsVirtualInterfaceType() const override;
    void SetIsVirtualInterfaceType(token_type flag);

    unsigned ReplaceNode(XCNode* o, XCNode* n, unsigned delete_old = true) override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCRefType* f_73bd8e69(XCCopyMap& arg1) override;
    XCModule* f_b977286c() const override;
    const XCNode* f_4ad9e862() const override;
};  // XCRefType

/// No Need To Pay Attention
class XCUnelaboratedType : public XCType {
 protected:
    virtual ~XCUnelaboratedType() = default;

 public:
    XC_CLASS_ID GetClassId() const final;
    const char* GetXCClassName() const override;
    const STRING::StrID& GetName() const override;
    void Accept(XCVisitor& visitor) override;
    void Dump(std::ostream& os, int lv) const override;
    XCUnelaboratedType* Copy(bool reset_after_copy = true, bool gen_anchor = false) override;

 public:
    bool IsUnelaboratedType() const override;
    bool IsCanonicalType() const override;

    /************ internal use only ************/
 public:
    unsigned long f_63d84289() const override;
    double f_a4b58d85(bool arg1 = false) const final;
    void f_73400a1c(std::ostream& arg1, int arg2 = 0) const override;
    XCUnelaboratedType* f_73bd8e69(XCCopyMap& arg1) override;
};
}  // namespace frontend::xcdb

```

## 📁 ast/token

### 📋 目录结构

📄 xc_token.h (22.2 KB)

### 📄 文件内容

### 📄 xc_token.h (22.2 KB)

```c
/* Copyright (c) 2020 XEPIC Corporation Limited */

#pragma once

namespace frontend::xcdb {
/// define the token list
enum token_type {
    kTK_UNDEF = 0,
    /* sv reserved keywords */
    kTK_ACCEPT_ON = 257,
    kTK_ALIAS = 258,
    kTK_ALWAYS = 259,
    kTK_ALWAYS_COMB = 260,
    kTK_ALWAYS_FF = 261,
    kTK_ALWAYS_LATCH = 262,
    kTK_AND = 263,
    kTK_ASSERT = 264,
    kTK_ASSIGN = 265,
    kTK_ASSUME = 266,
    kTK_AUTOMATIC = 267,
    kTK_BEFORE = 268,
    kTK_BEGIN = 269,
    kTK_BIND = 270,
    kTK_BINS = 271,
    kTK_BINSOF = 272,
    kTK_BIT = 273,
    kTK_BREAK = 274,
    kTK_BUF = 275,
    kTK_BUFIF0 = 276,
    kTK_BUFIF1 = 277,
    kTK_BYTE = 278,
    kTK_CASE = 279,
    kTK_CASEX = 280,
    kTK_CASEZ = 281,
    kTK_CELL = 282,
    kTK_CHANDLE = 283,
    kTK_CHECKER = 284,
    kTK_CLASS = 285,
    kTK_CLOCKING = 286,
    kTK_CMOS = 287,
    kTK_CONFIG = 288,
    kTK_CONST = 289,
    kTK_CONSTRAINT = 290,
    kTK_CONTEXT = 291,
    kTK_CONTINUE = 292,
    kTK_COVER = 293,
    kTK_COVERGROUP = 294,
    kTK_COVERPOINT = 295,
    kTK_CROSS = 296,
    kTK_DEASSIGN = 297,
    kTK_DEFAULT = 298,
    kTK_DEFPARAM = 299,
    kTK_DESIGN = 300,
    kTK_DISABLE = 301,
    kTK_DIST = 302,
    kTK_DO = 303,
    kTK_EDGE = 304,
    kTK_ELSE = 305,
    kTK_END = 306,
    kTK_ENDCASE = 307,
    kTK_ENDCHECKER = 308,
    kTK_ENDCLASS = 309,
    kTK_ENDCLOCKING = 310,
    kTK_ENDCONFIG = 311,
    kTK_ENDFUNCTION = 312,
    kTK_ENDGENERATE = 313,
    kTK_ENDGROUP = 314,
    kTK_ENDINTERFACE = 315,
    kTK_ENDMODULE = 316,
    kTK_ENDPACKAGE = 317,
    kTK_ENDPRIMITIVE = 318,
    kTK_ENDPROGRAM = 319,
    kTK_ENDPROPERTY = 320,
    kTK_ENDSPECIFY = 321,
    kTK_ENDSEQUENCE = 322,
    kTK_ENDTABLE = 323,
    kTK_ENDTASK = 324,
    kTK_ENUM = 325,
    kTK_EVENT = 326,
    kTK_EVENTUALLY = 327,
    kTK_EXPECT = 328,
    kTK_EXPORT = 329,
    kTK_EXTENDS = 330,
    kTK_EXTERN = 331,
    kTK_FINAL = 332,
    kTK_FIRST_MATCH = 333,
    kTK_FOR = 334,
    kTK_FORCE = 335,
    kTK_FOREACH = 336,
    kTK_FOREVER = 337,
    kTK_FORK = 338,
    kTK_FORKJOIN = 339,
    kTK_FUNCTION = 340,
    kTK_GENERATE = 341,
    kTK_GENVAR = 342,
    kTK_GLOBAL = 343,
    kTK_HIGHZ0 = 344,
    kTK_HIGHZ1 = 345,
    kTK_IF = 346,
    kTK_IFF = 347,
    kTK_IFNONE = 348,
    kTK_IGNORE_BINS = 349,
    kTK_ILLEGAL_BINS = 350,
    kTK_IMPLEMENTS = 351,
    kTK_IMPLIES = 352,
    kTK_IMPORT = 353,
    kTK_INCDIR = 354,
    kTK_INCLUDE = 355,
    kTK_INITIAL = 356,
    kTK_INOUT = 357,
    kTK_INPUT = 358,
    kTK_INSIDE = 359,
    kTK_INSTANCE = 360,
    kTK_INT = 361,
    kTK_INTEGER = 362,
    kTK_INTERCONNECT = 363,
    kTK_INTERFACE = 364,
    kTK_INTERSECT = 365,
    kTK_JOIN = 366,
    kTK_JOIN_ANY = 367,
    kTK_JOIN_NONE = 368,
    kTK_LARGE = 369,
    kTK_LET = 370,
    kTK_LIBLIST = 371,
    kTK_LIBRARY = 372,
    kTK_LOCAL = 373,
    kTK_LOCALPARAM = 374,
    kTK_LOGIC = 375,
    kTK_LONGINT = 376,
    kTK_MACROMODULE = 377,
    kTK_MATCHES = 378,
    kTK_MEDIUM = 379,
    kTK_MODPORT = 380,
    kTK_MODULE = 381,
    kTK_NAND = 382,
    kTK_NEGEDGE = 383,
    kTK_NETTYPE = 384,
    kTK_NEW = 385,
    kTK_NEXTTIME = 386,
    kTK_NMOS = 387,
    kTK_NOR = 388,
    kTK_NOSHOWCANCELLED = 389,
    kTK_NOT = 390,
    kTK_NOTIF0 = 391,
    kTK_NOTIF1 = 392,
    kTK_NULL = 393,
    kTK_OR = 394,
    kTK_OUTPUT = 395,
    kTK_PACKAGE = 396,
    kTK_PACKED = 397,
    kTK_PARAMETER = 398,
    kTK_PMOS = 399,
    kTK_POSEDGE = 400,
    kTK_PRIMITIVE = 401,
    kTK_PRIORITY = 402,
    kTK_PROGRAM = 403,
    kTK_PROPERTY = 404,
    kTK_PROTECTED = 405,
    kTK_PULL0 = 406,
    kTK_PULL1 = 407,
    kTK_PULLDOWN = 408,
    kTK_PULLUP = 409,
    kTK_PULSESTYLE_ONDETECT = 410,
    kTK_PULSESTYLE_ONEVENT = 411,
    kTK_PURE = 412,
    kTK_RAND = 413,
    kTK_RANDC = 414,
    kTK_RANDCASE = 415,
    kTK_RANDSEQUENCE = 416,
    kTK_RCMOS = 417,
    kTK_REAL = 418,
    kTK_REALTIME = 419,
    kTK_REF = 420,
    kTK_REG = 421,
    kTK_REJECT_ON = 422,
    kTK_RELEASE = 423,
    kTK_REPEAT = 424,
    kTK_RESTRICT = 425,
    kTK_RETURN = 426,
    kTK_RNMOS = 427,
    kTK_RPMOS = 428,
    kTK_RTRAN = 429,
    kTK_RTRANIF0 = 430,
    kTK_RTRANIF1 = 431,
    kTK_S_ALWAYS = 432,
    kTK_S_EVENTUALLY = 433,
    kTK_S_NEXTTIME = 434,
    kTK_S_UNTIL = 435,
    kTK_S_UNTIL_WITH = 436,
    kTK_SCALARED = 437,
    kTK_SEQUENCE = 438,
    kTK_SHORTINT = 439,
    kTK_SHORTREAL = 440,
    kTK_SHOWCANCELLED = 441,
    kTK_SIGNED = 442,
    kTK_SMALL = 443,
    kTK_SOFT = 444,
    kTK_SOLVE = 445,
    kTK_SPECIFY = 446,
    kTK_SPECPARAM = 447,
    kTK_STATIC = 448,
    kTK_STRING = 449,
    kTK_STRONG = 450,
    kTK_STRONG0 = 451,
    kTK_STRONG1 = 452,
    kTK_STRUCT = 453,
    kTK_SUPER = 454,
    kTK_SUPPLY0 = 455,
    kTK_SUPPLY1 = 456,
    kTK_SYNC_ACCEPT_ON = 457,
    kTK_SYNC_REJECT_ON = 458,
    kTK_TABLE = 459,
    kTK_TAGGED = 460,
    kTK_TASK = 461,
    kTK_THIS = 462,
    kTK_THROUGHOUT = 463,
    kTK_TIME = 464,
    kTK_TIMEPRECISION = 465,
    kTK_TIMEUNIT = 466,
    kTK_TRAN = 467,
    kTK_TRANIF0 = 468,
    kTK_TRANIF1 = 469,
    kTK_TRI = 470,
    kTK_TRI0 = 471,
    kTK_TRI1 = 472,
    kTK_TRIAND = 473,
    kTK_TRIOR = 474,
    kTK_TRIREG = 475,
    kTK_TYPE = 476,
    kTK_TYPEDEF = 477,
    kTK_UNION = 478,
    kTK_UNIQUE = 479,
    kTK_UNIQUE0 = 480,
    kTK_UNSIGNED = 481,
    kTK_UNTIL = 482,
    kTK_UNTIL_WITH = 483,
    kTK_UNTYPED = 484,
    kTK_USE = 485,
    kTK_UWIRE = 486,
    kTK_VAR = 487,
    kTK_VECTORED = 488,
    kTK_VIRTUAL = 489,
    kTK_VOID = 490,
    kTK_WAIT = 491,
    kTK_WAIT_ORDER = 492,
    kTK_WAND = 493,
    kTK_WEAK = 494,
    kTK_WEAK0 = 495,
    kTK_WEAK1 = 496,
    kTK_WHILE = 497,
    kTK_WILDCARD = 498,
    kTK_WIRE = 499,
    kTK_WITH = 500,
    kTK_WITHIN = 501,
    kTK_WOR = 502,
    kTK_XNOR = 503,
    kTK_XOR = 504,
    /* sv operators */
    kTK_MODULUS = 505,          /* "%"  */
    kTK_PLUS = 506,             /* "+"  */
    kTK_MIN = 507,              /* "-"  */
    kTK_MUL = 508,              /* "*"  */
    kTK_DIV = 509,              /* "/"  */
    kTK_GT = 510,               /* ">"  */
    kTK_LT = 511,               /* "<"  */
    kTK_GEQ = 512,              /* ">="  */
    kTK_LEQ = 513,              /* "<="  */
    kTK_CASEEQ = 514,           /* "==="  */
    kTK_CASENEQ = 515,          /* "!=="  */
    kTK_LOGEQ = 516,            /* "=="  */
    kTK_LOGNEQ = 517,           /* "!="  */
    kTK_LOGNOT = 518,           /* "!"  */
    kTK_LOGAND = 519,           /* "&&"  */
    kTK_EDGE_AMPERSAND = 520,   /* "&&&"  */
    kTK_LOGOR = 521,            /* "||"  */
    kTK_REDNOT = 522,           /* "~"  */
    kTK_REDAND = 523,           /* "&"  */
    kTK_REDOR = 524,            /* "|"  */
    kTK_REDXOR = 525,           /* "^"  */
    kTK_REDNAND = 526,          /* "~&"  */
    kTK_REDNOR = 527,           /* "~|"  */
    kTK_REDXNOR = 528,          /* "~^"  */
    kTK_LSHIFT = 529,           /* "<<"  */
    kTK_RSHIFT = 530,           /* ">>"  */
    kTK_QUESTION = 531,         /* "?"  */
    kTK_COLON = 532,            /* ":"  */
    kTK_ALLPATH = 533,          /* "*>"  */
    kTK_RIGHTARROW = 534,       /* "-> "  */
    kTK_LEADTO = 535,           /* "=>"  */
    kTK_EQUAL = 536,            /* "="  */
    kTK_PARTSELECT_UP = 537,    /* "+:"  */
    kTK_PARTSELECT_DOWN = 538,  /* "-:"  */
    kTK_ARITLSHIFT = 539,       /* "<<<"  */
    kTK_ARITRSHIFT = 540,       /* ">>>"  */
    kTK_POWER = 541,            /* "**"  */
    kTK_CAST_OP = 542,          /* "'"  */
    kTK_INC_OP = 543,           /* "++"  */
    kTK_DEC_OP = 544,           /* "--"  */
    kTK_PLUS_ASSIGN = 545,      /* "+="  */
    kTK_MIN_ASSIGN = 546,       /* "-="  */
    kTK_MUL_ASSIGN = 547,       /* "*="  */
    kTK_DIV_ASSIGN = 548,       /* "/="  */
    kTK_MOD_ASSIGN = 549,       /* "%="  */
    kTK_AND_ASSIGN = 550,       /* "&="  */
    kTK_OR_ASSIGN = 551,        /* "|="  */
    kTK_XOR_ASSIGN = 552,       /* "^="  */
    kTK_LSHIFT_ASSIGN = 553,    /* "<<="  */
    kTK_RSHIFT_ASSIGN = 554,    /* ">>="  */
    kTK_ALSHIFT_ASSIGN = 555,   /* "<<<="  */
    kTK_ARSHIFT_ASSIGN = 556,   /* ">>>="  */
    kTK_RIGHTARRAW_ARROW = 557, /* "->>"  */
    kTK_WILDEQUALITY = 558,     /* "==?"  */
    kTK_WILDINEQUALITY = 559,   /* "!=?"  */
    kTK_LOG_EQUIVALENCE = 560,  /* "<-> "  */
    /* sv others */
    kTK_OPAREN = 561,                     /* "("  */
    kTK_CPAREN = 562,                     /* ")"  */
    kTK_OCUR = 563,                       /* "{"  */
    kTK_CCUR = 564,                       /* "}"  */
    kTK_OBRACK = 565,                     /* "["  */
    kTK_CBRACK = 566,                     /* "]"  */
    kTK_SEMI = 567,                       /* ";"  */
    kTK_DOT = 568,                        /* "."  */
    kTK_COMMA = 569,                      /* ","  */
    kTK_AT = 570,                         /* "@"  */
    kTK_STEPCONTROL_OP = 571,             /* "@@"  */
    kTK_POUND = 572,                      /* "#"  */
    kTK_OATTR = 573,                      /* "(*"  */
    kTK_CATTR = 574,                      /* "*)"  */
    kTK_DOTSTAR = 575,                    /* ".*"  */
    kTK_COLON_COLON = 576,                /* "::"  */
    kTK_COLON_EQUAL = 577,                /* ":="  */
    kTK_COLON_NEQUAL = 578,               /* ":/"  */
    kTK_OVERLAPPED_IMPLICATION = 579,     /* "|-> "  */
    kTK_NON_OVERLAPPED_IMPLICATION = 580, /* "|=> "  */
    kTK_OVERLAPPED_FOLLOWED_BY = 581,     /* "#-#"  */
    kTK_NON_OVERLAPPED_FOLLOWED_BY = 582, /* "#=#"  */
    kTK_CYCLE_DELAY_OP = 583,             /* "##"  */
    kTK_DOLLAR = 584,                     /* "$"  */
    kTK_CONSECUTIVE_REPEAT = 585,         /* "[* "  */
    kTK_CONSECUTIVE_REPEAT_MUL = 586,     /* "[*]"  */
    kTK_CONSECUTIVE_REPEAT_PLUS = 587,    /* "[+]"  */
    kTK_NON_CONSECUTIVE_REPEAT = 588,     /* "[="  */
    kTK_GOTO_REPEAT = 589,                /* "[->"  */
    kTK_DOLLAR_UNIT = 599,                /* "$unit" */
    kTK_DOLLAR_ROOT = 600,                /* "root" */
    kTK_WREAL = 601,
    kTK_COMPILATION_UNIT,
    kTK_SPICE_MODEL,

    /* Tokens for System Calls or Method Calls */
    kTK_SYS_CALL_DISPLAY = 1000,
    kTK_SYS_CALL_DISPLAYB = 1001,
    kTK_SYS_CALL_DISPLAYH = 1002,
    kTK_SYS_CALL_DISPLAYO = 1003,
    kTK_SYS_CALL_WRITE = 1004,
    kTK_SYS_CALL_WRITEB = 1005,
    kTK_SYS_CALL_WRITEH = 1006,
    kTK_SYS_CALL_WRITEO = 1007,
    kTK_SYS_CALL_MONITORON = 1008,
    kTK_SYS_CALL_STROBE = 1009,
    kTK_SYS_CALL_STROBEB = 1010,
    kTK_SYS_CALL_STROBEH = 1011,
    kTK_SYS_CALL_STROBEO = 1012,
    kTK_SYS_CALL_MONITOR = 1013,
    kTK_SYS_CALL_MONITORB = 1014,
    kTK_SYS_CALL_MONITORH = 1015,
    kTK_SYS_CALL_MONITORO = 1016,
    kTK_SYS_CALL_MONITOROFF = 1017,

    kTK_SYS_CALL_FCLOSE = 1018,
    kTK_SYS_CALL_FDISPLAY = 1019,
    kTK_SYS_CALL_FDISPLAYB = 1020,
    kTK_SYS_CALL_FDISPLAYH = 1021,
    kTK_SYS_CALL_FDISPLAYO = 1022,
    kTK_SYS_CALL_FGETC = 1023,
    kTK_SYS_CALL_FMONITOR = 1024,
    kTK_SYS_CALL_FMONITORB = 1025,
    kTK_SYS_CALL_FMONITORH = 1026,
    kTK_SYS_CALL_FMONITORO = 1027,
    kTK_SYS_CALL_READMEMB = 1028,
    kTK_SYS_CALL_SWRITE = 1029,
    kTK_SYS_CALL_SWRITEO = 1030,
    kTK_SYS_CALL_SFORMAT = 1031,
    kTK_SYS_CALL_FSCANF = 1032,
    kTK_SYS_CALL_FREAD = 1033,
    kTK_SYS_CALL_FSEEK = 1034,
    kTK_SYS_CALL_FOPEN = 1035,
    kTK_SYS_CALL_FSTROBE = 1036,
    kTK_SYS_CALL_FSTROBEB = 1037,
    kTK_SYS_CALL_FSTROBEH = 1038,
    kTK_SYS_CALL_FSTROBEO = 1039,
    kTK_SYS_CALL_UNGETC = 1040,
    kTK_SYS_CALL_FERROR = 1041,
    kTK_SYS_CALL_REWIND = 1042,
    kTK_SYS_CALL_FWRITE = 1043,
    kTK_SYS_CALL_FWRITEB = 1044,
    kTK_SYS_CALL_FWRITEH = 1045,
    kTK_SYS_CALL_FWRITEO = 1046,
    kTK_SYS_CALL_READMEMH = 1047,
    kTK_SYS_CALL_SWRITEB = 1048,
    kTK_SYS_CALL_SWRITEH = 1049,
    kTK_SYS_CALL_SDF_ANNOTATE = 1050,
    kTK_SYS_CALL_SSCANF = 1051,
    kTK_SYS_CALL_FTELL = 1052,
    kTK_SYS_CALL_FGETS = 1053,
    kTK_SYS_CALL_PRINTTIMESCALE = 1054,
    kTK_SYS_CALL_TIMEFORMAT = 1055,
    kTK_SYS_CALL_FINISH = 1057,
    kTK_SYS_CALL_STOP = 1058,

    kTK_SYS_CALL_ASYNC__AND__ARRAY = 1060,
    kTK_SYS_CALL_ASYNC__NAND__ARRAY = 1061,
    kTK_SYS_CALL_ASYNC__OR__ARRAY = 1062,
    kTK_SYS_CALL_ASYNC__NOR__ARRAY = 1063,
    kTK_SYS_CALL_SYNC__AND__ARRAY = 1064,
    kTK_SYS_CALL_SYNC__NAND__ARRAY = 1065,
    kTK_SYS_CALL_SYNC__OR__ARRAY = 1066,
    kTK_SYS_CALL_SYNC__NOR__ARRAY = 1067,
    kTK_SYS_CALL_ASYNC__AND__PLANE = 1068,
    kTK_SYS_CALL_ASYNC__NAND__PLANE = 1069,
    kTK_SYS_CALL_ASYNC__OR__PLANE = 1070,
    kTK_SYS_CALL_ASYNC__NOR__PLANE = 1071,
    kTK_SYS_CALL_SYNC__AND__PLANE = 1072,
    kTK_SYS_CALL_SYNC__NAND__PLANE = 1073,
    kTK_SYS_CALL_SYNC__OR__PLANE = 1074,
    kTK_SYS_CALL_SYNC__NOR__PLANE = 1075,

    kTK_SYS_CALL_Q_INITIALIZE = 1077,
    kTK_SYS_CALL_Q_REMOVE = 1078,
    kTK_SYS_CALL_Q_EXAM = 1079,
    kTK_SYS_CALL_Q_ADD = 1080,
    kTK_SYS_CALL_Q_FULL = 1081,
    kTK_SYS_CALL_REALTIME = 1083,
    kTK_SYS_CALL_TIME = 1084,
    kTK_SYS_CALL_STIME = 1085,
    kTK_SYS_CALL_BITSTOREAL = 1087,
    kTK_SYS_CALL_ITOR = 1088,
    kTK_SYS_CALL_SIGNED = 1089,
    kTK_SYS_CALL_REALTOBITS = 1090,
    kTK_SYS_CALL_RTOI = 1091,
    kTK_SYS_CALL_UNSIGNED = 1092,

    kTK_SYS_CALL_DIST_CHI_SQUARE = 1094,
    kTK_SYS_CALL_DIST_EXPONENTIAL = 1095,
    kTK_SYS_CALL_DIST_POISSON = 1096,
    kTK_SYS_CALL_DIST_UNIFORM = 1097,
    kTK_SYS_CALL_DIST_ERLANG = 1098,
    kTK_SYS_CALL_DIST_NORMAL = 1099,
    kTK_SYS_CALL_DIST_T = 1100,
    kTK_SYS_CALL_RANDOM = 1101,
    kTK_SYS_CALL_TEST__PLUSARGS = 1103,
    kTK_SYS_CALL_VALUE__PLUSARGS = 1104,
    kTK_SYS_CALL_SETUP = 1107,
    kTK_SYS_CALL_HOLD = 1108,
    kTK_SYS_CALL_SETUPHOLD = 1109,
    kTK_SYS_CALL_RECOVERY = 1110,
    kTK_SYS_CALL_REMOVAL = 1111,
    kTK_SYS_CALL_RECREM = 1112,
    kTK_SYS_CALL_SKEW = 1113,
    kTK_SYS_CALL_TIMESKEW = 1114,
    kTK_SYS_CALL_FULLSKEW = 1115,
    kTK_SYS_CALL_PERIOD = 1116,
    kTK_SYS_CALL_WIDTH = 1117,
    kTK_SYS_CALL_NOCHANGE = 1118,

    kTK_SYS_CALL_ASSERTKILL = 1200,
    kTK_SYS_CALL_ASSERTOFF = 1201,
    kTK_SYS_CALL_ASSERTON = 1202,
    kTK_SYS_CALL_BITS = 1203,
    kTK_SYS_CALL_BITSTOSHORTREAL = 1204,
    kTK_SYS_CALL_CAST = 1205,
    kTK_SYS_CALL_COUNTONES = 1206,
    kTK_SYS_CALL_DIMENSIONS = 1207,
    kTK_SYS_CALL_ERROR = 1208,
    kTK_SYS_CALL_EXIT = 1209,
    kTK_SYS_CALL_FATAL = 1210,
    kTK_SYS_CALL_FELL = 1211,
    kTK_SYS_CALL_HIGH = 1212,
    kTK_SYS_CALL_INCREMENT = 1213,
    kTK_SYS_CALL_INFO = 1214,
    kTK_SYS_CALL_INSET = 1215,
    kTK_SYS_CALL_INSETZ = 1216,
    kTK_SYS_CALL_ISUNKNOWN = 1217,
    kTK_SYS_CALL_LEFT = 1218,
    kTK_SYS_CALL_LENGTH = 1219,
    kTK_SYS_CALL_LOW = 1220,
    kTK_SYS_CALL_ONEHOT = 1221,
    kTK_SYS_CALL_PAST = 1222,
    kTK_SYS_CALL_RIGHT = 1223,
    kTK_SYS_CALL_ROOT = 1224,
    kTK_SYS_CALL_ROSE = 1225,
    kTK_SYS_CALL_SHORTREALTOBITS = 1226,
    kTK_SYS_CALL_SRANDOM = 1227,
    kTK_SYS_CALL_STABLE = 1228,
    kTK_SYS_CALL_URANDOM = 1229,
    kTK_SYS_CALL_URANDOM_RANGE = 1230,
    kTK_SYS_CALL_WARNING = 1231,

    kTK_SYS_CALL_ONEHOT0 = 1232,
    kTK_SYS_CALL_COVERAGE_CONTROL = 1233,
    kTK_SYS_CALL_COVERAGE_MERGE = 1234,
    kTK_SYS_CALL_COVERAGE_SAVE = 1235,
    kTK_SYS_CALL_GET_COVERAGE = 1236,
    kTK_SYS_CALL_ISUNBOUNDED = 1237,
    kTK_SYS_CALL_LOAD_COVERAGE_DB = 1238,
    kTK_SYS_CALL_SAMPLED = 1241,
    kTK_SYS_CALL_SET_COVERAGE_DB_NAME = 1242,
    kTK_SYS_CALL_SIZE = 1243,
    kTK_SYS_CALL_TYPENAME = 1245,
    kTK_SYS_CALL_TYPEOF = 1246,
    kTK_SYS_CALL_UNIT = 1247,
    kTK_SYS_CALL_WRITEMEMB = 1248,
    kTK_SYS_CALL_WRITEMEMH = 1249,

    kTK_METHOD_ATOBIN = 1251,
    kTK_METHOD_ATOHEX = 1252,
    kTK_METHOD_ATOI = 1253,
    kTK_METHOD_ATOOCT = 1254,
    kTK_METHOD_ATOREAL = 1255,
    kTK_METHOD_BACK = 1256,
    kTK_METHOD_BINTOA = 1257,
    kTK_METHOD_CLEAR = 1258,
    kTK_METHOD_COMPARE = 1259,
    kTK_METHOD_CONSTRAINT_MODE = 1260,
    kTK_METHOD_DATA = 1261,
    kTK_METHOD_DELETE = 1262,
    kTK_METHOD_EMPTY = 1263,
    kTK_METHOD_EQ = 1264,
    kTK_METHOD_ERASE = 1265,
    kTK_METHOD_ERASE_RANGE = 1266,
    kTK_METHOD_EXISTS = 1267,
    kTK_METHOD_FIRST = 1268,
    kTK_METHOD_FRONT = 1269,
    kTK_METHOD_GETC = 1270,
    kTK_METHOD_HEXTOA = 1271,
    kTK_METHOD_ICOMPARE = 1272,
    kTK_METHOD_INSERT = 1273,
    kTK_METHOD_INSERT_RANGE = 1274,
    kTK_METHOD_ITOA = 1275,
    kTK_METHOD_LAST = 1276,
    kTK_METHOD_LEN = 1277,
    kTK_METHOD_NAME = 1278,
    kTK_METHOD_NEQ = 1279,
    kTK_METHOD_NEXT = 1280,
    kTK_METHOD_NUM = 1281,
    kTK_METHOD_OCTTOA = 1282,

    kTK_METHOD_POP_BACK = 1283,
    kTK_METHOD_POP_FRONT = 1284,
    kTK_METHOD_POST_RANDOMIZE = 1285,
    kTK_METHOD_PRE_RANDOMIZE = 1286,
    kTK_METHOD_PREV = 1287,
    kTK_METHOD_PURGE = 1288,
    kTK_METHOD_PUSH_BACK = 1289,
    kTK_METHOD_PUSH_FRONT = 1290,
    kTK_METHOD_PUTC = 1291,
    kTK_METHOD_RAND_MODE = 1292,
    kTK_METHOD_RANDOMIZE = 1293,
    kTK_METHOD_REALTOA = 1294,
    kTK_METHOD_SET = 1295,
    kTK_METHOD_SIZE = 1296,
    kTK_METHOD_START = 1297,
    kTK_METHOD_SUBSTR = 1298,
    kTK_METHOD_SWAP = 1299,
    kTK_METHOD_TOLOWER = 1300,
    kTK_METHOD_TOUPPER = 1301,

    kTK_METHOD_AND = 1302,
    kTK_METHOD_AWAIT = 1303,
    kTK_METHOD_FIND_FIRST = 1304,
    kTK_METHOD_FIND_FIRST_INDEX = 1305,
    kTK_METHOD_FIND_INDEX = 1306,
    kTK_METHOD_FIND_LAST = 1307,
    kTK_METHOD_FIND_LAST_INDEX = 1308,
    kTK_METHOD_FINISH = 1309,
    kTK_METHOD_FIND = 1310,
    kTK_METHOD_GET_RANDSTATE = 1311,
    kTK_METHOD_KILL = 1312,
    kTK_METHOD_MAX = 1313,
    kTK_METHOD_MIN = 1314,
    kTK_METHOD_NEW = 1315,
    kTK_METHOD_OR = 1316,
    kTK_METHOD_PROCESS = 1317,
    kTK_METHOD_PRODUCT = 1318,
    kTK_METHOD_RESUME = 1319,
    kTK_METHOD_REVERSE = 1320,
    kTK_METHOD_RSORT = 1321,
    kTK_METHOD_SELF = 1322,
    kTK_METHOD_SET_RANDSTATE = 1323,
    kTK_METHOD_SHUFFLE = 1324,
    kTK_METHOD_SIE = 1325,
    kTK_METHOD_SORT = 1326,
    kTK_METHOD_STATUS = 1327,
    kTK_METHOD_SUM = 1328,
    kTK_METHOD_SUSPEND = 1329,
    kTK_METHOD_UNIQUE = 1330,
    kTK_METHOD_UNIQUE_INDEX = 1331,
    kTK_METHOD_XOR = 1332,
    kTK_METHOD_ENDED = 1333,
    kTK_METHOD_MATCHED = 1334,
    kTK_SYS_CALL_UNPACKED_DIMENSIONS = 1340,
    kTK_SYS_CALL_COVERAGE_GET_MAX = 1341,
    kTK_SYS_CALL_COVERAGE_GET = 1342,
    kTK_SYS_CALL_DUMPVARS = 1343,
    kTK_METHOD_INDEX = 1345,
    kTK_SEQ_AND = 1346,
    kTK_PROPERTY_AND = 1347,
    kTK_SEQ_OR = 1348,
    kTK_PROPERTY_OR = 1349,
    kTK_METHOD_GET_COVERAGE = 1350,
    kTK_METHOD_GET_INST_COVERAGE = 1351,
    kTK_METHOD_SET_INST_NAME = 1352,
    kTK_METHOD_STOP = 1353,
    kTK_METHOD_SAMPLE = 1354,
    kTK_METHOD_TRIGGERED = 1355,

    kTK_SYS_CALL_DUMPALL = 1356,
    kTK_SYS_CALL_DUMPON = 1357,
    kTK_SYS_CALL_DUMPOFF = 1358,
    kTK_SYS_CALL_DUMPFILE = 1359,
    kTK_SYS_CALL_DUMPLIMIT = 1360,
    kTK_SYS_CALL_DUMPFLUSH = 1361,
    kTK_SYS_CALL_DUMPPORTS = 1362,
    kTK_SYS_CALL_DUMPPORTSON = 1363,
    kTK_SYS_CALL_DUMPPORTSOFF = 1364,
    kTK_SYS_CALL_DUMPPORTSALL = 1365,
    kTK_SYS_CALL_DUMPPORTSLIMIT = 1366,
    kTK_SYS_CALL_DUMPPORTSFLUSH = 1367,
    kTK_SYS_CALL_FFLUSH = 1368,
    kTK_SYS_CALL_FEOF = 1369,

    kTK_SYS_CALL_CLOG2 = 1370,
    kTK_SYS_CALL_LN = 1371,
    kTK_SYS_CALL_LOG10 = 1372,
    kTK_SYS_CALL_EXP = 1373,
    kTK_SYS_CALL_SQRT = 1374,
    kTK_SYS_CALL_POW = 1375,
    kTK_SYS_CALL_FLOOR = 1376,
    kTK_SYS_CALL_CEIL = 1377,
    kTK_SYS_CALL_SIN = 1378,
    kTK_SYS_CALL_COS = 1379,
    kTK_SYS_CALL_TAN = 1380,
    kTK_SYS_CALL_ASIN = 1381,
    kTK_SYS_CALL_ACOS = 1382,
    kTK_SYS_CALL_ATAN = 1383,
    kTK_SYS_CALL_ATAN2 = 1384,
    kTK_SYS_CALL_HYPOT = 1385,
    kTK_SYS_CALL_SINH = 1386,
    kTK_SYS_CALL_COSH = 1387,
    kTK_SYS_CALL_TANH = 1388,
    kTK_SYS_CALL_ASINH = 1389,
    kTK_SYS_CALL_ACOSH = 1390,
    kTK_SYS_CALL_ATANH = 1391,

    kTK_SYS_CALL_ASSERTPASSON = 1392,
    kTK_SYS_CALL_ASSERTPASSOFF = 1393,
    kTK_SYS_CALL_ASSERTFAILON = 1394,
    kTK_SYS_CALL_ASSERTFAILOFF = 1395,
    kTK_SYS_CALL_ASSERTNONVACUOUSON = 1396,
    kTK_SYS_CALL_ASSERTVACUOUSOFF = 1397,
    kTK_SYS_CALL_PAST_GCLK = 1398,
    kTK_SYS_CALL_FELL_GCLK = 1399,
    kTK_SYS_CALL_CHANGED_GCLK = 1400,
    kTK_SYS_CALL_RISING_GCLK = 1401,
    kTK_SYS_CALL_STEADY_GCLK = 1402,
    kTK_SYS_CALL_CHANGED = 1403,
    kTK_SYS_CALL_ROSE_GCLK = 1404,
    kTK_SYS_CALL_STABLE_GCLK = 1405,
    kTK_SYS_CALL_FUTURE_GCLK = 1406,
    kTK_SYS_CALL_FALLING_GCLK = 1407,
    kTK_SYS_CALL_CHANGING_GCLK = 1408,

    kTK_SYS_CALL_GLOBAL_CLOCK = 1442,
    kTK_SYS_CALL_PAST_GLOBAL_CLOCK = 1443,
    kTK_SYS_CALL_ROSE_GLOBAL_CLOCK = 1444,
    kTK_SYS_CALL_FELL_GLOBAL_CLOCK = 1445,
    kTK_SYS_CALL_STABLE_GLOBAL_CLOCK = 1446,
    kTK_SYS_CALL_CHANGED_GLOBAL_CLOCK = 1447,
    kTK_SYS_CALL_FUTURE_GLOBAL_CLOCK = 1448,
    kTK_SYS_CALL_RISING_GLOBAL_CLOCK = 1449,
    kTK_SYS_CALL_FALLING_GLOBAL_CLOCK = 1450,
    kTK_SYS_CALL_STEADY_GLOBAL_CLOCK = 1451,
    kTK_SYS_CALL_CHANGING_GLOBAL_CLOCK = 1452,
    kTK_SEQ_SP_AND = 1453,
    kTK_SEQ_FM_AND = 1454,
    kTK_SP_NOT = 1455,
    kTK_UNCONSTRAINT = 1456,
    kTK_SYS_CALL_PSPRINTF = 1457,
    kTK_SYS_CALL_COUNTBITS = 1458,
    kTK_SYS_CALL_SYSTEM = 1459,
    kTK_SYS_CALL_SFORMATF = 1460,
    kTK_SYS_CALL_INFERRED_CLOCK = 1461,
    kTK_SYS_CALL_INFERRED_DISABLE = 1462,

    // Functional Coverage
    kTK_DEFAULT_BIN = 1463,
    kTK_DEFAULT_SEQUENCE = 1464,
    kTK_OPTION = 1465,
    kTK_TYPE_OPTION = 1466,

    // $assertcontrol token
    kTK_SYS_CALL_ASSERTCONTROL = 1467,

    // Customized tokens, you may need to update GetBitSetIndexOfQualifier method when you add new token.
    kTK_CUSTOM_ESCAPED_NAME_ORIGIN = 1469,
    kTK_CUSTOM_ESCAPED_NAME_AFTER_ELAB = 1470,
    kTK_CUSTOM_GENERATE_ELAB_CREATED = 1471,
    kTK_CUSTOM_LIFETIME_STATIC = 1472,  // distinguish static access in class

    // type parameter in un-instantiated class could have null init value, case:
    // bcd_sv_class_intrfclass_intrfclass7_intrfclass7
    kTK_CUSTOM_PARAMETER_EMPTY_VALUE = 1473,

    // Edge control specifiers
    kTK_EDGE_01 = 1474,
    kTK_EDGE_10 = 1475,

    // type assertion generate for sequence.trigger(eg. SequenceTriggerRewritePass)
    kTK_CUSTOM_ASSERT = 1476,
    // built-in methods 'match/prematch/postmatch' are defined in System Verilog 3.1a, but deleted in IEEE 1800
    kTK_METHOD_MATCH = 1477,
    kTK_METHOD_PREMATCH = 1478,
    kTK_METHOD_POSTMATCH = 1479,

    /// method of class semaphore/mailbox from std package
    kTK_METHOD_PUT = 1480,
    kTK_METHOD_GET = 1481,
    kTK_METHOD_TRY_GET = 1482,
    kTK_METHOD_TRY_PUT = 1483,
    kTK_METHOD_PEEK = 1484,
    kTK_METHOD_TRY_PEEK = 1485,

    /// string method not defined in LRM
    kTK_METHOD_BACKREF = 1486,
    kTK_SYS_CALL_DISABLE_WARNINGS = 1487,
    kTK_SYS_CALL_ENABLE_WARNINGS = 1488,
};
}  // namespace frontend::xcdb

```

---

> 💡 **提示**: 使用支持大纲的Markdown查看器可以方便地导航文档结构
