#include <config.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("trim removes blanks from both ends only") {
    CHECK(trim("  a b\t") == "a b");
    CHECK(trim("abc") == "abc");
    CHECK(trim(" \t ").empty());
    CHECK(trim("").empty());
}

TEST_CASE("parse_line splits at the first equals sign") {
    const auto entry = parse_line(" name =  Ada ");
    REQUIRE(entry.has_value());
    CHECK(entry->key == "name");
    CHECK(entry->value == "Ada");

    const auto formula = parse_line("rule=a=b");
    REQUIRE(formula.has_value());
    CHECK(formula->key == "rule");
    CHECK(formula->value == "a=b");

    const auto empty_value = parse_line("debug=");
    REQUIRE(empty_value.has_value());
    CHECK(empty_value->value.empty());
}

TEST_CASE("parse_line rejects malformed lines") {
    CHECK_FALSE(parse_line("no equals sign").has_value());
    CHECK_FALSE(parse_line("  = value").has_value());
    CHECK_FALSE(parse_line("").has_value());
}

TEST_CASE("parse_line does not copy the text") {
    const std::string_view line = "key=value";
    const auto entry = parse_line(line);
    REQUIRE(entry.has_value());
    CHECK(entry->key.data() == line.data());
    CHECK(entry->value.data() == line.data() + 4);
}

TEST_CASE("find_value returns the first match") {
    const std::vector<Entry> entries{{"host", "a"}, {"port", "80"}, {"host", "b"}};
    CHECK(find_value(entries, "host") == "a");
    CHECK(find_value(entries, "port") == "80");
    CHECK(find_value(entries, "user") == std::nullopt);
}
