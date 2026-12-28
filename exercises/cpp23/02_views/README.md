# New views: `zip`, `adjacent` and `enumerate`

**You will practise:** walking over two ranges at once, over neighbouring elements, and with an index.

## Task

In `series.hpp`, without indexing by hand:

1. `dot_product` multiplies matching elements and adds up the products. If the lengths differ, ignore the extra elements. Use `std::views::zip`.
2. `differences` returns each element minus the one before it. Use `std::views::adjacent<2>`.
3. `positions_of` returns the index of every element equal to `wanted`. Use `std::views::enumerate`.

## Think about it

`std::views::zip` gives you a tuple of references. What happens if you assign to one of them?
