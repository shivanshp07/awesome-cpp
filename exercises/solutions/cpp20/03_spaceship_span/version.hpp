#pragma once

#include <algorithm>
#include <compare>
#include <optional>
#include <span>
#include <string>

struct Version {
    int major_number;
    int minor_number;
    int patch_number;
    std::string label;

    std::strong_ordering operator<=>(const Version& other) const {
        if (const auto c = major_number <=> other.major_number; c != 0) return c;
        if (const auto c = minor_number <=> other.minor_number; c != 0) return c;
        return patch_number <=> other.patch_number;
    }

    bool operator==(const Version& other) const { return (*this <=> other) == 0; }
};

inline std::optional<Version> latest(std::span<const Version> versions) {
    if (versions.empty()) return std::nullopt;
    return *std::ranges::max_element(versions);
}

inline void bump_patches(std::span<Version> versions) {
    for (Version& version : versions) ++version.patch_number;
}
