# A grid with a two-argument subscript

Since C++23, `operator[]` can take several arguments, so a matrix can use `grid[row, column]`.

**You will practise:** multidimensional `operator[]`, const and non-const access, mapping two indexes onto one array.

## Task

In `grid.hpp`:

1. Store `rows * columns` elements in one `std::vector`, row by row, each starting as `T{}`.
2. Write `operator[](row, column)` for reading and for writing.
3. `transposed` returns a new grid with rows and columns swapped.

## Going further

You need the same `operator[]` twice, once for const grids. C++23's explicit object parameter ("deducing this") can merge them into one function. It needs GCC 14 or Clang 18, so it is optional here.
