# A hand-written generator

C++20 has the coroutine mechanism but no ready-made generator, so you will finish one. C++23 adds `std::generator`.

**You will practise:** `co_yield`, promise types, coroutine handles, freeing the coroutine frame.

This is the hardest exercise in the C++20 set. Skip it on a first pass if you like.

## Task

In `generator.hpp`:

1. `promise_type::yield_value` stores the value in the promise.
2. `Generator::next` resumes the coroutine and returns `true` if it yielded a value, or `false` if it has finished. Calling it again after the end returns `false`.
3. The destructor frees the coroutine frame.
4. `countdown(n)` yields `n`, `n - 1`, down to `1`.
5. `fibonacci` yields `0, 1, 1, 2, 3, 5` and so on, without end.

## Think about it

`fibonacci` contains an endless loop. Why does the program not hang?
