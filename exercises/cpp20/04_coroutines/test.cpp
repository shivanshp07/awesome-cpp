#include <generator.hpp>

#include <catch2/catch_test_macros.hpp>

#include <utility>
#include <vector>

namespace {
struct CountsDestruction {
    int& count;
    ~CountsDestruction() { ++count; }
};

Generator tracked(int& destroyed) {
    CountsDestruction guard{destroyed};
    co_yield 1;
    co_yield 2;
}
}  // namespace

TEST_CASE("countdown yields each value and then stops") {
    auto numbers = countdown(3);
    std::vector<int> seen;
    while (numbers.next()) seen.push_back(numbers.value());
    CHECK(seen == std::vector<int>{3, 2, 1});
    CHECK_FALSE(numbers.next());
}

TEST_CASE("an empty countdown yields nothing, unlike a countdown from one") {
    auto none = countdown(0);
    CHECK_FALSE(none.next());
    auto one = countdown(1);
    CHECK(one.next());
    CHECK_FALSE(one.next());
}

TEST_CASE("fibonacci is endless, but runs only on demand") {
    auto numbers = fibonacci();
    std::vector<int> seen;
    while (seen.size() < 7 && numbers.next()) seen.push_back(numbers.value());
    CHECK(seen == std::vector<int>{0, 1, 1, 2, 3, 5, 8});
}

TEST_CASE("stopping early frees the coroutine frame") {
    int destroyed = 0;
    {
        auto numbers = tracked(destroyed);
        REQUIRE(numbers.next());
        CHECK(numbers.value() == 1);
        auto moved = std::move(numbers);
        REQUIRE(moved.next());
        CHECK(moved.value() == 2);
        CHECK(destroyed == 0);
    }
    CHECK(destroyed == 1);
}
