#pragma once

#include <string>
#include <string_view>
#include <type_traits>

// TODO: choose the conversion with if constexpr.
template <typename T>
std::string to_text(const T& value) {
    return "TODO";
}

// TODO: convert every argument, separated by single spaces.
template <typename... Args>
std::string join(const Args&... args) {
    return "TODO";
}
