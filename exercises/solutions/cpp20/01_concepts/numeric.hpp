#pragma once

#include <concepts>
#include <cstddef>
#include <vector>

template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>) && !std::same_as<T, bool>;

template <typename T>
concept Sized = requires(const T& value) {
    { value.size() } -> std::convertible_to<std::size_t>;
};

template <Numeric T>
double average(const std::vector<T>& values) {
    if (values.empty()) return 0.0;
    double total = 0.0;
    for (const T value : values) total += static_cast<double>(value);
    return total / static_cast<double>(values.size());
}

// The abbreviated form: "Numeric auto" constrains the deduced type.
double measure(const Numeric auto& value) { return static_cast<double>(value); }

double measure(const Sized auto& value) { return static_cast<double>(value.size()); }
