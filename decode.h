//
// Created by Aleksandr on 12/3/2026.
//

#ifndef MAIN_DECODE_H
#define MAIN_DECODE_H
#include <vector>

#include "types.h"

// Reads numbers back from a tape: _1010_0000_ -> {10, 0}
std::vector<int> decode(const Tape& tape);

#endif //MAIN_DECODE_H
