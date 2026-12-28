# Modern C++ exercises

Small exercises for each standard from C++11 to C++23. Each one has a brief, a starter header and tests that fail until you solve it.

## Get started

You need CMake 3.20 or later and GCC 13 or later. The first configure downloads [Catch2](https://github.com/catchorg/Catch2).

```sh
cd exercises
cmake -B build
cmake --build build --target cpp11_01_move_semantics
ctest --test-dir build -R '^cpp11.01' --output-on-failure
```

Then, for each exercise:

1. Read the `README.md` in its folder.
2. Edit the header, for example `cpp11/01_move_semantics/int_buffer.hpp`. Leave `test.cpp` as it is.
3. Repeat the last two commands until the tests pass.

To build everything and see your progress:

```sh
cmake --build build
ctest --test-dir build
```

## Exercises

Folders are named after the C++ standard. The table follows the stages of the project's roadmap, so work through it from top to bottom.

| Stage | Exercise | Main topics |
| --- | --- | --- |
| 1. Everyday C++11 | [cpp11/01_move_semantics](cpp11/01_move_semantics) | RAII, copy and move operations, `noexcept` |
| | [cpp11/02_lambdas](cpp11/02_lambdas) | Captures, `mutable`, `std::function` |
|  | [cpp11/03_smart_pointers](cpp11/03_smart_pointers) | `std::shared_ptr`, `std::weak_ptr`, cycles |
|  | [cpp14/02_make_unique](cpp14/02_make_unique) | `std::unique_ptr`, factories, transferring ownership |
| 2. Generic code | [cpp14/01_generic_lambdas](cpp14/01_generic_lambdas) | `auto` parameters, init captures |
|  | [cpp14/03_constexpr](cpp14/03_constexpr) | Loops at compile time |
| 3. Concurrency | [cpp11/04_threads](cpp11/04_threads) | Threads, mutexes, condition variables |
| 4. Vocabulary types | [cpp17/01_optional_string_view](cpp17/01_optional_string_view) | `std::optional`, `std::string_view`, structured bindings |
|  | [cpp17/02_variant](cpp17/02_variant) | `std::variant`, `std::visit` |
|  | [cpp17/03_if_constexpr](cpp17/03_if_constexpr) | `if constexpr`, fold expressions |
| 5. Concepts and ranges | [cpp20/01_concepts](cpp20/01_concepts) | Concepts, constrained overloads |
|  | [cpp20/02_ranges](cpp20/02_ranges) | Views, projections |
|  | [cpp20/03_spaceship_span](cpp20/03_spaceship_span) | `operator<=>`, `std::span` |
| 6. Coroutines and modules | [cpp20/04_coroutines](cpp20/04_coroutines) | `co_yield`, promise types |
| 7. Current C++ | [cpp23/01_expected](cpp23/01_expected) | `std::expected`, chaining |
|  | [cpp23/02_views](cpp23/02_views) | `zip`, `adjacent`, `enumerate` |
|  | [cpp23/03_subscript](cpp23/03_subscript) | Multidimensional `operator[]` |

## Reference solutions

These are in [`solutions`](solutions), in the same layout. Try the exercise first. To run the tests against them:

```sh
cmake -B build-solutions -DEXERCISES_SOLUTIONS=ON
cmake --build build-solutions
ctest --test-dir build-solutions -R '^solution'
```

## Good to know

- Add `-DEXERCISES_SANITIZE=ON` when you configure to catch leaks, double frees and out-of-bounds access. It is most useful for the ownership exercises.
- Catch2 v3 needs C++14, so the C++11 tests are compiled as C++14. Your header is also compiled alone as C++11.
- With a compiler that lacks the C++23 library features, CMake skips `cpp23/01_expected` and `cpp23/02_views` with a warning.

## Assumptions in this first version

- The exercises assume about two years of C++ in a mostly older style. The copy operations in `cpp11/01_move_semantics` may be revision; the move operations are the new part.
- The choice of topics is a judgement, not full coverage. Modules, `std::format` and `std::print` are left out for now.
