#include <endpoint.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("parse_port accepts valid ports") {
    CHECK(parse_port("1") == 1);
    CHECK(parse_port("8080") == 8080);
    CHECK(parse_port("65535") == 65535);
}

TEST_CASE("parse_port reports what went wrong") {
    CHECK(parse_port("") == std::unexpected(Error::not_a_number));
    CHECK(parse_port("80a") == std::unexpected(Error::not_a_number));
    CHECK(parse_port("-1") == std::unexpected(Error::not_a_number));
    CHECK(parse_port("0") == std::unexpected(Error::out_of_range));
    CHECK(parse_port("65536") == std::unexpected(Error::out_of_range));
    CHECK(parse_port("99999999999999999999") == std::unexpected(Error::out_of_range));
}

TEST_CASE("parse_endpoint splits host and port") {
    const auto endpoint = parse_endpoint("example.com:443");
    REQUIRE(endpoint.has_value());
    CHECK(endpoint->host == "example.com");
    CHECK(endpoint->port == 443);

    const auto ipv6 = parse_endpoint("[::1]:80");
    REQUIRE(ipv6.has_value());
    CHECK(ipv6->host == "[::1]");
}

TEST_CASE("parse_endpoint passes errors on") {
    const auto error_of = [](std::string_view text) {
        const auto result = parse_endpoint(text);
        REQUIRE_FALSE(result.has_value());
        return result.error();
    };
    CHECK(error_of("example.com") == Error::missing_host);
    CHECK(error_of(":80") == Error::missing_host);
    CHECK(error_of("example.com:http") == Error::not_a_number);
    CHECK(error_of("example.com:0") == Error::out_of_range);
}

TEST_CASE("port_or falls back when the text is invalid") {
    CHECK(port_or("example.com:443", 80) == 443);
    CHECK(port_or("example.com", 80) == 80);
}
