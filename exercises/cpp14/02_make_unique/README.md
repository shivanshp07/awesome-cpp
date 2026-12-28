# Factories with `std::make_unique`

**You will practise:** `std::make_unique`, exclusive ownership, passing and returning `std::unique_ptr`.

## Task

In `shapes.hpp`:

1. `make_shape(kind, size)` returns a `Circle` for `"circle"`, a `Square` for `"square"`, and an empty pointer for anything else.
2. `Drawing::add` takes ownership of a shape and ignores empty pointers.
3. `Drawing::total_area` adds up the areas.
4. `Drawing::take_last` hands ownership of the last shape to the caller, or returns an empty pointer if there is none.

Do not write `new` or `delete`.

## Think about it

`Shape` has a virtual destructor. What would go wrong without it?
