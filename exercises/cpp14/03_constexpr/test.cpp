#include <compile_time.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("fibonacci is computed at compile time") {
    constexpr auto f0 = fibonacci(0);
    constexpr auto f1 = fibonacci(1);
    constexpr auto f10 = fibonacci(10);
    constexpr auto f90 = fibonacci(90);
    CHECK(f0 == 0);
    CHECK(f1 == 1);
    CHECK(f10 == 55);
    CHECK(f90 == 2880067194370816120ULL);
}

TEST_CASE("is_prime is computed at compile time") {
    constexpr bool p0 = is_prime(0);
    constexpr bool p1 = is_prime(1);
    constexpr bool p2 = is_prime(2);
    constexpr bool p9 = is_prime(9);
    constexpr bool p97 = is_prime(97);
    CHECK_FALSE(p0);
    CHECK_FALSE(p1);
    CHECK(p2);
    CHECK_FALSE(p9);
    CHECK(p97);
}

TEST_CASE("count_char is computed at compile time") {
    constexpr auto s = count_char("mississippi", 's');
    constexpr auto none = count_char("", 'x');
    CHECK(s == 4);
    CHECK(none == 0);
}
