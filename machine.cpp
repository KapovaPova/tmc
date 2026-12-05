//
// Created by Aleksandr on 12/3/2026.
//

#include "machine.h"

void run(const Program &program, Tape &tape) {
    int pos = 0; // index of the cell under the head, starting at the leftmost cell
    int state = 0; // index of the current state, starting at state 0

    // Loop until some rule sets next = -1 (halt).
    while (state != -1) {
        // Pick the rule BEFORE writing: after the write the symbol under the head
        // is the new one, and we would look up the wrong rule.
        const Rule &rule = program[state][static_cast<int>(tape[pos])];

        tape[pos] = rule.write; // overwrite the symbol under the head
        state = rule.next; // switch to the next state

        if (rule.move == Action::Left) {
            if (pos == 0) {
                // Nothing to the left: grow the tape by one Blank cell at the front.
                // The new cell takes index 0, so pos already points at it.
                tape.insert(tape.begin(), Symbol::Blank);
            } else {
                // normal step to the left
                pos--;
            }
        } else if (rule.move == Action::Right) {
            pos++;
            // Walked off the right edge: append a Blank cell so the head always has a cell.
            if (pos == static_cast<int>(tape.size())) tape.push_back(Symbol::Blank);
        }
        // Action::Stay: the head does not move.
    }
}
