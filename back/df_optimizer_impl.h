// #pragma once
// #include "df_framework.h"
// #include "df_reaching_defs.h"
// #include "df_avail_exprs.h"
// #include "df_live_vars.h"
// #include "df_cfg_build.h"
// #include "ast/node/xc_stmt.h"
// #include "ast/node/xc_expr.h"
// #include "ast/node/xc_number.h"
// #include "ast/node/xc_scope.h"
// #include "ast/api/xc_visitor.h"
// #include "ast/node/xc_builder.h"
// #include <iostream>
// #include <algorithm>
// #include <unordered_map>
// #include <unordered_set>
// #include <vector>

// namespace df {
// using namespace frontend::xcdb;

// // ========== 工具函数 ==========

// // 从语句获取左值表达式
// inline XCExpr* getLeftExpr(XCStmt* stmt) {
//     if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) return ba->GetLeft();
//     if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) return nba->GetLeft();
//     if (auto* ca = dynamic_cast<XCAssign*>(stmt)) return ca->GetLeft();
//     if (auto* force = dynamic_cast<XCForce*>(stmt)) return force->GetLeft();
//     return nullptr;
// }

// // 从语句获取右值表达式
// inline XCExpr* getRightExpr(XCStmt* stmt) {
//     if (auto* ba = dynamic_cast<XCBlockingAssign*>(stmt)) return ba->GetRight();
//     if (auto* nba = dynamic_cast<XCNonBlockingAssign*>(stmt)) return nba->GetRight();
//     if (auto* ca = dynamic_cast<XCAssign*>(stmt)) return ca->GetRight();
//     return nullptr;
// }

// // 收集表达式中的所有变量引用
// inline void collectVarRefs(XCExpr* expr, std::unordered_set<const void*>& vars) {
//     if (!expr) return;
//     if (auto* ref = dynamic_cast<XCRefExpr*>(expr)) {
//         if (auto* tgt = ref->GetTarget()) vars.insert(tgt);
//     }
//     // 递归处理子表达式
//     if (auto* bin = dynamic_cast<XCBinary*>(expr)) {
//         collectVarRefs(bin->GetLeft(), vars);
//         collectVarRefs(bin->GetRight(), vars);
//     } else if (auto* unary = dynamic_cast<XCUnary*>(expr)) {
//         collectVarRefs(unary->GetArg(), vars);
//     } else if (auto* ternary = dynamic_cast<XCTernary*>(expr)) {
//         collectVarRefs(ternary->GetIfExpr(), vars);
//         collectVarRefs(ternary->GetThenExpr(), vars);
//         collectVarRefs(ternary->GetElseExpr(), vars);
//     } else if (auto* indexed = dynamic_cast<XCIndexedExpr*>(expr)) {
//         collectVarRefs(indexed->GetPrefix(), vars);
//         // 遍历所有索引表达式
//         for (auto it = indexed->BeginIndex(); it != indexed->EndIndex(); ++it) {
//             collectVarRefs(*it, vars);
//         }
//     }
// }






// } // namespace df

