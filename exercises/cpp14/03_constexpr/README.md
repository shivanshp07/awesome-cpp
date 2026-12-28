# Loops in `constexpr` functions

C++11 limited a `constexpr` function to little more than one `return` statement. C++14 allows loops, branches and local variables.

**You will practise:** running ordinary code at compile time.

## Task

In `compile_time.hpp`, write three `constexpr` functions, using loops rather than recursion:

1. `fibonacci(n)`, where `fibonacci(0) == 0` and `fibonacci(1) == 1`.
2. `is_prime(n)`.
3. `count_char(text, wanted)`, which counts a character in a C string.

The tests store the results in `constexpr` variables, so the compiler has to compute them. If you break the `constexpr` rules, you get a compile error rather than a failed test.
