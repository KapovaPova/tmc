//
// Created by Aleksandr on 12/3/2026.
//

#ifndef MAIN_ENCODE_H
#define MAIN_ENCODE_H
#include <vector>

#include "types.h"

// Writes numbers onto a tape: encode({5, 5}, 4) -> _0101_0101_
// width = number of bits per variable. Values that do not fit are truncated.
Tape encode(const std::vector<int> &values, int width);

#endif //MAIN_ENCODE_H
