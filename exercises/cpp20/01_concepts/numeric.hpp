#pragma once

#include <concepts>
#include <cstddef>
#include <vector>

// TODO: accept integers and floating-point types, but not bool.
template <typename T>
concept Numeric = true;

// TODO: require a size() member that returns something convertible to std::size_t.
template <typename T>
concept Sized = false;

// TODO: constrain T, and return the mean.
template <typename T>
double average(const std::vector<T>& values) {
    return -1.0;
}

// TODO: replace this with one overload for Numeric and one for Sized.
template <typename T>
double measure(const T& value) {
    return -1.0;
}
