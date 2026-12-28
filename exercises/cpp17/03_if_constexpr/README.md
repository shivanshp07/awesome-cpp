# `if constexpr` and fold expressions

**You will practise:** compile-time branches, type traits, variadic templates.

## Task

In `to_text.hpp`:

1. `to_text(value)` converts a value to text:
   - `bool` becomes `true` or `false`
   - other numbers use `std::to_string`
   - anything convertible to `std::string_view` is put in double quotes
   - any other type is treated as a container: `[1, 2, 3]`, with each element converted by `to_text`
2. `join(args...)` converts each argument and separates them with spaces. Use a fold expression.

## Think about it

Replace one `if constexpr` with a plain `if`. Why does it stop compiling?
