#include <grid.hpp>

#include <catch2/catch_test_macros.hpp>

#include <string>

namespace {
Grid<int> make_grid() {
    Grid<int> grid(2, 3);
    int next = 1;
    for (std::size_t row = 0; row < 2; ++row) {
        for (std::size_t column = 0; column < 3; ++column) grid[row, column] = next++;
    }
    return grid;
}
}  // namespace

TEST_CASE("each cell has its own storage") {
    const Grid<int> grid = make_grid();
    CHECK((grid[0, 0]) == 1);
    CHECK((grid[0, 2]) == 3);
    CHECK((grid[1, 0]) == 4);
    CHECK((grid[1, 2]) == 6);
}

TEST_CASE("a row is contiguous in memory") {
    Grid<int> grid(2, 3);
    CHECK(&grid[0, 1] == &grid[0, 0] + 1);
    CHECK(&grid[1, 0] == &grid[0, 0] + 3);
}

TEST_CASE("cells start with a default value") {
    Grid<std::string> grid(2, 2);
    grid[0, 0] = "x";
    CHECK((grid[1, 1]) == "");
}

TEST_CASE("transposed swaps rows and columns") {
    const Grid<int> flipped = make_grid().transposed();
    REQUIRE(flipped.rows() == 3);
    REQUIRE(flipped.columns() == 2);
    CHECK((flipped[2, 0]) == 3);
    CHECK((flipped[0, 1]) == 4);
}
