//
// Created by Aleksandr on 12/3/2026.
//

#ifndef MAIN_PROGRAMBUILDER_H
#define MAIN_PROGRAMBUILDER_H
#include "types.h"
#include <vector>

// Builds a Turing machine program from high-level operations.
// Tape layout: _ var0 _ var1 _ ... _ varN _   (each variable is a binary number,
// most significant bit on the left).
class ProgramBuilder {
    Program program; // program being built
    int current_var = 0; // variable the head is in at this point of the program
    std::vector<Loop> loops; // stack of currently open while loops

    // Emits states that move the head to the given variable.
    void go_to(int target_var);

    // Emits one state that moves the head over the current variable
    // and one step into the neighboring one, in the given direction.
    void scan(Action direction);

public:
    ProgramBuilder();

    // var++ (wraps around to 0 on overflow)
    void plus(int target_var);

    // var-- (wraps around to all ones on underflow)
    void minus(int target_var);

    // while (var != 0) {
    void while_start(int target_var);

    // }
    void while_end();

    // Appends the halt state and returns the finished program.
    Program build();
};


#endif //MAIN_PROGRAMBUILDER_H
