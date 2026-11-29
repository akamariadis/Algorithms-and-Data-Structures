// optimized code

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <unordered_map>
#include <vector>

using Clause = std::vector<int>;
using CNF = std::vector<Clause>;

namespace {

class DpllSolver {
public:
    explicit DpllSolver(const CNF& input) {
        std::vector<int> initialUnits;

        for (const auto& rawClause : input) {
            if (rawClause.empty()) {
                unsat_ = true;
                return;
            }
            Clause cleaned;
            cleaned.reserve(rawClause.size());
            for (int lit : rawClause) {
                if (lit == 0 || lit == std::numeric_limits<int>::min()) {
                    throw std::invalid_argument("Invalid literal in CNF clause.");
                }
                cleaned.push_back(lit);
            }

            std::sort(cleaned.begin(), cleaned.end(), [](int a, int b) {
                int absA = std::abs(a);
                int absB = std::abs(b);
                return absA != absB ? absA < absB : a < b;
            });
            cleaned.erase(std::unique(cleaned.begin(), cleaned.end()), cleaned.end());

            bool isTautology = false;
            for (size_t i = 1; i < cleaned.size(); ++i) {
                if (cleaned[i] == -cleaned[i - 1]) {
                    isTautology = true;
                    break;
                }
            }
            if (isTautology) continue;
            Clause encoded;
            encoded.reserve(cleaned.size());
            for (int lit : cleaned) {
                int var = std::abs(lit);
                auto [it, inserted] = varToId_.emplace(var, static_cast<int>(idToVar_.size()));
                if (inserted) idToVar_.push_back(var);
                int internalLit = (it->second << 1) | (lit < 0 ? 1 : 0);
                encoded.push_back(internalLit);
            }

            if (encoded.size() == 1) {
                initialUnits.push_back(encoded[0]);
            } else {
                clauses_.push_back(std::move(encoded));
            }
        }

        const size_t numVars = idToVar_.size();
        val_.assign(numVars, -1);
        watches_.resize(numVars * 2);
        litScore_.assign(numVars * 2, 0.0);

        for (size_t ci = 0; ci < clauses_.size(); ++ci) {
            const auto& c = clauses_[ci];
            watches_[c[0]].push_back(ci);
            watches_[c[1]].push_back(ci);

            double weight = std::ldexp(1.0, -static_cast<int>(c.size()));
            for (int lit : c) {
                litScore_[lit] += weight;
            }
        }

        decisionOrder_.resize(numVars);
        for (size_t v = 0; v < numVars; ++v) {
            decisionOrder_[v] = static_cast<int>(v);
        }
        std::sort(decisionOrder_.begin(), decisionOrder_.end(), [this](int a, int b) {
            double scoreA = litScore_[a << 1] + litScore_[(a << 1) | 1];
            double scoreB = litScore_[b << 1] + litScore_[(b << 1) | 1];
            return scoreA > scoreB;
        });

        trail_.reserve(numVars);
        for (int unitLit : initialUnits) {
            if (!assign(unitLit)) {
                unsat_ = true;
                return;
            }
        }
    }

    bool solve(std::vector<int>& model) {
        model.clear();
        if (unsat_) return false;
        if (!propagate() || !search(0)) return false;

        model.reserve(trail_.size());
        for (int lit : trail_) {
            int origVar = idToVar_[lit >> 1];
            model.push_back((lit & 1) ? -origVar : origVar);
        }
        std::sort(model.begin(), model.end(), [](int a, int b) {
            return std::abs(a) < std::abs(b);
        });
        return true;
    }

private:
    int litValue(int lit) const {
        int v = val_[lit >> 1];
        return v == -1 ? -1 : (v ^ (lit & 1));
    }

    bool assign(int lit) {
        int lv = litValue(lit);
        if (lv == 1) return true;
        if (lv == 0) return false;
        val_[lit >> 1] = (lit & 1) ^ 1;
        trail_.push_back(lit);
        return true;
    }

    void undo(size_t checkpoint) {
        while (trail_.size() > checkpoint) {
            val_[trail_.back() >> 1] = -1;
            trail_.pop_back();
        }
        qHead_ = checkpoint;
    }

    bool propagate() {
        while (qHead_ < trail_.size()) {
            int falseLit = trail_[qHead_++] ^ 1;
            auto& wl = watches_[falseLit];

            size_t j = 0;
            for (size_t i = 0; i < wl.size(); ++i) {
                size_t ci = wl[i];
                auto& c = clauses_[ci];
                if (c[0] == falseLit) {
                    std::swap(c[0], c[1]);
                }
                if (litValue(c[0]) == 1) {
                    wl[j++] = ci;
                    continue;
                }
                bool moved = false;
                for (size_t k = 2; k < c.size(); ++k) {
                    if (litValue(c[k]) != 0) {
                        std::swap(c[1], c[k]);
                        watches_[c[1]].push_back(ci);
                        moved = true;
                        break;
                    }
                }
                if (moved) continue;
                wl[j++] = ci;
                if (litValue(c[0]) == 0) {
                    while (++i < wl.size()) {
                        wl[j++] = wl[i];
                    }
                    wl.resize(j);
                    return false;
                }
                assign(c[0]);
            }
            wl.resize(j);
        }
        return true;
    }

    bool search(size_t orderIdx) {
        while (orderIdx < decisionOrder_.size() && val_[decisionOrder_[orderIdx]] != -1) {
            ++orderIdx;
        }
        if (orderIdx == decisionOrder_.size()) return true;

        int v = decisionOrder_[orderIdx];
        int preferredLit = (litScore_[v << 1] >= litScore_[(v << 1) | 1])
                               ? (v << 1)
                               : ((v << 1) | 1);

        for (int decisionLit : {preferredLit, preferredLit ^ 1}) {
            size_t checkpoint = trail_.size();
            if (assign(decisionLit) && propagate() && search(orderIdx + 1)) {
                return true;
            }
            undo(checkpoint);
        }
        return false;
    }

    bool unsat_ = false;
    std::unordered_map<int, int> varToId_;
    std::vector<int> idToVar_;
    std::vector<Clause> clauses_;
    std::vector<int> val_;
    std::vector<std::vector<size_t>> watches_;
    std::vector<double> litScore_;
    std::vector<int> decisionOrder_;
    std::vector<int> trail_;
    size_t qHead_ = 0;
};

} 

bool DPLL(const CNF& formula, std::vector<int>& model) {
    DpllSolver solver(formula);
    return solver.solve(model);
}

int main() {
    CNF formula = {
        {1, 2, -3},
        {-1, 3, 4},
        {2, -4},
        {-2, -3}
    };

    std::vector<int> model;
    std::cout << "Starting SAT (DPLL) Check...\n";
    if (DPLL(formula, model)) {
        std::cout << "Result: SAT\nSolution Model:\n";
        for (int lit : model) {
            std::cout << lit << ' ';
        }
        std::cout << '\n';
    } else {
        std::cout << "Result: UNSAT\n";
    }
    return 0;
}
