#pragma once

#include <memory>
#include <utility>

// TODO: the returned lambda should add n to its argument, whatever its type.
template <typename N>
auto make_adder(N n) {
    return [](auto value) { return value; };
}

// TODO: move the pointer into the lambda, and return the number it points to.
inline auto make_box(std::unique_ptr<int> pointer) {
    return [] { return -1; };
}

// TODO: call f(key, value) for each entry.
template <typename Map, typename F>
void for_each_pair(const Map& map, F f) {}
