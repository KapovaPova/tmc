//
// Created by Aleksandr on 12/3/2026.
//

#include "ProgramBuilder.h"
#include <stdexcept>

ProgramBuilder::ProgramBuilder() {
    // State 0: skip the leading Blank and stop at the first bit of variable 0.
    program.emplace_back(
        State{
            Rule{Symbol::Blank, Action::Right, 0},
            Rule{Symbol::Zero, Action::Stay, 1},
            Rule{Symbol::One, Action::Stay, 1}
        }
    );
}

void ProgramBuilder::scan(Action direction) {
    int here = program.size(); // index of the state being added
    program.push_back(State{
        Rule{Symbol::Blank, direction, here + 1}, // crossed the separator, continue with the next state
        Rule{Symbol::Zero, direction, here}, // still inside the variable, keep moving
        Rule{Symbol::One, direction, here}
    });
}

void ProgramBuilder::go_to(int target_var) {
    // Each step crosses exactly one variable boundary.
    while (current_var < target_var) {
        scan(Action::Right);
        current_var++;
    }
    while (current_var > target_var) {
        scan(Action::Left);
        current_var--;
    }
}

void ProgramBuilder::plus(int target_var) {
    go_to(target_var);
    int here = program.size();
    // Step 1: go right until the end of the variable, then step back onto the last bit.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Left, here + 1}, // found the end, go add 1
        Rule{Symbol::Zero, Action::Right, here}, // keep going to the last bit
        Rule{Symbol::One, Action::Right, here}
    });
    // Step 2: add 1 starting from the least significant bit.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Right, here + 2}, // overflow: went past the first bit, finish (wraps to 0)
        Rule{Symbol::One, Action::Stay, here + 2}, // read 0 -> write 1 and finish
        Rule{Symbol::Zero, Action::Left, here + 1} // read 1 -> write 0 and carry to the left
    });
}

void ProgramBuilder::minus(int target_var) {
    go_to(target_var);
    int here = program.size();
    // Step 1: go right until the end of the variable, then step back onto the last bit.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Left, here + 1}, // found the end, go subtract 1
        Rule{Symbol::Zero, Action::Right, here}, // keep going to the last bit
        Rule{Symbol::One, Action::Right, here}
    });
    // Step 2: subtract 1 starting from the least significant bit.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Right, here + 2}, // underflow: went past the first bit, finish (wraps to all ones)
        Rule{Symbol::One, Action::Left, here + 1}, // read 0 -> write 1 and borrow from the left
        Rule{Symbol::Zero, Action::Stay, here + 2} // read 1 -> write 0 and finish
    });
}

void ProgramBuilder::while_start(int target_var) {
    go_to(target_var); // runs only once, before the loop starts
    int here = program.size();
    // Go left to the first bit of the variable.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Right, here + 1}, // reached the left separator, step onto the first bit
        Rule{Symbol::Zero, Action::Left, here},
        Rule{Symbol::One, Action::Left, here}
    });
    // Look for a 1 from left to right.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Left, -1}, // no ones found -> variable is 0, exit (address patched in while_end)
        Rule{Symbol::Zero, Action::Right, here + 1}, // zero -> look at the next bit
        Rule{Symbol::One, Action::Stay, here + 2} // found a 1 -> variable != 0, enter the loop body
    });
    loops.push_back({here, target_var});
}

void ProgramBuilder::while_end() {
    if (loops.empty()) throw std::logic_error("while_end() without matching while_start()");
    if (loops.back().is_if) throw std::logic_error("while_end() closes an if block, use if_end()");
    Loop loop = loops.back();
    loops.pop_back();
    // Runs at the end of every iteration, so the head is back in the tested variable
    // before jumping to the condition check.
    go_to(loop.target_var);
    // Unconditional jump back to the start of the loop.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Stay, loop.start},
        Rule{Symbol::Zero, Action::Stay, loop.start},
        Rule{Symbol::One, Action::Stay, loop.start}
    });
    // Patch the loop exit: it leads to the first state after the loop.
    program[loop.start + 1][static_cast<size_t>(Symbol::Blank)].next = program.size();
}

void ProgramBuilder::clear(int target_var) {
    while_start(target_var);
    minus(target_var);
    while_end();
}

void ProgramBuilder::add(int dest_var, int src_var, int tmp) {
    if (dest_var == src_var || dest_var == tmp || src_var == tmp)
        throw std::invalid_argument("add(): dest, src and tmp must be different variables");

    clear(tmp); // tmp may hold garbage; make sure it starts at 0

    // Move src into dest and tmp at the same time (src becomes 0).
    while_start(src_var);
    minus(src_var);
    plus(dest_var);
    plus(tmp);
    while_end();

    // Move tmp back into src (tmp becomes 0 again).
    while_start(tmp);
    minus(tmp);
    plus(src_var);
    while_end();
}

void ProgramBuilder::sub(int dest_var, int src_var, int tmp) {
    if (dest_var == src_var || dest_var == tmp || src_var == tmp)
        throw std::invalid_argument("sub(): dest, src and tmp must be different variables");

    clear(tmp); // tmp may hold garbage; make sure it starts at 0

    // Move src into dest and tmp at the same time (src becomes 0).
    while_start(src_var);
    minus(src_var);
    minus(dest_var);
    plus(tmp);
    while_end();

    // Move tmp back into src (tmp becomes 0 again).
    while_start(tmp);
    minus(tmp);
    plus(src_var);
    while_end();
}

void ProgramBuilder::mul(int dest_var, int a, int b, int tmp1, int tmp2) {
    if (dest_var == tmp1 || dest_var == tmp2 || tmp1 == tmp2 ||
        dest_var == a || dest_var == b || tmp1 == a || tmp1 == b || tmp2 == a || tmp2 == b)
        throw std::invalid_argument("mul(): dest, tmp1 and tmp2 must be different from each other and from a and b");
    copy(tmp2, b, tmp1); // tmp2 = counter
    clear(dest_var);
    while_start(tmp2);
    minus(tmp2);
    add(dest_var, a, tmp1);
    while_end();
}

void ProgramBuilder::copy(int dest_var, int src_var, int tmp) {
    clear(dest_var);
    add(dest_var, src_var, tmp);
}

void ProgramBuilder::set(int target_var, int value) {
    clear(target_var);
    for (int i = 0; i < value; i++) plus(target_var);
}

void ProgramBuilder::if_start(int target_var) {
    // Same condition check as in while_start, but the body runs only once.
    while_start(target_var);
    loops.back().is_if = true;
}

void ProgramBuilder::if_end() {
    if (loops.empty()) throw std::logic_error("if_end() without matching if_start()");
    if (!loops.back().is_if) throw std::logic_error("if_end() closes a while loop, use while_end()");
    Loop block = loops.back();
    loops.pop_back();
    // Both paths (body executed / body skipped) must meet with the head in the tested variable.
    go_to(block.target_var);
    // No jump back: the body path just continues with the next state.
    // Patch the exit of the check: it leads to the first state after the if block.
    program[block.start + 1][static_cast<size_t>(Symbol::Blank)].next = program.size();
}

void ProgramBuilder::if_else_start(int target_var, int flag_var) {
    if (target_var == flag_var) throw std::invalid_argument("if_else_start(): flag must be a different variable");
    set(flag_var, 1);
    if_start(target_var);
    clear(flag_var); // the then-branch runs, so skip the else-branch
}

void ProgramBuilder::else_start(int flag_var) {
    if_end();
    if_start(flag_var);
}

void ProgramBuilder::greater(int dest_var, int a, int b, int tmp1, int tmp2) {
    if (dest_var == tmp1 || dest_var == tmp2 || tmp1 == tmp2 ||
        dest_var == a || dest_var == b || tmp1 == a || tmp1 == b || tmp2 == a || tmp2 == b)
        throw std::invalid_argument("greater(): dest, tmp1 and tmp2 must be different from each other and from a and b");
    copy(dest_var, a, tmp1);
    copy(tmp2, b, tmp1);
    while_start(tmp2);
    if_start(dest_var); // do not go below 0
    minus(dest_var);
    if_end();
    minus(tmp2);
    while_end();
    if_start(dest_var); // anything left means a > b
    set(dest_var, 1);
    if_end();
}

void ProgramBuilder::equal(int dest_var, int a, int b, int tmp1, int tmp2, int tmp3) {
    if (tmp3 == dest_var || tmp3 == a || tmp3 == b || tmp3 == tmp1 || tmp3 == tmp2)
        throw std::invalid_argument("equal(): tmp3 must be different from all other variables");
    greater(dest_var, a, b, tmp1, tmp2); // dest = (a > b)
    greater(tmp3, b, a, tmp1, tmp2); // tmp3 = (a < b)
    if_start(tmp3);
    set(dest_var, 1); // dest = (a != b)
    clear(tmp3);
    if_end();
    // invert dest
    if_else_start(dest_var, tmp1);
    clear(dest_var);
    else_start(tmp1);
    set(dest_var, 1);
    if_end();
    clear(tmp1);
}

void ProgramBuilder::logical_not(int target_var, int tmp) {
    if_else_start(target_var, tmp);
    clear(target_var);
    else_start(tmp);
    set(target_var, 1);
    if_end();
    clear(tmp);
}

Program ProgramBuilder::build() {
    if (!loops.empty()) throw std::logic_error("build() with unclosed while_start() or if_start()");
    // Final state: halts the machine whatever is under the head.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Stay, -1},
        Rule{Symbol::Zero, Action::Stay, -1},
        Rule{Symbol::One, Action::Stay, -1}
    });
    return program;
}
