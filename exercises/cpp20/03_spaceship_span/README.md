# Three-way comparison and `std::span`

**You will practise:** `operator<=>`, `operator==`, passing contiguous data as a `std::span`.

## Task

In `version.hpp`:

1. Compare `Version` objects by `major_number`, then `minor_number`, then `patch_number`. Ignore `label` completely.
2. `latest` returns the highest version in a span, or `std::nullopt` if it is empty.
3. `bump_patches` adds one to the patch number of every version in the span, in place.

## Think about it

If all four members counted, you could write `= default`. When you write `<=>` yourself, why do you also have to write `==`?
