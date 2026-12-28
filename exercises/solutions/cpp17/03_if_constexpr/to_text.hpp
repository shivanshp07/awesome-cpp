#pragma once

#include <string>
#include <string_view>
#include <type_traits>

template <typename T>
std::string to_text(const T& value) {
    if constexpr (std::is_same_v<T, bool>) {
        return value ? "true" : "false";
    } else if constexpr (std::is_arithmetic_v<T>) {
        return std::to_string(value);
    } else if constexpr (std::is_convertible_v<const T&, std::string_view>) {
        return '"' + std::string(std::string_view(value)) + '"';
    } else {
        std::string text = "[";
        bool first = true;
        for (const auto& element : value) {
            if (!first) text += ", ";
            first = false;
            text += to_text(element);
        }
        return text + "]";
    }
}

template <typename... Args>
std::string join(const Args&... args) {
    std::string text;
    // The comma fold runs once per argument, from left to right.
    ((text += (text.empty() ? "" : " ") + to_text(args)), ...);
    return text;
}
