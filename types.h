//
// Created by Aleksandr on 12/3/2026.
//

#ifndef MAIN_TYPES_H
#define MAIN_TYPES_H
#include <array>
#include <vector>

// Symbols that can be stored in a tape cell.
// Blank is the empty cell; it also serves as the separator between variables.
enum class Symbol { Blank, Zero, One };

// Where the head moves after a rule is executed.
enum class Action { Left, Right, Stay };

// One rule = one cell of the transition table.
// Chosen by the pair (current state, symbol under the head).
struct Rule {
    Symbol write; // symbol to write into the current cell (overwrites the old one)
    Action move; // where to move the head after writing
    int next; // index of the next state; -1 = halt the machine
};

// Bookkeeping for an open while loop (used only while building the program).
struct Loop {
    int start; // index of the first state of the loop condition check
    int target_var; // variable that the loop condition tests
    bool is_if = false;
};

// One state = three rules, one per possible symbol.
// The array index equals the enum value: [0] - Blank, [1] - Zero, [2] - One,
// so the rule for a symbol is found without searching: state[(size_t)symbol].
using State = std::array<Rule, 3>;

// The whole program: program[i] is state number i.
using Program = std::vector<State>;

// The tape is modified while the machine runs, so it is passed by reference.
using Tape = std::vector<Symbol>;

#endif //MAIN_TYPES_H
