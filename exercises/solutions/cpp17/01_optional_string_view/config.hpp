#pragma once

#include <optional>
#include <string_view>
#include <vector>

struct Entry {
    std::string_view key;
    std::string_view value;
};

inline std::string_view trim(std::string_view text) {
    constexpr std::string_view blanks = " \t";
    const auto first = text.find_first_not_of(blanks);
    if (first == std::string_view::npos) return {};
    const auto last = text.find_last_not_of(blanks);
    return text.substr(first, last - first + 1);
}

inline std::optional<Entry> parse_line(std::string_view line) {
    const auto equals = line.find('=');
    if (equals == std::string_view::npos) return std::nullopt;
    const auto key = trim(line.substr(0, equals));
    if (key.empty()) return std::nullopt;
    return Entry{key, trim(line.substr(equals + 1))};
}

inline std::optional<std::string_view> find_value(const std::vector<Entry>& entries,
                                                  std::string_view key) {
    for (const auto& [entry_key, value] : entries) {
        if (entry_key == key) return value;
    }
    return std::nullopt;
}
