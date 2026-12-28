#pragma once

#include <cstddef>
#include <ranges>
#include <vector>

inline int dot_product(const std::vector<int>& a, const std::vector<int>& b) {
    int total = 0;
    for (const auto [x, y] : std::views::zip(a, b)) total += x * y;
    return total;
}

inline std::vector<int> differences(const std::vector<int>& values) {
    std::vector<int> result;
    for (const auto [before, after] : values | std::views::adjacent<2>) {
        result.push_back(after - before);
    }
    return result;
}

inline std::vector<std::size_t> positions_of(const std::vector<int>& values, int wanted) {
    std::vector<std::size_t> result;
    // enumerate counts with a signed type.
    for (const auto [index, value] : values | std::views::enumerate) {
        if (value == wanted) result.push_back(static_cast<std::size_t>(index));
    }
    return result;
}
