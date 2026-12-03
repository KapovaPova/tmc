//
// Created by Aleksandr on 12/3/2026.
//

#ifndef MAIN_MACHINE_H
#define MAIN_MACHINE_H
#include "types.h"

// Runs the program on the tape until it halts (next == -1).
// The tape is modified in place; the result stays with the caller.
void run(const Program &program, Tape &tape);

#endif //MAIN_MACHINE_H
