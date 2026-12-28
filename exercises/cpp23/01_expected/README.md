# Error handling with `std::expected`

**You will practise:** returning a value or an error, chaining steps with `and_then` and `transform`.

## Task

In `endpoint.hpp`:

1. `parse_port` accepts only decimal digits. It returns `Error::not_a_number` for anything else, including empty text, and `Error::out_of_range` if the number is not between 1 and 65535.
2. `parse_endpoint` splits `"host:port"` at the last `:`. It returns `Error::missing_host` if there is no `:` or nothing before it, and otherwise passes on any error from `parse_port`.
3. `port_or` returns the port of an endpoint, or `fallback` if the text is invalid.

Try to write `parse_endpoint` with `transform` instead of an `if` on the port.

## Think about it

When would you still choose an exception over `std::expected`?
