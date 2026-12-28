#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <string>
#include <vector>

struct Person {
    std::string name;
    int age;
};

inline std::vector<int> even_squares(const std::vector<int>& values) {
    auto squares = values | std::views::filter([](int v) { return v % 2 == 0; }) |
                   std::views::transform([](int v) { return v * v; });
    std::vector<int> result;
    std::ranges::copy(squares, std::back_inserter(result));
    return result;
}

inline void sort_by_age(std::vector<Person>& people) {
    std::ranges::sort(people, {}, &Person::age);
}

inline std::vector<std::string> first_adult_names(const std::vector<Person>& people,
                                                  std::size_t count) {
    auto names = people | std::views::filter([](const Person& p) { return p.age >= 18; }) |
                 std::views::take(static_cast<std::ptrdiff_t>(count)) |
                 std::views::transform(&Person::name);
    std::vector<std::string> result;
    std::ranges::copy(names, std::back_inserter(result));
    return result;
}
