#pragma once

#include <algorithm>
#include <cstddef>
#include <ranges>
#include <string>
#include <vector>

struct Person {
    std::string name;
    int age;
};

// TODO: filter, then transform.
inline std::vector<int> even_squares(const std::vector<int>& values) { return {-1}; }

// TODO: use std::ranges::sort with a projection.
inline void sort_by_age(std::vector<Person>& people) {}

// TODO: filter, take and transform.
inline std::vector<std::string> first_adult_names(const std::vector<Person>& people,
                                                  std::size_t count) {
    return {"TODO"};
}
