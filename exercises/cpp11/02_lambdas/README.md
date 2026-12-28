# Lambdas and captures

**You will practise:** lambda syntax, capture by value and by reference, `mutable`, `std::function`.

## Task

In `lambdas.hpp`:

1. `count_above` returns how many values are greater than `limit`. Use `std::count_if`.
2. `sort_by_length` sorts words from shortest to longest. Words of equal length keep their order.
3. `make_counter` returns a function that gives `start`, `start + 1`, `start + 2` and so on. Each counter keeps its own state.
4. `compose` returns a function that computes `f(g(x))`.

## Think about it

What would go wrong if `make_counter` or `compose` captured by reference?
