#include <numeric.hpp>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <string>

namespace {
template <typename T>
concept CanAverage = requires(const std::vector<T>& values) { average(values); };

template <typename T>
concept CanMeasure = requires(const T& value) { measure(value); };

struct Nothing {};
struct BadSize {
    std::string size() const { return "big"; }
};
}  // namespace

TEST_CASE("Numeric accepts numbers but not bool") {
    CHECK(Numeric<int>);
    CHECK(Numeric<unsigned long>);
    CHECK(Numeric<double>);
    CHECK_FALSE(Numeric<bool>);
    CHECK_FALSE(Numeric<std::string>);
}

TEST_CASE("Sized checks for a usable size()") {
    CHECK(Sized<std::string>);
    CHECK(Sized<std::vector<int>>);
    CHECK_FALSE(Sized<int>);
    CHECK_FALSE(Sized<BadSize>);
}

TEST_CASE("average computes the mean of numbers only") {
    CHECK(average(std::vector<int>{1, 2}) == Catch::Approx(1.5));
    CHECK(average(std::vector<double>{}) == Catch::Approx(0.0));
    CHECK(CanAverage<int>);
    CHECK_FALSE(CanAverage<std::string>);
}

TEST_CASE("measure picks an overload by constraint") {
    CHECK(measure(2.5) == Catch::Approx(2.5));
    CHECK(measure(std::string("four")) == Catch::Approx(4.0));
    CHECK_FALSE(CanMeasure<Nothing>);
}
