//
// Created by Aleksandr on 12/3/2026.
//

#include "generator.h"

#include "ProgramBuilder.h"

Program generator() {
    ProgramBuilder builder;
    int a = 0, b = 1; // variable indices on the tape

    builder.while_start(b); // while (b != 0) {
    builder.minus(b); //     b--;
    builder.plus(a); //     a++;
    builder.while_end(); // }

    return builder.build();
}
