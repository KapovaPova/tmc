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

void ProgramBuilder::go_to(int target) {
    // Each step crosses exactly one variable boundary.
    while (current_var < target) {
        scan(Action::Right);
        current_var++;
    }
    while (current_var > target) {
        scan(Action::Left);
        current_var--;
    }
}

void ProgramBuilder::plus(int target) {
    go_to(target);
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

void ProgramBuilder::minus(int target) {
    go_to(target);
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

void ProgramBuilder::while_start(int target) {
    go_to(target); // runs only once, before the loop starts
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
    loops.push_back({here, target});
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

void ProgramBuilder::clear(int target) {
    while_start(target);
    minus(target);
    while_end();
}

void ProgramBuilder::add(int dest, int src, int tmp) {
    if (dest == src || dest == tmp || src == tmp)
        throw std::invalid_argument("add(): dest, src and tmp must be different variables");

    clear(tmp); // tmp may hold garbage; make sure it starts at 0

    // Move src into dest and tmp at the same time (src becomes 0).
    while_start(src);
    minus(src);
    plus(dest);
    plus(tmp);
    while_end();

    // Move tmp back into src (tmp becomes 0 again).
    while_start(tmp);
    minus(tmp);
    plus(src);
    while_end();
}

void ProgramBuilder::sub(int dest, int src, int tmp) {
    if (dest == src || dest == tmp || src == tmp)
        throw std::invalid_argument("sub(): dest, src and tmp must be different variables");

    clear(tmp); // tmp may hold garbage; make sure it starts at 0

    // Move src into dest and tmp at the same time (src becomes 0).
    while_start(src);
    minus(src);
    minus(dest);
    plus(tmp);
    while_end();

    // Move tmp back into src (tmp becomes 0 again).
    while_start(tmp);
    minus(tmp);
    plus(src);
    while_end();
}

void ProgramBuilder::mul(int dest, int a, int b, int tmp1, int tmp2) {
    if (dest == tmp1 || dest == tmp2 || tmp1 == tmp2 ||
        dest == a || dest == b || tmp1 == a || tmp1 == b || tmp2 == a || tmp2 == b)
        throw std::invalid_argument("mul(): dest, tmp1 and tmp2 must be different from each other and from a and b");
    copy(tmp2, b, tmp1); // tmp2 = counter
    clear(dest);
    while_start(tmp2);
    minus(tmp2);
    add(dest, a, tmp1);
    while_end();
}

void ProgramBuilder::copy(int dest, int src, int tmp) {
    if (dest == src || dest == tmp || src == tmp)
        throw std::invalid_argument("copy(): dest, src and tmp must be different variables");
    clear(dest);
    add(dest, src, tmp);
}

void ProgramBuilder::set(int target, int value) {
    if (value < 0) throw std::invalid_argument("set(): value must be non-negative");
    clear(target);
    for (int i = 0; i < value; i++) plus(target);
}

void ProgramBuilder::if_start(int target) {
    // Same condition check as in while_start, but the body runs only once.
    while_start(target);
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

void ProgramBuilder::if_else_start(int target, int flag) {
    if (target == flag) throw std::invalid_argument("if_else_start(): flag must be a different variable");
    set(flag, 1);
    if_start(target);
    clear(flag); // the then-branch runs, so skip the else-branch
}

void ProgramBuilder::else_start(int flag) {
    if_end();
    if_start(flag);
}

void ProgramBuilder::greater(int dest, int a, int b, int tmp1, int tmp2) {
    if (dest == tmp1 || dest == tmp2 || tmp1 == tmp2 ||
        dest == a || dest == b || tmp1 == a || tmp1 == b || tmp2 == a || tmp2 == b)
        throw std::invalid_argument(
            "greater(): dest, tmp1 and tmp2 must be different from each other and from a and b");
    copy(dest, a, tmp1);
    copy(tmp2, b, tmp1);
    while_start(tmp2);
    if_start(dest); // do not go below 0
    minus(dest);
    if_end();
    minus(tmp2);
    while_end();
    if_start(dest); // anything left means a > b
    set(dest, 1);
    if_end();
}

void ProgramBuilder::less(int dest, int a, int b, int tmp1, int tmp2) {
    // a < b is the same as b > a
    greater(dest, b, a, tmp1, tmp2);
}

void ProgramBuilder::less_equal(int dest, int a, int b, int tmp1, int tmp2) {
    // a <= b is the same as !(a > b)
    greater(dest, a, b, tmp1, tmp2);
    logical_not(dest, tmp1); // tmp1 is 0 after greater()
}

void ProgramBuilder::greater_equal(int dest, int a, int b, int tmp1, int tmp2) {
    // a >= b is the same as !(a < b)
    less(dest, a, b, tmp1, tmp2);
    logical_not(dest, tmp1); // tmp1 is 0 after less()
}

void ProgramBuilder::equal(int dest, int a, int b, int tmp1, int tmp2, int tmp3) {
    if (tmp3 == dest || tmp3 == a || tmp3 == b || tmp3 == tmp1 || tmp3 == tmp2)
        throw std::invalid_argument("equal(): tmp3 must be different from all other variables");
    greater(dest, a, b, tmp1, tmp2); // dest = (a > b)
    greater(tmp3, b, a, tmp1, tmp2); // tmp3 = (a < b)
    if_start(tmp3);
    set(dest, 1); // dest = (a != b)
    clear(tmp3);
    if_end();
    logical_not(dest, tmp1); // dest = (a == b)
}

void ProgramBuilder::not_equal(int dest, int a, int b, int tmp1, int tmp2, int tmp3) {
    equal(dest, a, b, tmp1, tmp2, tmp3); // checks the arguments; temporaries are 0 afterward
    logical_not(dest, tmp1);
}

void ProgramBuilder::logical_and(int dest, int a, int b) {
    if (dest == a || dest == b) throw std::invalid_argument("logical_and(): dest must be different from a and b");
    clear(dest);
    if_start(a);
    if_start(b);
    set(dest, 1);
    if_end();
    if_end();
}

void ProgramBuilder::logical_or(int dest, int a, int b) {
    if (dest == a || dest == b) throw std::invalid_argument("logical_or(): dest must be different from a and b");
    clear(dest);
    if_start(a);
    set(dest, 1);
    if_end();
    if_start(b);
    set(dest, 1);
    if_end();
}

void ProgramBuilder::logical_not(int target, int tmp) {
    if_else_start(target, tmp);
    clear(target);
    else_start(tmp);
    set(target, 1);
    if_end();
    clear(tmp);
}

void ProgramBuilder::divide(int quot, int rem, int a, int b, int tmp1, int tmp2, int tmp3) {
    const std::array<int, 5> out = {quot, rem, tmp1, tmp2, tmp3};
    for (size_t i = 0; i < out.size(); i++) {
        if (out[i] == a || out[i] == b) throw std::invalid_argument("divide(): a and b must not be reused");
        for (size_t j = i + 1; j < out.size(); j++)
            if (out[i] == out[j]) throw std::invalid_argument("divide(): outputs and temporaries must be different");
    }
    clear(quot);
    copy(rem, a, tmp1);
    clear(tmp2); // the block below may be skipped
    clear(tmp3);
    if_start(b); // division by zero: skip, otherwise the loop never ends
    greater(tmp3, b, rem, tmp1, tmp2);
    logical_not(tmp3, tmp1); // tmp3 = (rem >= b)
    while_start(tmp3);
    sub(rem, b, tmp1);
    plus(quot);
    greater(tmp3, b, rem, tmp1, tmp2);
    logical_not(tmp3, tmp1);
    while_end();
    if_end();
}

void ProgramBuilder::bit_not(int target) {
    go_to(target);
    int here = program.size();
    // Go left to the separator, then step onto the first bit
    // (the head may be anywhere inside the variable).
    program.push_back(State{
        Rule{Symbol::Blank, Action::Right, here + 1},
        Rule{Symbol::Zero, Action::Left, here},
        Rule{Symbol::One, Action::Left, here}
    });
    // One pass to the right: flip each bit. At the right separator step back
    // onto the last bit, so the head ends inside the variable.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Left, here + 2},
        Rule{Symbol::One, Action::Right, here + 1}, // 0 -> 1
        Rule{Symbol::Zero, Action::Right, here + 1} // 1 -> 0
    });
}

void ProgramBuilder::shift_left(int target) {
    go_to(target);
    int here = program.size();
    // Go right to the separator, then step back onto the last bit.
    program.push_back(State{
        Rule{Symbol::Blank, Action::Left, here + 1},
        Rule{Symbol::Zero, Action::Right, here},
        Rule{Symbol::One, Action::Right, here}
    });
    // One pass to the left. The state remembers the bit that came from the right
    // neighbor: here + 1 = carry 0, here + 2 = carry 1. Each cell gets the carried
    // bit, and its old value becomes the new carry. The lowest bit gets 0.
    program.push_back(State{ // carry 0
        Rule{Symbol::Blank, Action::Right, here + 3}, // left separator: step onto the first bit, done
        Rule{Symbol::Zero, Action::Left, here + 1}, // old 0, write 0, carry 0
        Rule{Symbol::Zero, Action::Left, here + 2} // old 1, write 0, carry 1
    });
    program.push_back(State{ // carry 1
        Rule{Symbol::Blank, Action::Right, here + 3},
        Rule{Symbol::One, Action::Left, here + 1}, // old 0, write 1, carry 0
        Rule{Symbol::One, Action::Left, here + 2} // old 1, write 1, carry 1
    });
}

void ProgramBuilder::shift_right(int target) {
    go_to(target);
    int here = program.size();
    // Go left to the separator, then step onto the first bit
    // (the head may be anywhere inside the variable).
    program.push_back(State{
        Rule{Symbol::Blank, Action::Right, here + 1},
        Rule{Symbol::Zero, Action::Left, here},
        Rule{Symbol::One, Action::Left, here}
    });
    // One pass to the right. The state remembers the bit that came from the left
    // neighbour: here + 1 = carry 0, here + 2 = carry 1. Each cell gets the carried
    // bit, and its old value becomes the new carry. The top bit gets 0.
    program.push_back(State{ // carry 0
        Rule{Symbol::Blank, Action::Left, here + 3}, // right separator: step back onto the last bit, done
        Rule{Symbol::Zero, Action::Right, here + 1}, // old 0, write 0, carry 0
        Rule{Symbol::Zero, Action::Right, here + 2} // old 1, write 0, carry 1
    });
    program.push_back(State{ // carry 1
        Rule{Symbol::Blank, Action::Left, here + 3},
        Rule{Symbol::One, Action::Right, here + 1}, // old 0, write 1, carry 0
        Rule{Symbol::One, Action::Right, here + 2} // old 1, write 1, carry 1
    });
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
