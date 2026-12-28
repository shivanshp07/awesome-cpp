#include <series.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("dot_product stops at the shorter input") {
    CHECK(dot_product({1, 2, 3}, {4, 5, 6}) == 32);
    CHECK(dot_product({1, 2, 3}, {10}) == 10);
    CHECK(dot_product({}, {1}) == 0);
}

TEST_CASE("differences compares neighbours") {
    CHECK(differences({1, 4, 2}) == std::vector<int>{3, -2});
    CHECK(differences({5}).empty());
    CHECK(differences({}).empty());
}

TEST_CASE("positions_of returns every matching index") {
    CHECK(positions_of({7, 1, 7}, 7) == std::vector<std::size_t>{0, 2});
    CHECK(positions_of({1, 2}, 7).empty());
}
