# Parsing with `std::optional` and `std::string_view`

**You will practise:** functions that may have no result, reading text without copying it, structured bindings.

## Task

In `config.hpp`:

1. `trim` removes spaces and tabs from both ends.
2. `parse_line` splits `"key = value"` at the first `=` and trims both parts. It returns `std::nullopt` if there is no `=` or the key is empty. An empty value is allowed.
3. `find_value` returns the value of the first entry with that key.

Return views into the original text, not copies.

## Think about it

What happens if you pass a temporary `std::string` to `parse_line` and use the result on the next line?
