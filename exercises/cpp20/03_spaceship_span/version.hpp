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

    // TODO: compare major, minor and patch, and ignore label.
    std::strong_ordering operator<=>(const Version& other) const {
        return std::strong_ordering::equal;
    }

    // TODO: must agree with <=>.
    bool operator==(const Version& other) const { return false; }
};

// TODO: return the highest version.
inline std::optional<Version> latest(std::span<const Version> versions) {
    return Version{-1, -1, -1, "TODO"};
}

// TODO: add one to each patch number.
inline void bump_patches(std::span<Version> versions) {}
