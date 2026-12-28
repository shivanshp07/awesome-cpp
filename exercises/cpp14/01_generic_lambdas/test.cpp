#include <generic_lambdas.hpp>

#include <catch2/catch_test_macros.hpp>

#include <map>
#include <string>
#include <type_traits>
#include <vector>

TEST_CASE("make_adder works for several types") {
    auto add_two = make_adder(2);
    CHECK(add_two(3) == 5);
    CHECK(add_two(1.5) == 3.5);
    auto exclaim = make_adder(std::string("!"));
    CHECK(exclaim(std::string("hi")) == "hi!");
}

TEST_CASE("make_box owns the pointer") {
    auto box = make_box(std::make_unique<int>(42));
    CHECK(box() == 42);
    // A lambda that holds a unique_ptr can be moved but not copied.
    CHECK_FALSE(std::is_copy_constructible<decltype(box)>::value);
    auto moved = std::move(box);
    CHECK(moved() == 42);
}

TEST_CASE("for_each_pair visits every entry") {
    std::map<std::string, int> stock{{"apple", 3}, {"pear", 4}};
    std::string keys;
    int total = 0;
    for_each_pair(stock, [&](const auto& key, const auto& value) {
        keys += key + ";";
        total += value;
    });
    CHECK(keys == "apple;pear;");
    CHECK(total == 7);

    std::vector<std::pair<int, int>> pairs{{1, 2}, {3, 4}};
    int sum = 0;
    for_each_pair(pairs, [&](auto a, auto b) { sum += a * b; });
    CHECK(sum == 14);
}
