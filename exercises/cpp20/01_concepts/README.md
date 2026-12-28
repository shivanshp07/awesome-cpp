# Constraining templates with concepts

**You will practise:** writing concepts, `requires` expressions, choosing overloads by constraint.

## Task

In `numeric.hpp`:

1. `Numeric` accepts integer and floating-point types, but not `bool`.
2. `Sized` accepts types whose `.size()` returns something convertible to `std::size_t`.
3. `average` returns the mean as a `double`, or `0.0` for an empty vector. It must reject vectors of non-numeric types.
4. `measure` has two overloads: a `Numeric` value returns itself as a `double`, and a `Sized` value returns its size as a `double`.

## Think about it

Call `average` with a `std::vector<std::string>`. Compare the error with the one you get after removing the constraint.
