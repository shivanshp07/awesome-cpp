#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>

class IntBuffer {
public:
    explicit IntBuffer(std::size_t size) : size_(size), data_(new int[size]()) {}

    ~IntBuffer() { delete[] data_; }

    // TODO: make a deep copy.
    IntBuffer(const IntBuffer& other) : size_(0), data_(nullptr) {}

    // TODO: make a deep copy, free the old array, survive self-assignment.
    IntBuffer& operator=(const IntBuffer& other) { return *this; }

    // TODO: take over other's array, and add noexcept.
    IntBuffer(IntBuffer&& other) : size_(0), data_(nullptr) {}

    // TODO: take over other's array, free the old one, and add noexcept.
    IntBuffer& operator=(IntBuffer&& other) { return *this; }

    std::size_t size() const { return size_; }
    int* data() { return data_; }
    const int* data() const { return data_; }
    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }

private:
    std::size_t size_;
    int* data_;
};
