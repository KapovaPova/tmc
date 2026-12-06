# tmc

A Turing machine simulator in C++, plus `ProgramBuilder`, which compiles high-level operations into a transition table.

## The machine

- A tape cell holds `Blank`, `Zero` or `One`.
- Each state has three rules, one per symbol: what to write, where to move (`Left`, `Right`, `Stay`) and the next state.
- Execution starts at state 0 on the leftmost cell and halts when the next state is `-1`.
- The tape grows when the head moves past either end.

## Tape format

Variables are fixed-width binary numbers, most significant bit first, separated by blanks (`_`):

```
_0101_0011_    two 4-bit variables: 5 and 3
```

A variable is referred to by its index on the tape, starting at 0.

## Operations

| Method                                                           | Effect                                    |
|------------------------------------------------------------------|-------------------------------------------|
| `set(var, value)`                                                | `var = value` (non-negative)              |
| `clear(var)`                                                     | `var = 0`                                 |
| `copy(dest, src, tmp)`                                           | `dest = src`                              |
| `plus(var)` / `minus(var)`                                       | `var++` / `var--`                         |
| `add(dest, src, tmp)`                                            | `dest += src`                             |
| `sub(dest, src, tmp)`                                            | `dest -= src`                             |
| `mul(dest, a, b, tmp1, tmp2)`                                    | `dest = a * b`                            |
| `while_start(var)` ... `while_end()`                             | loop while `var != 0`                     |
| `if_start(var)` ... `if_end()`                                   | run once if `var != 0`                    |
| `greater(dest, a, b, tmp1, tmp2)`                                | `dest = (a > b)`, 1 or 0                  |
| `less(dest, a, b, tmp1, tmp2)`                                   | `dest = (a < b)`, 1 or 0                  |
| `less_equal(dest, a, b, tmp1, tmp2)`                             | `dest = (a <= b)`, 1 or 0                 |
| `greater_equal(dest, a, b, tmp1, tmp2)`                          | `dest = (a >= b)`, 1 or 0                 |
| `equal(dest, a, b, tmp1, tmp2, tmp3)`                            | `dest = (a == b)`, 1 or 0                 |
| `if_else_start(var, flag)` ... `else_start(flag)` ... `if_end()` | if / else on `var != 0`                   |
| `not_equal(dest, a, b, tmp1, tmp2, tmp3)`                        | `dest = (a != b)`, 1 or 0                 |
| `logical_and(dest, a, b)`                                        | `dest = (a && b)`, 1 or 0                 |
| `logical_or(dest, a, b)`                                         | `dest = (a \|\| b)`, 1 or 0               |
| `logical_not(var, tmp)`                                          | `var = !var`, 1 or 0                      |
| `divide(quot, rem, a, b, tmp1, tmp2, tmp3)`                      | `quot = a / b`, `rem = a % b`             |
| `bit_not(var)`                                                   | `var = ~var`, flips every bit             |
| `shift_left(var)`                                                | `var <<= 1`, top bit dropped              |
| `shift_right(var)`                                               | `var >>= 1`, lowest bit dropped           |
| `build()`                                                        | add the halt state and return the program |

## Limitations

- Arithmetic wraps around on overflow and underflow.
- Temporary variables must exist on the tape. They are zero after the call.
- `dest`, `src` and temporaries must be different variables. In `mul`, `greater`, `less`, `less_equal`,
  `greater_equal`, `equal`, `not_equal`, `logical_and`, `logical_or` and `divide`, `a` and `b` may be the same.
- `logical_and` and `logical_or` need no temporaries, but `dest` must differ from `a` and `b`.
  Any non-zero value counts as true.
- After an `else` branch runs, `flag` stays 1. Do not change it inside either branch.
- Every variable index used must exist on the tape; this is not checked.
- `set` emits one increment per unit of `value`, so large values make large programs.

## Example

```cpp
#include <iostream>
 
#include "ProgramBuilder.h"
#include "decode.h"
#include "encode.h"
#include "machine.h"
 
int main() {
    ProgramBuilder builder;
    builder.set(0, 6);
    builder.set(1, 7);
    builder.mul(2, 0, 1, 3, 4); // var2 = var0 * var1
 
    Program program = builder.build();
    Tape tape = encode({0, 0, 0, 0, 0}, 8); // five 8-bit variables
    run(program, tape);
 
    for (int value: decode(tape)) std::cout << value << ' '; // 6 7 42 0 0
}
```

## Build and run

With CMake 3.20 or newer:

```sh
cmake -S . -B build
cmake --build build
./build/main
```

Or directly with a C++ compiler:

```sh
g++ -std=c++23 *.cpp -o main
./main
```

The demo program in `generator.cpp` prints `32 5 0 0 6 0 2`.

## Files

| File                    | Contents                        |
|-------------------------|---------------------------------|
| `types.h`               | symbols, rules, states, tape    |
| `machine.*`             | runs a program on a tape        |
| `ProgramBuilder.*`      | builds programs from operations |
| `generator.*`           | demo program                    |
| `encode.*` / `decode.*` | numbers to tape and back        |
| `main.cpp`              | entry point                     |