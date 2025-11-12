#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "ast/node/xc_builder.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"
#include "ast/node/xc_stmt.h"
#include "util.h"

namespace df {
using namespace frontend::xcdb;

// 辅助结构
struct ArrayAssignInfo {
  XCContAssign* assign;
  XCIndexedExpr* indexedExpr;  // 左值
  const void* lhsBase;         // 左值数组变量
  int index;                   // 一维常量索引
  XCIndexedExpr* rhsIndexed;   // 右值（已确认是 in[idx] 形式）
  const void* rhsBase;         // 右值数组变量
};

// 检查是否为“单纯数组元素引用”并提取基变量与索引
static bool isPlainArrayElement(XCExpr* expr, const void*& baseVar, int& idx) {
  baseVar = nullptr;
  idx = -1;
  if (!expr)
    return false;

  XCIndexedExpr* idxExpr = dynamic_cast<XCIndexedExpr*>(expr);
  if (!idxExpr)
    return false;

  const auto& idxList = idxExpr->GetIndexes();
  if (idxList.size() != 1)
    return false;  // 仅一维

  // 用迭代器取首元素
  XCExpr* idxNode = *idxList.begin();
  if (!idxNode || !idxNode->IsConstExpr(nullptr))
    return false;

  // 提取常量索引值
  if (auto* val = idxNode->ConstVal(0, nullptr)) {
    if (auto* intVal = dynamic_cast<XCIntVal*>(val)) {
      idx = intVal->GetIntValue();
    } else if (auto* radixVal = dynamic_cast<XCRadixVal*>(val)) {
      idx = radixVal->GetIntValue();
    } else {
      return false;
    }
  } else {
    return false;
  }

  baseVar = pickDefinedVar(expr);
  return baseVar != nullptr;
}

// 主优化入口
inline void opt_assign(XCModule* mod) {
  if (!mod)
    return;

  if (DF_VERBOSE()) {
    std::cout << "[opt_assign] Conservative merge start" << std::endl;
  }

  const auto& contAssigns = mod->GetContAssigns();
  std::unordered_map<const void*, std::vector<ArrayAssignInfo>>
      map;  // key = 左值数组变量

  // 1. 收集：只留“res[i]=in[i]”且左右索引相同
  for (auto* assign : contAssigns) {
    if (!assign)
      continue;

    XCExpr* left = assign->GetLeft();
    XCExpr* right = assign->GetRight();
    if (!left || !right)
      continue;

    const void* lhsBase = nullptr;
    int lhsIdx = -1;
    if (!isPlainArrayElement(left, lhsBase, lhsIdx))
      continue;

    const void* rhsBase = nullptr;
    int rhsIdx = -1;
    if (!isPlainArrayElement(right, rhsBase, rhsIdx))
      continue;

    if (lhsIdx != rhsIdx || lhsBase == rhsBase)
      continue;  // 索引相同且不同数组

    // 确认左右都是数组类型
    XCBaseSig* lhsSig = nullptr;
    if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(lhsBase)))
      lhsSig = dynamic_cast<XCBaseSig*>(node);
    if (!lhsSig)
      continue;
    XCType* lhsType = lhsSig->GetSigXCType();
    if (!dynamic_cast<XCUnpackedArrayType*>(lhsType) &&
        !dynamic_cast<XCPackedArrayType*>(lhsType))
      continue;

    XCBaseSig* rhsSig = nullptr;
    if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(rhsBase)))
      rhsSig = dynamic_cast<XCBaseSig*>(node);
    if (!rhsSig)
      continue;
    XCType* rhsType = rhsSig->GetSigXCType();
    if (!dynamic_cast<XCUnpackedArrayType*>(rhsType) &&
        !dynamic_cast<XCPackedArrayType*>(rhsType))
      continue;

    ArrayAssignInfo info;
    info.assign = assign;
    info.indexedExpr = dynamic_cast<XCIndexedExpr*>(left);
    info.lhsBase = lhsBase;
    info.index = lhsIdx;
    info.rhsIndexed = dynamic_cast<XCIndexedExpr*>(right);
    info.rhsBase = rhsBase;

    map[lhsBase].push_back(info);
  }

  if (map.empty()) {
    if (DF_VERBOSE()) {
      std::cout << "[opt_assign] No eligible res[i]=in[i] found" << std::endl;
    }
    return;
  }

  xcu::sourcel::SourceL loc = map.begin()->second[0].assign->GetLoc();
  std::unordered_set<XCContAssign*> toRemove;  // 防重复删除

  // 2. 对每个左值数组变量，按索引排序并找连续区间
  for (auto& [lhsBase, infos] : map) {
    if (infos.empty())
      continue;

    // 按索引升序
    std::sort(infos.begin(), infos.end(),
              [](const ArrayAssignInfo& a, const ArrayAssignInfo& b) {
                return a.index < b.index;
              });

    // 提取索引序列
    std::vector<int> idxs;
    for (auto& info : infos)
      idxs.push_back(info.index);

    // 找连续区间（步长=1）
    std::vector<std::pair<int, int>> ranges;
    int start = idxs[0], end = idxs[0];
    for (size_t i = 1; i < idxs.size(); ++i) {
      if (idxs[i] == end + 1) {
        end = idxs[i];
      } else {
        ranges.push_back({start, end});
        start = end = idxs[i];
      }
    }
    ranges.push_back({start, end});

    // 3. 为每段连续区间生成一条 assign
    XCBaseSig* lhsSig = nullptr;
    if (auto* node = const_cast<XCNode*>(static_cast<const XCNode*>(lhsBase)))
      lhsSig = dynamic_cast<XCBaseSig*>(node);
    if (!lhsSig)
      continue;
    XCRefExpr* lhsRef = MakeRefExpr(lhsSig, loc);
    if (!lhsRef)
      continue;

    XCBaseSig* rhsSig = nullptr;
    if (auto* node =
            const_cast<XCNode*>(static_cast<const XCNode*>(infos[0].rhsBase)))
      rhsSig = dynamic_cast<XCBaseSig*>(node);
    if (!rhsSig)
      continue;
    XCRefExpr* rhsRef = MakeRefExpr(rhsSig, loc);
    if (!rhsRef)
      continue;

    for (auto [lo, hi] : ranges) {
      // LHS 索引
      XCExpr* lhsIdx =
          (lo == hi)
              ? static_cast<XCExpr*>(MakeIntVal(lo, loc))
              : static_cast<XCExpr*>(MakeRange(
                    MakeIntVal(lo, loc), MakeIntVal(hi, loc), kTK_UNDEF, loc));
      XCIndexedExpr* newLHS = MakeIndexedExpr(loc);
      newLHS->SetPrefix(lhsRef);
      newLHS->AppendIndex(lhsIdx);

      // RHS 索引（与 LHS 完全相同）
      XCExpr* rhsIdx =
          (lo == hi)
              ? static_cast<XCExpr*>(MakeIntVal(lo, loc))
              : static_cast<XCExpr*>(MakeRange(
                    MakeIntVal(lo, loc), MakeIntVal(hi, loc), kTK_UNDEF, loc));
      XCIndexedExpr* newRHS = MakeIndexedExpr(loc);
      newRHS->SetPrefix(rhsRef);
      newRHS->AppendIndex(rhsIdx);

      // 生成新 assign
      XCContAssign* newAssign = mod->MakeContAssign(newLHS, newRHS, loc);
      if (!newAssign)
        continue;

      if (DF_VERBOSE()) {
        std::cout << "[opt_assign] Merge range [" << lo << ":" << hi << "]"
                  << std::endl;
      }

      // 收集旧语句
      for (auto& info : infos) {
        if (info.index >= lo && info.index <= hi)
          toRemove.insert(info.assign);
      }
    }
  }

  // 4. 删除旧语句
  for (auto* old : toRemove)
    mod->RemoveContAssign(old, false);

  if (DF_VERBOSE()) {
    std::cout << "[opt_assign] Removed " << toRemove.size()
              << " original assigns" << std::endl;
  }
}

}  // namespace df