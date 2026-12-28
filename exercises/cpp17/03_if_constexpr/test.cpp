#include <to_text.hpp>

#include <catch2/catch_test_macros.hpp>

#include <list>
#include <vector>

TEST_CASE("to_text converts simple values") {
    CHECK(to_text(42) == "42");
    CHECK(to_text(true) == "true");
    CHECK(to_text(false) == "false");
    CHECK(to_text(std::string("hi")) == "\"hi\"");
    CHECK(to_text("hi") == "\"hi\"");
}

TEST_CASE("to_text converts containers") {
    CHECK(to_text(std::vector<int>{1, 2, 3}) == "[1, 2, 3]");
    CHECK(to_text(std::vector<int>{}) == "[]");
    CHECK(to_text(std::list<std::string>{"a", "b"}) == "[\"a\", \"b\"]");
    CHECK(to_text(std::vector<std::vector<int>>{{1}, {2, 3}}) == "[[1], [2, 3]]");
}

TEST_CASE("join accepts any number of arguments") {
    CHECK(join() == "");
    CHECK(join(1) == "1");
    CHECK(join(1, true, "x") == "1 true \"x\"");
}
