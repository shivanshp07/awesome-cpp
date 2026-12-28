# Ranges, views and projections

**You will practise:** view pipelines, `std::ranges` algorithms, projections, laziness.

## Task

In `people.hpp`, without writing index loops or iterator pairs:

1. `even_squares` returns the squares of the even numbers, in order.
2. `sort_by_age` sorts people from youngest to oldest. Use a projection instead of a comparison lambda. People of the same age may end up in any order.
3. `first_adult_names` returns the names of the first `count` people aged 18 or over, in their original order.

`std::ranges::to` is C++23, so build the result vectors from a view another way.

## Think about it

When does the work in a pipeline of views happen: when you build the pipeline, or when you read from it?
