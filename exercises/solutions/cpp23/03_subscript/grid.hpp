#pragma once

#include <cstddef>
#include <vector>

template <typename T>
class Grid {
public:
    Grid(std::size_t rows, std::size_t columns)
        : rows_(rows), columns_(columns), cells_(rows * columns) {}

    std::size_t rows() const { return rows_; }
    std::size_t columns() const { return columns_; }

    T& operator[](std::size_t row, std::size_t column) { return cells_[row * columns_ + column]; }
    const T& operator[](std::size_t row, std::size_t column) const {
        return cells_[row * columns_ + column];
    }

    Grid transposed() const {
        Grid result(columns_, rows_);
        for (std::size_t row = 0; row < rows_; ++row) {
            for (std::size_t column = 0; column < columns_; ++column) {
                result[column, row] = (*this)[row, column];
            }
        }
        return result;
    }

private:
    std::size_t rows_;
    std::size_t columns_;
    std::vector<T> cells_;
};
