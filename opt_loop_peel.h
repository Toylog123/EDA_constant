/********************************************************************
 *  局部数组循环剥离（local_array_loop_peel）——完整可编译版
 *  1. 循环体内只允许一个目标数组；
 *  2. 该数组必须是局部信号（kSigFlag_Local）；
 *  3. 左值只能是 arr[i] 形式；
 *  4. 右值允许出现：
 *        - arr[i] 形式（同一数组）
 *        - 局部变量
 *        - 常量（整型、位宽、参数）
 *  5. 循环体外一旦出现非常量索引访问目标数组，立即放弃；
 *  6. 常量索引长度≤200，逐点展开；
 *  7. 循环变量初始值：从 while 位置向前倒序扫描，取最近一条常量赋值；
 *  8. 展开后**直接替换原 while 语句**，不再保留剩余循环。
 ********************************************************************/

 #include <algorithm>
 #include <unordered_set>
 #include <vector>
 #include "ast/api/xc_visitor.h"
 #include "ast/node/xc_builder.h"
 #include "ast/node/xc_expr.h"
 #include "ast/node/xc_scope.h"
 #include "ast/node/xc_stmt.h"
 #include "util.h"
 
 namespace df {
 using namespace frontend::xcdb;
 
 /* ---------- 基础工具 ---------- */
 static bool isLoopVar(XCExpr* e, const STRING::StrID& varName) {
   if (!e)
     return false;
   if (auto* ref = dynamic_cast<XCRefExpr*>(e))
     return ref->GetName() == varName;
   return false;
 }
 
 static bool isLocalVar(const void* obj) {
   if (!obj)
     return false;
   if (auto* sig = dynamic_cast<const XCBaseSig*>(static_cast<const XCNode*>(obj))) {
     XCScope* scope = sig->GetUpperScope();
     if (!scope)
       return false;
     // Treat variables whose immediate defining scope is not the module itself as "local".
     if (dynamic_cast<XCModule*>(scope))
       return false;
     return true;
   }
   return false;
 }
 
 /* ---------- 常量判断 ---------- */
 static bool isConstExpr(XCExpr* e) {
   if (!e)
     return false;
   return e->IsConstExpr();
 }
 
 /* ---------- 把“常量区间”展开成逐点下标（长度≤200） ---------- */
 static void expandConstRange(XCExpr* range, int& lo, int& hi, bool& ok) {
   ok = false;
   lo = hi = -1;
   if (!range)
     return;
 
   if (auto* slice = dynamic_cast<XCIndexedExpr*>(range)) {
     if (slice->GetIndexes().size() != 2)
       return;
     auto it = slice->GetIndexes().begin();
     XCExpr* base = *it++;
     XCExpr* len = *it;
     int b = -1, l = -1;
     if (auto* bv = dynamic_cast<XCIntVal*>(base->ConstVal(0, nullptr)))
       b = bv->GetIntValue();
     else if (auto* br = dynamic_cast<XCRadixVal*>(base->ConstVal(0, nullptr)))
       b = br->GetIntValue();
     if (auto* lv = dynamic_cast<XCIntVal*>(len->ConstVal(0, nullptr)))
       l = lv->GetIntValue();
     else if (auto* lr = dynamic_cast<XCRadixVal*>(len->ConstVal(0, nullptr)))
       l = lr->GetIntValue();
     if (b < 0 || l <= 0 || l > 200)
       return;
     lo = b;
     hi = b + l - 1;
     ok = true;
     return;
   }
 
   if (auto* idxed = dynamic_cast<XCIndexedExpr*>(range)) {
     if (idxed->GetIndexes().size() != 1)
       return;
     XCExpr* ix = *idxed->GetIndexes().begin();
     int v = -1;
     if (auto* iv = dynamic_cast<XCIntVal*>(ix->ConstVal(0, nullptr)))
       v = iv->GetIntValue();
     else if (auto* rv = dynamic_cast<XCRadixVal*>(ix->ConstVal(0, nullptr)))
       v = rv->GetIntValue();
     if (v < 0)
       return;
     lo = v;
     hi = v;
     ok = true;
     return;
   }
 
   if (auto* xr = dynamic_cast<XCRange*>(range)) {
     int left = -1, right = -1;
     if (auto* lv = dynamic_cast<XCIntVal*>(xr->GetLeft()->ConstVal(0, nullptr)))
       left = lv->GetIntValue();
     else if (auto* lrv =
                  dynamic_cast<XCRadixVal*>(xr->GetLeft()->ConstVal(0, nullptr)))
       left = lrv->GetIntValue();
     if (auto* rv =
             dynamic_cast<XCIntVal*>(xr->GetRight()->ConstVal(0, nullptr)))
       right = rv->GetIntValue();
     else if (auto* rrv = dynamic_cast<XCRadixVal*>(
                  xr->GetRight()->ConstVal(0, nullptr)))
       right = rrv->GetIntValue();
     if (left < 0 || right < 0)
       return;
     lo = std::min(left, right);
     hi = std::max(left, right);
     int len = hi - lo + 1;
     if (len <= 0 || len > 200)
       return;
     ok = true;
     return;
   }
 }
 
 /* ---------- 关键：循环体外扫一遍，发现非常量索引访问 arr 就置 dirty ----------
  */
 static void collectConstAndCheckNonConstOutsideLoop(
     XCProcess* proc,
     const void* arr,
     std::unordered_set<int>& out,
     bool& dirty,
     XCStmt* loopBodyToSkip) {
   struct Collector : public XCVisitor {
     const void* target;
     std::unordered_set<int>& idx;
     bool& dirty;
     XCStmt* loopBodyToSkip;
 
     Collector(const void* a,
               std::unordered_set<int>& o,
               bool& d,
               XCStmt* lb)
         : target(a), idx(o), dirty(d), loopBodyToSkip(lb) {}
 
     void VisitXCWhile(XCWhile* w) override {
       if (w == loopBodyToSkip)
         return;
       TraverseXCWhile(w);
     }
 
     void VisitXCIndexedExpr(XCIndexedExpr* e) override {
       if (dirty)
         return;
       if (pickDefinedVar(e) != target) {
         TraverseXCIndexedExpr(e);
         return;
       }
 
       int lo, hi;
       bool ok = false;
       expandConstRange(e, lo, hi, ok);
       if (ok) {
         for (int i = lo; i <= hi; ++i)
           idx.insert(i);
         return;
       }
 
       dirty = true;
     }
 
     void VisitXCRange(XCRange* r) override {
       if (dirty)
         return;
       if (pickDefinedVar(r) != target) {
         TraverseXCRange(r);
         return;
       }
 
       int lo, hi;
       bool ok = false;
       expandConstRange(r, lo, hi, ok);
       if (ok) {
         for (int i = lo; i <= hi; ++i)
           idx.insert(i);
         return;
       }
 
       dirty = true;
     }
   };
 
   dirty = false;
   Collector c(arr, out, dirty, loopBodyToSkip);
   if (proc && proc->GetStmt())
     proc->GetStmt()->Accept(c);
 }
 
 /* ---------- 工具：循环体内语法检查（左值只能是 arr[i] 且 arr 局部；右值允许
  * arr[i]、局部变量、常量） ---------- */
 static bool checkLoopBodyStrictAndLocal(XCStmt* body,
                                         const STRING::StrID& idxName,
                                         const void* arr) {
   struct Checker : public XCVisitor {
     STRING::StrID idx;
     const void* arr;
     bool ok = true;
 
     Checker(const STRING::StrID& n, const void* a) : idx(n), arr(a) {}
 
     bool checkLeft(XCExpr* lhs) {
       if (!lhs)
         return false;
       if (auto* idxed = dynamic_cast<XCIndexedExpr*>(lhs)) {
         if (pickDefinedVar(idxed) != arr)
           return false;
         if (!isLocalVar(arr))
           return false;
         const auto& indexes = idxed->GetIndexes();
         if (indexes.size() != 1)
           return false;
         auto it = indexes.begin();
         return it != indexes.end() && isLoopVar(*it, idx);
       }
       if (auto* ref = dynamic_cast<XCRefExpr*>(lhs)) {
         if (ref->GetName() == idx)
           return true;
         return isLocalVar(ref->GetTarget());
       }
       return false;
     }
 
     void VisitXCBlockingAssign(XCBlockingAssign* node) override {
       if (!ok || !node)
         return;
       if (!checkLeft(node->GetLeft())) {
         ok = false;
         return;
       }
       if (auto* rhs = node->GetRight())
         rhs->Accept(*this);
     }
 
     void VisitXCNonBlockingAssign(XCNonBlockingAssign* node) override {
       if (!ok || !node)
         return;
       if (!checkLeft(node->GetLeft())) {
         ok = false;
         return;
       }
       if (auto* rhs = node->GetRight())
         rhs->Accept(*this);
     }
 
     void VisitXCAssign(XCAssign* node) override {
       if (!ok || !node)
         return;
       if (!checkLeft(node->GetLeft())) {
         ok = false;
         return;
       }
       if (auto* rhs = node->GetRight())
         rhs->Accept(*this);
     }
 
     void VisitXCIndexedExpr(XCIndexedExpr* e) override {
       if (!ok || !e)
         return;
       if (auto* prefix = e->GetPrefix())
         prefix->Accept(*this);
       for (auto* sub : e->GetIndexes())
         if (sub)
           sub->Accept(*this);
       const void* var = pickDefinedVar(e);
       if (var == arr) {
         const auto& lst = e->GetIndexes();
         if (lst.size() != 1) {
           ok = false;
           return;
         }
         auto it = lst.begin();
         if (it == lst.end() || !isLoopVar(*it, idx))
           ok = false;
       } else if (var) {
         ok = false;
       }
     }
 
     void VisitXCRefExpr(XCRefExpr* e) override {
       if (!ok || !e)
         return;
       if (e->GetName() == idx)
         return;  // loop var allowed
       if (!isLocalVar(e->GetTarget()))
         ok = false;
     }
 
     void VisitXCBinary(XCBinary* e) override {
       if (!ok || !e)
         return;
       if (auto* left = e->GetLeft())
         left->Accept(*this);
       if (!ok)
         return;
       if (auto* right = e->GetRight())
         right->Accept(*this);
     }
 
     void VisitXCUnary(XCUnary* e) override {
       if (!ok || !e)
         return;
       if (auto* arg = e->GetArg())
         arg->Accept(*this);
     }
 
     void VisitXCTernary(XCTernary* e) override {
       if (!ok || !e)
         return;
       if (auto* cond = e->GetIfExpr())
         cond->Accept(*this);
       if (!ok)
         return;
       if (auto* t = e->GetThenExpr())
         t->Accept(*this);
       if (!ok)
         return;
       if (auto* f = e->GetElseExpr())
         f->Accept(*this);
     }
 
     void VisitXCFunctionCall(XCFunctionCall* e) override {
       if (!ok || !e)
         return;
       for (auto* arg : e->GetArgs())
         if (arg)
           arg->Accept(*this);
     }
 
     void VisitXCExpr(XCExpr* e) override {
       if (!ok || !e)
         return;
       if (isConstExpr(e))
         return;
       // For expressions that are not explicitly handled, conservatively reject.
       ok = false;
     }
   };
 
   Checker ck(idxName, arr);
   if (body)
     body->Accept(ck);
   return ck.ok;
 }
 
 /* ---------- 条件与步长匹配（与之前相同） ---------- */
 static bool matchCondIcOnly(XCExpr* cond, STRING::StrID& idxNameOut, int& hi) {
   hi = -1;
   if (auto* bin = dynamic_cast<XCBinary*>(cond)) {
     token_type op = bin->GetOperator();
     if (op == kTK_LT || op == kTK_LEQ) {
       if (auto* ref = dynamic_cast<XCRefExpr*>(bin->GetLeft())) {
         idxNameOut = ref->GetName();
         if (auto* lit = bin->GetRight()->ConstVal(0, nullptr)) {
           int value = -1;
           if (auto* iv = dynamic_cast<XCIntVal*>(lit))
             value = iv->GetIntValue();
           else if (auto* rv = dynamic_cast<XCRadixVal*>(lit))
             value = rv->GetIntValue();
           if (value >= 0) {
             hi = (op == kTK_LEQ) ? value + 1 : value;
           }
         }
       }
     }
   }
   return hi >= 0;
 }
 
 static bool isPlusOne(XCExpr* expr, const STRING::StrID& idxName) {
   auto* bin = dynamic_cast<XCBinary*>(expr);
   if (!bin)
     return false;
   if (bin->GetOperator() != kTK_PLUS)
     return false;
   bool leftIsI = isLoopVar(bin->GetLeft(), idxName);
   bool rightIsI = isLoopVar(bin->GetRight(), idxName);
   int leftConst = -1;
   int rightConst = -1;
   if (auto* lit = bin->GetLeft()->ConstVal(0, nullptr)) {
     if (auto* iv = dynamic_cast<XCIntVal*>(lit))
       leftConst = iv->GetIntValue();
     else if (auto* rv = dynamic_cast<XCRadixVal*>(lit))
       leftConst = rv->GetIntValue();
   }
   if (auto* lit = bin->GetRight()->ConstVal(0, nullptr)) {
     if (auto* iv = dynamic_cast<XCIntVal*>(lit))
       rightConst = iv->GetIntValue();
     else if (auto* rv = dynamic_cast<XCRadixVal*>(lit))
       rightConst = rv->GetIntValue();
   }
   bool leftIs1 = (leftConst == 1);
   bool rightIs1 = (rightConst == 1);
   return (leftIsI && rightIs1) || (rightIsI && leftIs1);
 }
 
 static bool matchStepRelaxed(XCStmt* stepStmt, const STRING::StrID& idxName) {
   if (!stepStmt)
     return false;
   auto checkAssign = [&](auto* assign) -> bool {
     if (!assign)
       return false;
     if (!isLoopVar(assign->GetLeft(), idxName))
       return false;
     return isPlusOne(assign->GetRight(), idxName);
   };
   if (checkAssign(dynamic_cast<XCBlockingAssign*>(stepStmt)))
     return true;
   if (checkAssign(dynamic_cast<XCNonBlockingAssign*>(stepStmt)))
     return true;
   if (auto* procAssign = dynamic_cast<XCAssign*>(stepStmt)) {
     if (auto* left = procAssign->GetLeft()) {
       if (isLoopVar(left, idxName))
         return isPlusOne(procAssign->GetRight(), idxName);
     }
   }
   return false;
 }
 
/* ---------- 处理单个 while 循环 ---------- */
static bool processWhileLoop(XCWhile* wh, XCBeginEnd* parentBB,
                              XCIter<XCStmt*>& it, XCProcess* proc) {
  if (!wh)
    return false;

  /* 2.1 提取循环变量与边界 */
  STRING::StrID idxName;
  int hi = -1;
  if (!matchCondIcOnly(wh->GetCondition(), idxName, hi) || hi < 0) {
    return false;
  }

  /* 2.2 向前倒序扫描：找最近一条对循环变量的常量赋值 */
  XCNode* idxTarget = nullptr;
  int initVal = -1;
  if (!parentBB)
    return false;
  auto& stmts = const_cast<XCList<XCStmt*>&>(parentBB->GetStmts());
  auto scanIt = it;
  while (scanIt != stmts.begin()) {
    auto prevIt = scanIt;
    --prevIt;
    XCStmt* prevStmt = *prevIt;
    auto extractInit = [&](auto* assign) -> bool {
      if (!assign)
        return false;
      auto* lhsRef = dynamic_cast<XCRefExpr*>(assign->GetLeft());
      if (!lhsRef || lhsRef->GetName() != idxName)
        return false;
      XCExpr* rhs = assign->GetRight();
      auto* lit = rhs ? rhs->ConstVal(0, nullptr) : nullptr;
      int value = -1;
      if (lit) {
        if (auto* iv = dynamic_cast<XCIntVal*>(lit))
          value = iv->GetIntValue();
        else if (auto* rv = dynamic_cast<XCRadixVal*>(lit))
          value = rv->GetIntValue();
      }
      if (value < 0)
        return false;
      initVal = value;
      idxTarget = lhsRef->GetTarget();
      return true;
    };
    if (extractInit(dynamic_cast<XCBlockingAssign*>(prevStmt)) ||
        extractInit(dynamic_cast<XCNonBlockingAssign*>(prevStmt)) ||
        extractInit(dynamic_cast<XCAssign*>(prevStmt))) {
      break;
    }
    scanIt = prevIt;
  }
  if (initVal < 0 || !idxTarget) {
    return false;
  }

  /* 2.3 匹配步长 */
  auto* bodyBE = dynamic_cast<XCBeginEnd*>(wh->GetBody());
  if (!bodyBE) {
    return false;
  }
  auto& bodyStmts = const_cast<XCList<XCStmt*>&>(bodyBE->GetStmts());
  if (bodyStmts.empty()) {
    return false;
  }
  XCStmt* stepStmt = bodyStmts.back();
  if (!matchStepRelaxed(stepStmt, idxName)) {
    return false;
  }

  /* 2.4 收集所有被 i 写入的数组（唯一性检查） */
  struct CollectTargetArrays {
    STRING::StrID idx;
    std::unordered_set<const void*> arrays;
    explicit CollectTargetArrays(const STRING::StrID& n) : idx(n) {}
    void consider(XCExpr* lhs) {
      auto* idxed = dynamic_cast<XCIndexedExpr*>(lhs);
      if (!idxed)
        return;
      const auto& indexes = idxed->GetIndexes();
      if (indexes.size() != 1)
        return;
      auto itIndex = indexes.begin();
      if (itIndex == indexes.end() || !isLoopVar(*itIndex, idx))
        return;
      const void* arr = pickDefinedVar(idxed);
      if (arr)
        arrays.insert(arr);
    }
  } cta(idxName);

  struct WalkerCollect : public XCVisitor {
    CollectTargetArrays& ctx;
    explicit WalkerCollect(CollectTargetArrays& c) : ctx(c) {}
    void VisitXCBlockingAssign(XCBlockingAssign* node) override {
      if (!node)
        return;
      ctx.consider(node->GetLeft());
      if (auto* rhs = node->GetRight())
        rhs->Accept(*this);
    }
    void VisitXCNonBlockingAssign(XCNonBlockingAssign* node) override {
      if (!node)
        return;
      ctx.consider(node->GetLeft());
      if (auto* rhs = node->GetRight())
        rhs->Accept(*this);
    }
    void VisitXCAssign(XCAssign* node) override {
      if (!node)
        return;
      ctx.consider(node->GetLeft());
      if (auto* rhs = node->GetRight())
        rhs->Accept(*this);
    }
    void VisitXCBeginEnd(XCBeginEnd* node) override {
      TraverseXCBeginEnd(node);
    }
    void VisitXCBinary(XCBinary* node) override {
      TraverseXCBinary(node);
    }
    void VisitXCUnary(XCUnary* node) override {
      TraverseXCUnary(node);
    }
    void VisitXCTernary(XCTernary* node) override {
      TraverseXCTernary(node);
    }
    void VisitXCIndexedExpr(XCIndexedExpr* node) override {
      TraverseXCIndexedExpr(node);
    }
  } wc(cta);
  bodyBE->Accept(wc);
  if (cta.arrays.size() != 1) {
    if (DF_VERBOSE())
      std::cout << "[local_array_loop_peel] skip: " << cta.arrays.size()
                << " target arrays (need exactly 1)\n";
    return false;
  }
  const void* arr = *cta.arrays.begin();

  /* 2.5 关键：循环体外扫一遍，发现非常量索引访问 arr 就放弃 */
  std::unordered_set<int> need;
  bool dirty = false;
  collectConstAndCheckNonConstOutsideLoop(proc, arr, need, dirty, bodyBE);
  if (dirty) {
    if (DF_VERBOSE())
      std::cout << "[local_array_loop_peel] skip: non-const index "
                   "outside loop\n";
    return false;
  }
  if (need.empty()) {
    return false;
  }

  /* 2.6 循环体内语法检查 */
  if (!checkLoopBodyStrictAndLocal(bodyBE, idxName, arr)) {
    return false;
  }

  /* 2.7 生成展开序列 */
  xcu::sourcel::SourceL loc = wh->GetLoc();
  std::vector<int> sortedNeed(need.begin(), need.end());
  std::sort(sortedNeed.begin(), sortedNeed.end());
  std::vector<XCStmt*> repl;
  repl.reserve(sortedNeed.size() * 2);
  for (int k : sortedNeed) {
    XCExpr* idxAssignLeft = MakeRefExpr(idxTarget, loc);
    repl.push_back(
        MakeBlockingAssign(idxAssignLeft, nullptr, MakeIntVal(k, loc),
                           kTK_EQUAL, loc));

    XCStmt* bodyCopy = static_cast<XCStmt*>(bodyBE->Copy());
    if (auto* beCopy = dynamic_cast<XCBeginEnd*>(bodyCopy)) {
      auto& copyStmts = const_cast<XCList<XCStmt*>&>(beCopy->GetStmts());
      if (!copyStmts.empty()) {
        auto lastCopyIt = copyStmts.end();
        --lastCopyIt;
        XCConstIter<XCStmt*> lastCopyConst = lastCopyIt;
        beCopy->EraseStmt(lastCopyConst, true);
      }
    }
    repl.push_back(bodyCopy);
  }

  /* 2.8 直接替换：删除原 while，插入展开序列 */
  XCConstIter<XCStmt*> eraseIt = it;
  auto insertPos = parentBB->EraseStmt(eraseIt, true);
  for (auto* stmtNew : repl) {
    insertPos = parentBB->InsertStmt(insertPos, stmtNew);
    ++insertPos;
  }
  it = insertPos;

  if (DF_VERBOSE())
    std::cout << "[local_array_loop_peel] peeled " << sortedNeed.size()
              << " iters, while-loop removed\n";
  return true;
}

/* ---------- 递归遍历查找并处理所有 while 循环 ---------- */
static void findAndProcessWhileLoops(XCStmt* stmt, XCProcess* proc) {
  if (!stmt)
    return;

  // 处理 XCBeginEnd：遍历其语句列表
  if (auto* be = dynamic_cast<XCBeginEnd*>(stmt)) {
    auto& stmts = const_cast<XCList<XCStmt*>&>(be->GetStmts());
    for (auto it = stmts.begin(); it != stmts.end();) {
      XCStmt* s = *it;
      if (!s) {
        ++it;
        continue;
      }

      // 如果找到 while 循环，处理它
      if (auto* wh = dynamic_cast<XCWhile*>(s)) {
        bool processed = processWhileLoop(wh, be, it, proc);
        // 如果处理成功，it 已经被更新，不需要 ++it
        if (!processed) {
          // 处理失败，继续遍历 while 循环体
          if (auto* body = wh->GetBody()) {
            findAndProcessWhileLoops(body, proc);
          }
          ++it;
        }
        // 如果处理成功，it 已经指向新插入的语句之后，继续遍历
        continue;
      }

      // 递归处理其他语句类型
      findAndProcessWhileLoops(s, proc);
      ++it;
    }
    return;
  }

  // 处理 XCIfElse：递归处理 then 和 else 分支
  if (auto* ifelse = dynamic_cast<XCIfElse*>(stmt)) {
    if (auto* thenStmt = ifelse->GetThenStmt()) {
      findAndProcessWhileLoops(thenStmt, proc);
    }
    if (auto* elseStmt = ifelse->GetElseStmt()) {
      findAndProcessWhileLoops(elseStmt, proc);
    }
    return;
  }

  // 处理 XCWhile：递归处理循环体（虽然通常不会在这里，但为了完整性）
  if (auto* wh = dynamic_cast<XCWhile*>(stmt)) {
    if (auto* body = wh->GetBody()) {
      findAndProcessWhileLoops(body, proc);
    }
    return;
  }
}

/* ---------- 主入口 ---------- */
inline void opt_local_array_loop_peel(XCModule* mod) {
  if (!mod)
    return;
  if (DF_VERBOSE())
    std::cout << "[local_array_loop_peel] start\n";

  for (auto* proc : mod->GetProcesses()) {
    if (!proc)
      continue;
    XCStmt* top = proc->GetStmt();
    if (!top)
      continue;

    // 递归遍历查找并处理所有 while 循环
    findAndProcessWhileLoops(top, proc);
  }
  if (DF_VERBOSE())
    std::cout << "[local_array_loop_peel] done\n";
}
 
 }  // namespace df