#pragma once
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <functional>
#include <string>
#include <iosfwd>
#include <type_traits>
#include "ast/api/xc_listener.h"
#include "ast/node/xc_stmt.h"
#include "ast/node/xc_expr.h"
#include "ast/node/xc_scope.h"

namespace df {

// ---- 基本块 / CFG ----
struct StmtRef {
    frontend::xcdb::XCNode* stmt{};
};

struct BasicBlock {
    int id{-1};
    std::vector<StmtRef> stmts;
    std::vector<BasicBlock*> succ, pred;
};

struct CFG {
    std::vector<std::unique_ptr<BasicBlock>> blocks;
    BasicBlock* entry{};
    BasicBlock* exit{};

    BasicBlock* newBlock() {
        auto b = std::make_unique<BasicBlock>();
        b->id = (int)blocks.size();
        auto p = b.get();
        blocks.emplace_back(std::move(b));
        return p;
    }

    /// @brief 输出图内容
    /// @param os 输出流
    void dump_to_file(std::ostream& os) {
        os << "CFG:" << std::endl;
        std::unordered_set<int> blockSet;
        for(auto& block : blocks) {
            DumpBlock(os, *block, 1);
        }
    }

    void dump_to_console() {
        
        std::cout << "    [CFG] blocks = " << blocks.size() << std::endl;
        for (auto &up : blocks) {
            auto *bb = up.get();
            std::cout << "      BB#" << bb->id
                      << " preds=" << bb->pred.size();
            // 打印每个前驱基本块的 id
            if (!bb->pred.empty()) {
                std::cout << " [";
                bool first = true;
                for (auto *pred : bb->pred) {
                    if (!first) std::cout << ", ";
                    std::cout << "BB#" << pred->id;
                    first = false;
                }
                std::cout << "]";
            }
            std::cout << " succs=" << bb->succ.size();
            // 打印每个后继基本块的 id
            if (!bb->succ.empty()) {
                std::cout << " [";
                bool first = true;
                for (auto *succ : bb->succ) {
                    if (!first) std::cout << ", ";
                    std::cout << "BB#" << succ->id;
                    first = false;
                }
                std::cout << "]";
            }
            std::cout << std::endl;
        }
    }

    private:
    /// @brief 输出block内容
    /// @param os 输出流
    /// @param name 块名称
    /// @param b 块对象
    /// @param tNum 制表符数量(\t)
    /// @param bs 集合，用于记录输出过的块的id，防止因为图有环导致无限递归
    void DumpBlock(std::ostream& os, BasicBlock& b, int tNum) {
        os << std::string(tNum, '\t') << "Block : " << b.id << "\t" << "Pred ID: " << GetBlocksID(b.pred) << "\t" << "Succ ID: " << GetBlocksID(b.succ) << "\n";
        for(auto& stmt : b.stmts) {
            DumpStmt(os, stmt, tNum + 1);
        }
        os << std::endl;
    }

    std::string GetBlocksID(std::vector<BasicBlock*>& blocks) {
        std::string idStr;
        for(auto block : blocks) {
            idStr.append(std::to_string(block->id)).append(" ", 1);
        }
        return idStr;
    }

    void DumpStmt(std::ostream& os, StmtRef& b, int tNum) {
        os << std::string(tNum, '\t') << "Stmt: \t";
        ++tNum;
        os << std::string(tNum, '\t');
        b.stmt->Dump(os, 1);
        os << std::endl;
    }

    

};

// ---- 通用数据流框架 ----
// 方向：前向or后向；集合型格（Set lattice）；Meet=Union/Intersection
enum class Direction { Forward, Backward };
enum class MeetOp { Union, Intersection };

// DataflowState 为每个基本块维护 IN/OUT 集
template<class Elem, class Hash=std::hash<Elem>>
struct DataflowState {
    std::unordered_set<Elem, Hash> IN, OUT, GEN, KILL;
};

template<class Elem, class Hash=std::hash<Elem>>
class Solver {
public:
    using State = DataflowState<Elem, Hash>;
    using Set   = std::unordered_set<Elem, Hash>;
    using TransferFn = std::function<void(const BasicBlock&, State&)>;

    Solver(const CFG& g, Direction dir, MeetOp meet, bool init_universal=false)
        : G(g), direction(dir), meetOp(meet), initUniversal(init_universal) {}

    // 外部可直接访问状态表：bb.id -> State
    std::unordered_map<int, State> states;

    // 初始化：设置 GEN/KILL，并按方向把 IN/OUT 初值设好
    void initialize(std::function<void(BasicBlock&, State&)> computeGenKill,
                    const std::unordered_set<Elem, Hash>& U = {}) {
        for (auto& uptr : G.blocks) {
            auto& bb = *uptr;
            State st;
            computeGenKill(bb, st);
            states[bb.id] = std::move(st);
        }
        // 初始 IN/OUT
        for (auto& uptr : G.blocks) {
            auto& bb = *uptr;
            auto& S = states[bb.id];
            if (direction == Direction::Forward) {
                // entry 的 IN
                if (&bb == G.entry) {
                    S.IN.clear();
                } else {
                    if (meetOp == MeetOp::Union) S.IN.clear();
                    else if (meetOp == MeetOp::Intersection) S.IN = U; // 全域集合
                }
                S.OUT = applyTransfer(S);
            } else {
                // backward：exit 的 OUT
                if (&bb == G.exit) {
                    S.OUT.clear();
                } else {
                    if (meetOp == MeetOp::Union) S.OUT.clear();
                    else if (meetOp == MeetOp::Intersection) S.OUT = U;
                }
                S.IN = applyTransferBackward(S);
            }
        }
    }

    // 迭代求解
    void solve() {
        bool changed = true;
        while (changed) {
            changed = false;
            for (auto& uptr : G.blocks) {
                auto& bb = *uptr;
                auto& S = states[bb.id];

                // meet 前驱/后继
                std::unordered_set<Elem, Hash> meetSet;
                bool first = true;
                auto meetWith = [&](const std::unordered_set<Elem, Hash>& other){
                    if (first) { meetSet = other; first = false; return; }
                    if (meetOp == MeetOp::Union) {
                        meetSet.insert(other.begin(), other.end());
                    } else {
                        // Intersection
                        for (auto it = meetSet.begin(); it != meetSet.end(); ) {
                            if (other.find(*it) == other.end()) it = meetSet.erase(it);
                            else ++it;
                        }
                    }
                };

                if (direction == Direction::Forward) {
                    for (auto *p : bb.pred) meetWith(states[p->id].OUT);
                    if (meetSet != S.IN) { S.IN.swap(meetSet); changed = true; }
                    auto newOUT = applyTransfer(S);
                    if (newOUT != S.OUT) { S.OUT.swap(newOUT); changed = true; }
                } else {
                    for (auto *s : bb.succ) meetWith(states[s->id].IN);
                    if (meetSet != S.OUT) { S.OUT.swap(meetSet); changed = true; }
                    auto newIN = applyTransferBackward(S);
                    if (newIN != S.IN) { S.IN.swap(newIN); changed = true; }
                }
            }
        }
    }

    /// @brief 输出所有基本块的 State 信息
    /// @param os 输出流
    /// @param printElem 可选的元素打印函数，如果不提供则使用默认打印方式
    /// @param elemLimit 每个集合最多打印的元素数量，默认不限制
    void dump(std::ostream& os,
              std::function<void(std::ostream&, const Elem&, int)> printElem = nullptr,
              int elemLimit = -1) const {
        os << "Solver States (Direction: " 
           << (direction == Direction::Forward ? "Forward" : "Backward")
           << ", MeetOp: " 
           << (meetOp == MeetOp::Union ? "Union" : "Intersection")
           << "):\n";
        
        for (const auto& uptr : G.blocks) {
            const auto& bb = *uptr;
            auto it = states.find(bb.id);
            if (it == states.end()) continue;
            
            const auto& S = it->second;
            os << "  Block #" << bb.id << ":\n";
            
            // 输出 IN 集合
            dumpSet(os, "    IN", S.IN, printElem, elemLimit);
            
            // 输出 OUT 集合
            dumpSet(os, "    OUT", S.OUT, printElem, elemLimit);
            
            // 输出 GEN 集合
            dumpSet(os, "    GEN", S.GEN, printElem, elemLimit);
            
            // 输出 KILL 集合
            dumpSet(os, "    KILL", S.KILL, printElem, elemLimit);
            
            os << "\n";
        }
    }

private:
    // SFINAE 辅助：检测成员是否存在
    template<typename T, typename = void>
    struct has_var_member : std::false_type {};
    template<typename T>
    struct has_var_member<T, std::void_t<decltype(std::declval<T>().var)>> : std::true_type {};
    
    template<typename T, typename = void>
    struct has_site_member : std::false_type {};
    template<typename T>
    struct has_site_member<T, std::void_t<decltype(std::declval<T>().site)>> : std::true_type {};
    
    template<typename T, typename = void>
    struct has_shape_member : std::false_type {};
    template<typename T>
    struct has_shape_member<T, std::void_t<decltype(std::declval<T>().shape)>> : std::true_type {};
    
    /// @brief 辅助函数：尝试将 void* 转换为 XCNode* 并打印
    void tryPrintNode(std::ostream& os, const void* ptr, const char* prefix = "") const {
        using namespace frontend::xcdb;
        if (!ptr) {
            os << prefix << "null";
            return;
        }
        try {
            auto* node = static_cast<const XCNode*>(ptr);
            if (node) {
                os << prefix << node->GetPrettyPrintedString().c_str();
            } else {
                os << prefix << "@" << ptr;
            }
        } catch (...) {
            os << prefix << "@" << ptr;
        }
    }
    
    /// @brief 输出一个集合的内容
    void dumpSet(std::ostream& os, const char* tag, const Set& s,
                 std::function<void(std::ostream&, const Elem&, int)> printElem,
                 int elemLimit) const {
        os << tag << ": size=" << s.size();
        if (s.empty()) {
            os << "\n";
            return;
        }
        os << "\n";
        
        int count = 0;
        for (const auto& e : s) {
            if (elemLimit >= 0 && count >= elemLimit) {
                os << "      ... (" << (s.size() - elemLimit) << " more)\n";
                break;
            }
            os << "      [" << count << "] ";
            e.dump(os);
            os << "\n";
            ++count;
        }
    }
    const CFG& G;
    Direction direction;
    MeetOp meetOp;
    bool initUniversal;

    Set applyTransfer(State& S) {
        // 经典方程：OUT = GEN ∪ (IN - KILL)
        auto OUT = S.GEN;
        for (auto &e : S.IN) if (S.KILL.find(e) == S.KILL.end()) OUT.insert(e);
        return OUT;
    }
    Set applyTransferBackward(State& S) {
        // backward：IN = GEN ∪ (OUT - KILL)
        auto IN = S.GEN;
        for (auto &e : S.OUT) if (S.KILL.find(e) == S.KILL.end()) IN.insert(e);
        return IN;
    }
};

} // namespace df
