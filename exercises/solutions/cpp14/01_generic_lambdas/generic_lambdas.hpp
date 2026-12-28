#pragma once

#include <memory>
#include <utility>

template <typename N>
auto make_adder(N n) {
    return [n = std::move(n)](const auto& value) { return value + n; };
}

inline auto make_box(std::unique_ptr<int> pointer) {
    return [pointer = std::move(pointer)] { return *pointer; };
}

template <typename Map, typename F>
void for_each_pair(const Map& map, F f) {
    for (const auto& entry : map) {
        f(entry.first, entry.second);
    }
}
