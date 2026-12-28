# Generic lambdas and init captures

**You will practise:** `auto` lambda parameters, init captures, moving into a lambda, deduced return types.

## Task

In `generic_lambdas.hpp`:

1. `make_adder(n)` returns a lambda that adds `n` to a value of any type that supports `+`.
2. `make_box(pointer)` returns a lambda that takes ownership of a `std::unique_ptr<int>` and returns the stored number when called.
3. `for_each_pair(map, f)` calls `f(key, value)` for each entry of any map-like container.

## Think about it

C++11 lambdas could not capture a `std::unique_ptr` by moving it. Why not?
