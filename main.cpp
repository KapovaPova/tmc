#include <iostream>

#include "decode.h"
#include "encode.h"
#include "types.h"
#include "generator.h"
#include "machine.h"

int main() {
    Program program = generator();

    Tape tape = encode({0, 0, 0, 0, 0, 0, 0}, 8); // a, b, tmp, tmp2, c, tmp3, d, 8 bits each

    run(program, tape);

    // 32 5 0 0 6 0 2
    for (int value: decode(tape)) std::cout << value << ' ';

    return 0;
}
