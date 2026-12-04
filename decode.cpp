//
// Created by Aleksandr on 12/3/2026.
//

#include "decode.h"

std::vector<int> decode(const Tape &tape) {
    std::vector<int> result;
    int current_number = 0;
    bool in_number = false; // true while we are inside a block of bits

    for (const Symbol &symbol: tape) {
        if (symbol == Symbol::Blank) {
            // A separator ends the current number (if there was one).
            if (in_number) result.push_back(current_number);
            current_number = 0;
            in_number = false;
        } else {
            // Shift left by one bit and put the new bit in the lowest position.
            current_number = current_number * 2 + (symbol == Symbol::One);
            in_number = true;
        }
    }
    // The tape may not end with a separator, so flush the last number.
    if (in_number) result.push_back(current_number);

    return result;
}