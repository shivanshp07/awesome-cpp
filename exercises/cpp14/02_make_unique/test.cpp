#include <shapes.hpp>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using Catch::Approx;

TEST_CASE("make_shape creates the named shape") {
    auto circle = make_shape("circle", 2.0);
    REQUIRE(circle != nullptr);
    CHECK(dynamic_cast<Circle*>(circle.get()) != nullptr);
    CHECK(circle->area() == Approx(12.5663706));

    auto square = make_shape("square", 3.0);
    REQUIRE(square != nullptr);
    CHECK(dynamic_cast<Square*>(square.get()) != nullptr);
    CHECK(square->area() == Approx(9.0));

    CHECK(make_shape("hexagon", 1.0) == nullptr);
}

TEST_CASE("a drawing owns its shapes") {
    Drawing drawing;
    CHECK(drawing.total_area() == Approx(0.0));
    drawing.add(std::make_unique<Square>(2.0));
    drawing.add(std::make_unique<Square>(3.0));
    drawing.add(nullptr);
    CHECK(drawing.size() == 2);
    CHECK(drawing.total_area() == Approx(13.0));
}

TEST_CASE("take_last hands over ownership") {
    Drawing drawing;
    CHECK(drawing.take_last() == nullptr);

    auto square = std::make_unique<Square>(5.0);
    const Shape* address = square.get();
    drawing.add(std::move(square));
    auto taken = drawing.take_last();
    REQUIRE(taken != nullptr);
    CHECK(taken.get() == address);
    CHECK(drawing.size() == 0);
}
