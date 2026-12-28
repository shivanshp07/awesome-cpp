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

inline std::expected<int, Error> parse_port(std::string_view text) {
    // from_chars accepts a minus sign, so check for digits first.
    if (text.empty() || text.find_first_not_of("0123456789") != std::string_view::npos) {
        return std::unexpected(Error::not_a_number);
    }
    int port = 0;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), port);
    if (result.ec != std::errc{} || port < 1 || port > 65535) {
        return std::unexpected(Error::out_of_range);
    }
    return port;
}

inline std::expected<Endpoint, Error> parse_endpoint(std::string_view text) {
    const auto colon = text.rfind(':');
    if (colon == std::string_view::npos || colon == 0) {
        return std::unexpected(Error::missing_host);
    }
    return parse_port(text.substr(colon + 1)).transform([&](int port) {
        return Endpoint{std::string(text.substr(0, colon)), port};
    });
}

inline int port_or(std::string_view text, int fallback) {
    return parse_endpoint(text)
        .transform([](const Endpoint& endpoint) { return endpoint.port; })
        .value_or(fallback);
}
