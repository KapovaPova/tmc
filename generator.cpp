//
// Created by Aleksandr on 12/3/2026.
//

#include "generator.h"

#include "ProgramBuilder.h"

Program generator() {
    ProgramBuilder builder;
    int a = 0, b = 1, tmp = 2; // variable indices on the tape

    builder.while_start(b); // while (b != 0) {
    builder.minus(b); //     b--;
    builder.plus(a); //     a++;
    builder.while_end(); // }
    builder.set(b, 10);
    builder.add(a, b, tmp);
    builder.set(b, 5);
    builder.sub(a, b, tmp);

    return builder.build();
}
