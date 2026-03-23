#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

typedef vector<int> Clause;
typedef vector<Clause> CNF;

CNF simplify(CNF formula, int literal) {
    CNF new_formula;
    for (const auto& clause : formula) {
        bool clause_is_true = false;
        Clause new_clause;
        
        for (int var : clause) {
            if (var == literal) {
                clause_is_true = true; 
                break;
            } 
            else if (var != -literal) {
                new_clause.push_back(var); 
            }
        }
        if (!clause_is_true) {
            new_formula.push_back(new_clause);
        }
    }
    return new_formula;
}

bool DPLL(CNF formula, vector<int>& model) {
    if (formula.empty()) return true;
  
    for (const auto& clause : formula) {
        if (clause.empty()) return false;
    }
  
    for (const auto& clause : formula) {
        if (clause.size() == 1) {
            int unit_literal = clause[0];
            model.push_back(unit_literal);
            return DPLL(simplify(formula, unit_literal), model);
        }
    }
  
    int next_var = abs(formula[0][0]);
    vector<int> model_true = model;
    model_true.push_back(next_var);
    if (DPLL(simplify(formula, next_var), model_true)) {
        model = model_true;
        return true;
    }
    vector<int> model_false = model;
    model_false.push_back(-next_var);
    if (DPLL(simplify(formula, -next_var), model_false)) {
        model = model_false;
        return true;
    }
    return false;
}

int main() {
    CNF formula = {
        {1, 2, -3},
        {-1, 3, 4},
        {2, -4},
        {-2, -3}
};
    vector<int> model;
    cout << "Starting SAT (DPLL) Check..." << endl;
    if (DPLL(formula, model)) {
        cout << "Result: SAT " << endl;
        cout << "Solution Model:" << endl;
        for (int var : model) {
            cout << var << " ";
        }
        cout << endl;
    } else {
        cout << "Result: UNSAT" << endl;
    }
    return 0;
}
