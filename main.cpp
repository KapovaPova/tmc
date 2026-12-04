#include <iostream>

#include "decode.h"
#include "encode.h"
#include "types.h"
#include "generator.h"
#include "machine.h"

int main() {
    Program program = generator();

    Tape tape = encode({3, 5, 0}, 8); // a = 3, b = 5, tmp = 0, 8 bits each

    run(program, tape);

    for (int value: decode(tape)) std::cout << value << ' ';

    return 0;
}
