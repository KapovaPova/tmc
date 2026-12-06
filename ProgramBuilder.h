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
    std::vector<Loop> loops; // stack of currently open while and if blocks

    // Emits states that move the head to the given variable.
    void go_to(int target);

    // Emits one state that moves the head over the current variable
    // and one step into the neighboring one, in the given direction.
    void scan(Action direction);

public:
    ProgramBuilder();

    // var++ (wraps around to 0 on overflow)
    void plus(int target);

    // var-- (wraps around to all ones on underflow)
    void minus(int target);

    // while (var != 0) {
    void while_start(int target);

    // }
    void while_end();

    // var = 0
    void clear(int target);

    // dest += src (wraps around on overflow). src is unchanged.
    // dest, src and tmp must all be different; tmp must exist on the tape (encoded in the input);
    // its old value is discarded, and it is 0 after the call.
    void add(int dest, int src, int tmp);

    // dest -= src (wraps around to all ones on underflow). src is unchanged.
    // dest, src and tmp must all be different; tmp must exist on the tape (encoded in the input);
    // its old value is discarded, and it is 0 after the call.
    void sub(int dest, int src, int tmp);

    // dest = a * b (wraps around on overflow). a and b are unchanged.
    // dest, tmp1 and tmp2 must be different from each other and from a and b (a == b is allowed).
    // tmp1, tmp2: variables that exist on the tape; their old values are discarded and both are 0 after the call.
    void mul(int dest, int a, int b, int tmp1, int tmp2);

    // dest = src. src is unchanged.
    // dest, src and tmp must all be different; tmp must exist on the tape (encoded in the input);
    // its old value is discarded, and it is 0 after the call.
    void copy(int dest, int src, int tmp);

    // value is fixed when the program is built; must be non-negative
    void set(int target, int value);

    // if (var != 0) {
    void if_start(int target);

    // }
    void if_end();

    // if (var != 0) { ... } else { ... }
    // flag must differ from var, must exist on the tape and must not be changed inside either branch.
    // After if_end() it is 1 if the else branch ran, otherwise 0.
    void if_else_start(int target, int flag);

    // } else {   (pass the same flag as in if_else_start)
    void else_start(int flag);

    // dest = (a > b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest, tmp1 and tmp2 must be different from each other and from a and b.
    // tmp1 and tmp2 are 0 after the call.
    void greater(int dest, int a, int b, int tmp1, int tmp2);

    // dest = (a < b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest, tmp1 and tmp2 must be different from each other and from a and b.
    // tmp1 and tmp2 are 0 after the call.
    void less(int dest, int a, int b, int tmp1, int tmp2);

    // dest = (a <= b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest, tmp1 and tmp2 must be different from each other and from a and b.
    // tmp1 and tmp2 are 0 after the call.
    void less_equal(int dest, int a, int b, int tmp1, int tmp2);

    // dest = (a >= b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest, tmp1 and tmp2 must be different from each other and from a and b.
    // tmp1 and tmp2 are 0 after the call.
    void greater_equal(int dest, int a, int b, int tmp1, int tmp2);

    // dest = (a == b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest and the temporaries must be different from each other and from a and b.
    // All temporaries are 0 after the call.
    void equal(int dest, int a, int b, int tmp1, int tmp2, int tmp3);

    // dest = (a != b) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest and the temporaries must be different from each other and from a and b.
    // All temporaries are 0 after the call.
    void not_equal(int dest, int a, int b, int tmp1, int tmp2, int tmp3);

    // dest = (a != 0 && b != 0) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest must be different from a and b. No temporaries are needed.
    void logical_and(int dest, int a, int b);

    // dest = (a != 0 || b != 0) ? 1 : 0. a and b are unchanged (a == b is allowed).
    // dest must be different from a and b. No temporaries are needed.
    void logical_or(int dest, int a, int b);

    // var = (var == 0) ? 1 : 0. tmp must be a different variable; it is 0 after the call.
    void logical_not(int target, int tmp);

    // quot = a / b, rem = a % b. If b == 0: quot = 0, rem = a.
    // a and b are unchanged (a == b is allowed). All other arguments must be different
    // from each other and from a and b. Temporaries are 0 after the call.
    void divide(int quot, int rem, int a, int b, int tmp1, int tmp2, int tmp3);

    // var = ~var (flips every bit of the variable, within its fixed width).
    // No temporaries are needed.
    void bit_not(int target);

    // var <<= 1 (the top bit is dropped, the lowest bit becomes 0).
    // No temporaries are needed.
    void shift_left(int target);

    // var >>= 1 (the lowest bit is dropped, the top bit becomes 0).
    // No temporaries are needed.
    void shift_right(int target);

    // Appends the halt state and returns the finished program.
    Program build();
};


#endif //MAIN_PROGRAMBUILDER_H
