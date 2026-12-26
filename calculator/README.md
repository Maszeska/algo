# Expression Calculator

A C++ command-line calculator for integer expressions. It converts an infix formula to Reverse Polish Notation (RPN) and then evaluates that postfix form. The converter and evaluator use stacks built on the project's [custom linked list](linkedList.cpp).

## Supported operations

| Syntax | Behavior |
| --- | --- |
| `+`, `-`, `*`, `/` | Integer arithmetic with operator precedence and parentheses. Division by zero prints `ERROR`. |
| `N x` | Unary negation. |
| `MIN ( a , b , ... )`, `MAX ( a , b , ... )` | Minimum or maximum over a comma-separated list of arguments. Calls can be nested. |
| `IF ( condition , a , b )` | Selects `a` when `condition > 0` and `b` otherwise. The evaluator computes the arguments before selecting the result. |

The first input value is the number of formulas. Each formula ends with a period. Follow the spacing in [input.txt](input.txt) to separate tokens.

## Example

```text
1
2 + 3 * 4 .
```

The expected postfix form is `2 3 4 * +`, and the final value is `14`. The program also prints intermediate evaluation steps. To explore nested calls, the sample input evaluates `MIN ( 100 , MAX ( 1 , 34 , 2 ) , 80 , MIN ( 66 , 36 , 35 , 77 ) , 50 , 60 ) .`, whose final value is `34`.

The calculator can be used to trace operator precedence and to show why parentheses can be removed after conversion to postfix.

## Build and run

Use CMake 3.26 or newer and a C++20 compiler. Run from this directory on macOS or Linux.

```bash
cmake -S . -B build
cmake --build build
./build/algoProj1 < input.txt
```
