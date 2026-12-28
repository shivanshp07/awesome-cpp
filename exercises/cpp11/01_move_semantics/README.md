# Move semantics and the rule of five

`IntBuffer` owns a raw array. Give it correct copy and move operations.

**You will practise:** RAII, deep copies, rvalue references, `std::move`, `noexcept`.

## Task

In `int_buffer.hpp`:

1. Make the copy constructor and copy assignment duplicate the array.
2. Make the move constructor and move assignment take over the array and leave the source empty (`size() == 0`, `data() == nullptr`). Neither may allocate.
3. Mark both move operations `noexcept`.
4. Make self-assignment safe, and free the old array on assignment.

Use only C++11, and keep the raw pointer: managing it by hand is the point here.

## Think about it

Why does `std::vector<IntBuffer>` copy its elements when it grows, unless the move constructor is `noexcept`?
