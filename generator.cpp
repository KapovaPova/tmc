//
// Created by Aleksandr on 12/3/2026.
//

#include "generator.h"

#include "ProgramBuilder.h"

Program generator() {
    ProgramBuilder builder;
    int a = 0, b = 1, tmp = 2, tmp2 = 3, c = 4, tmp3 = 5, d = 6; // variable indices on the tape

    builder.set(a, 10); // set:    a = 10
    builder.set(b, 3); //         b = 3
    builder.plus(a); // plus:   a = 11
    builder.minus(a); // minus:  a = 10
    builder.add(a, b, tmp); // add:    a = 13
    builder.sub(a, b, tmp); // sub:    a = 10
    builder.mul(c, a, b, tmp, tmp2); // mul:    c = 30
    builder.copy(a, c, tmp); // copy:   a = 30
    builder.clear(c); // clear:  c = 0

    builder.while_start(b); // while (b != 0) {   (b = 3)
    builder.minus(b); //     b--;
    builder.plus(c); //     c++;           -> c = 3, b = 0
    builder.while_end(); // }

    builder.if_start(c); // if (c != 0) {      (c = 3, runs)
    builder.plus(a); //     a++;           -> a = 31
    builder.if_end(); // }

    builder.if_start(b); // if (b != 0) {      (b = 0, skipped)
    builder.plus(a);
    builder.if_end(); // }

    builder.if_else_start(c, tmp); // if (c != 0) {      (c = 3)
    builder.plus(a); //     a++;           -> a = 32
    builder.else_start(tmp); // } else {
    builder.plus(c); //     skipped
    builder.if_end(); // }

    builder.if_else_start(b, tmp); // if (b != 0) {      (b = 0)
    builder.plus(a); //     skipped
    builder.else_start(tmp); // } else {
    builder.plus(c); //     c++;           -> c = 4
    builder.if_end(); // }

    builder.clear(tmp); // the flag stays 1 after an else branch

    builder.greater(c, a, b, tmp, tmp2); // c = (a > b) -> c = 1

    builder.equal(c, a, b, tmp, tmp2, tmp3); // c = (a == b) -> c = 0
    builder.equal(c, a, a, tmp, tmp2, tmp3); // c = (a == a) -> c = 1

    builder.logical_not(b, tmp); // b = !b          -> b = 1 (was 0)
    builder.greater(c, b, a, tmp, tmp2); // c = (b > a) -> c = 0 (1 > 32)
    builder.logical_not(c, tmp); // c = (a >= b)     -> c = 1

    builder.set(b, 5); //                     b = 5
    builder.divide(c, d, a, b, tmp, tmp2, tmp3); // 32 / 5 -> c = 6, d = 2

    return builder.build();
}
