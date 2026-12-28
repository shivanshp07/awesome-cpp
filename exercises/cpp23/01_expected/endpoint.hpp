#pragma once

#include <charconv>
#include <expected>
#include <string>
#include <string_view>
#include <system_error>

enum class Error { not_a_number, out_of_range, missing_host };

struct Endpoint {
    std::string host;
    int port;
};

// TODO: std::from_chars does most of the work.
inline std::expected<int, Error> parse_port(std::string_view text) { return -1; }

// TODO: split the text, then use parse_port.
inline std::expected<Endpoint, Error> parse_endpoint(std::string_view text) {
    return Endpoint{"TODO", -1};
}

// TODO: return the port, or fallback if the text is invalid.
inline int port_or(std::string_view text, int fallback) { return -1; }
