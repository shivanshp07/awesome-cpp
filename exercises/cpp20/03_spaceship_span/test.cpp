#include <version.hpp>

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <vector>

TEST_CASE("versions are ordered by number") {
    const Version v1_2_3{1, 2, 3, ""};
    CHECK((v1_2_3 < Version{2, 0, 0, ""}));
    CHECK((v1_2_3 < Version{1, 10, 0, ""}));
    CHECK((v1_2_3 > Version{1, 2, 2, ""}));
    CHECK((v1_2_3 != Version{1, 2, 4, ""}));
}

TEST_CASE("the label is ignored") {
    const Version a{1, 0, 0, "alpha"};
    const Version b{1, 0, 0, "beta"};
    CHECK((a == b));
    CHECK((a <= b));
    CHECK((a >= b));
}

TEST_CASE("latest works on any contiguous container") {
    const std::vector<Version> list{{1, 0, 0, "a"}, {1, 4, 0, "b"}, {1, 3, 9, "c"}};
    const auto from_vector = latest(list);
    REQUIRE(from_vector.has_value());
    CHECK(from_vector->label == "b");

    const std::array<Version, 1> single{Version{0, 1, 0, "only"}};
    const auto from_array = latest(single);
    REQUIRE(from_array.has_value());
    CHECK(from_array->label == "only");

    CHECK_FALSE(latest({}).has_value());
}

TEST_CASE("bump_patches changes the caller's data") {
    std::vector<Version> list{{1, 0, 0, ""}, {1, 4, 7, ""}, {2, 0, 0, ""}};
    bump_patches(std::span(list).first(2));
    CHECK(list[0].patch_number == 1);
    CHECK(list[1].patch_number == 8);
    CHECK(list[2].patch_number == 0);
}
