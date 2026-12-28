#pragma once

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

// TODO: use std::count_if with a lambda that captures limit.
inline int count_above(const std::vector<int>& values, int limit) { return -1; }

// TODO: sort by length, keeping the order of words of equal length.
inline void sort_by_length(std::vector<std::string>& words) {}

// TODO: return a lambda that owns its own counter.
inline std::function<int()> make_counter(int start) {
    return [] { return -1; };
}

// TODO: return a function that computes f(g(x)).
inline std::function<int(int)> compose(std::function<int(int)> f, std::function<int(int)> g) {
    return [](int) { return -1; };
}
