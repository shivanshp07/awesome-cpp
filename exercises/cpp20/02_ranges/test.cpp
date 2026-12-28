#include <people.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("even_squares filters and transforms") {
    CHECK(even_squares({1, 2, 3, 4}) == std::vector<int>{4, 16});
    CHECK(even_squares({-2, 0}) == std::vector<int>{4, 0});
    CHECK(even_squares({1, 3}).empty());
}

TEST_CASE("sort_by_age sorts from youngest to oldest") {
    std::vector<Person> people{{"Ana", 40}, {"Ben", 9}, {"Cy", 25}};
    sort_by_age(people);
    CHECK(people[0].name == "Ben");
    CHECK(people[1].name == "Cy");
    CHECK(people[2].name == "Ana");
}

TEST_CASE("first_adult_names keeps the original order") {
    const std::vector<Person> people{{"Ana", 40}, {"Ben", 9}, {"Cy", 18}, {"Di", 17}, {"Ed", 60}};
    CHECK(first_adult_names(people, 2) == std::vector<std::string>{"Ana", "Cy"});
    CHECK(first_adult_names(people, 10) == std::vector<std::string>{"Ana", "Cy", "Ed"});
    CHECK(first_adult_names(people, 0).empty());
}
