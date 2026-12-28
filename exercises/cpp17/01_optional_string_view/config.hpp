#pragma once

#include <optional>
#include <string_view>
#include <vector>

struct Entry {
    std::string_view key;
    std::string_view value;
};

// TODO: remove spaces and tabs from both ends.
inline std::string_view trim(std::string_view text) { return "TODO"; }

// TODO: split at the first '='.
inline std::optional<Entry> parse_line(std::string_view line) { return Entry{"TODO", "TODO"}; }

// TODO: return the value of the first entry with this key.
inline std::optional<std::string_view> find_value(const std::vector<Entry>& entries,
                                                  std::string_view key) {
    return "TODO";
}
