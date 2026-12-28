#pragma once

#include <cstddef>
#include <vector>

template <typename T>
class Grid {
public:
    // TODO: create all the elements.
    Grid(std::size_t rows, std::size_t columns) : rows_(rows), columns_(columns), cells_(1) {}

    std::size_t rows() const { return rows_; }
    std::size_t columns() const { return columns_; }

    // TODO: return the element at this row and column, in both versions.
    T& operator[](std::size_t row, std::size_t column) { return cells_[0]; }
    const T& operator[](std::size_t row, std::size_t column) const { return cells_[0]; }

    // TODO: swap rows and columns.
    Grid transposed() const { return *this; }

private:
    std::size_t rows_;
    std::size_t columns_;
    std::vector<T> cells_;
};
