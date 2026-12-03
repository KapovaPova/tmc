//
// Created by Aleksandr on 12/3/2026.
//

#include "encode.h"

Tape encode(const std::vector<int> &values, int width) {
    Tape tape = {Symbol::Blank}; // leading separator
    for (int value : values) {
        // Write bits from the most significant to the least significant.
        for (int bit = width - 1; bit >= 0; bit--)
            tape.push_back((value >> bit) & 1 ? Symbol::One : Symbol::Zero);
        tape.push_back(Symbol::Blank); // separator after each variable
    }
    return tape;
}
