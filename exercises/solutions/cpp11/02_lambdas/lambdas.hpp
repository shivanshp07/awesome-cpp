#pragma once

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

inline int count_above(const std::vector<int>& values, int limit) {
    return static_cast<int>(
        std::count_if(values.begin(), values.end(), [limit](int v) { return v > limit; }));
}

inline void sort_by_length(std::vector<std::string>& words) {
    std::stable_sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
        return a.size() < b.size();
    });
}

inline std::function<int()> make_counter(int start) {
    // mutable lets the lambda change its own copy of start.
    return [start]() mutable { return start++; };
}

inline std::function<int(int)> compose(std::function<int(int)> f, std::function<int(int)> g) {
    return [f, g](int x) { return f(g(x)); };
}
