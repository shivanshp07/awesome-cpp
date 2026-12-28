#include <lambdas.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("count_above counts values strictly above the limit") {
    CHECK(count_above({1, 5, 10, 15}, 5) == 2);
    CHECK(count_above({1, 5, 10, 15}, 0) == 4);
    CHECK(count_above({}, 0) == 0);
}

TEST_CASE("sort_by_length is stable") {
    std::vector<std::string> words{"pear", "fig", "kiwi", "banana", "nut"};
    sort_by_length(words);
    CHECK(words == std::vector<std::string>{"fig", "nut", "pear", "kiwi", "banana"});
}

TEST_CASE("counters keep separate state") {
    auto a = make_counter(5);
    auto b = make_counter(100);
    CHECK(a() == 5);
    CHECK(a() == 6);
    CHECK(b() == 100);
    CHECK(a() == 7);
}

TEST_CASE("compose applies g first and then f") {
    auto add_one = [](int x) { return x + 1; };
    auto twice = [](int x) { return x * 2; };
    CHECK(compose(add_one, twice)(10) == 21);
    CHECK(compose(twice, add_one)(10) == 22);
}
