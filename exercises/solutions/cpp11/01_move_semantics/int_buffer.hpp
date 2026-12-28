#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>

class IntBuffer {
public:
    explicit IntBuffer(std::size_t size) : size_(size), data_(new int[size]()) {}

    ~IntBuffer() { delete[] data_; }

    IntBuffer(const IntBuffer& other)
        : size_(other.size_), data_(other.data_ ? new int[other.size_] : nullptr) {
        std::copy(other.data_, other.data_ + other.size_, data_);
    }

    // Copy first, then swap: if the allocation throws, *this is unchanged.
    IntBuffer& operator=(const IntBuffer& other) {
        if (this != &other) {
            IntBuffer copy(other);
            swap(copy);
        }
        return *this;
    }

    IntBuffer(IntBuffer&& other) noexcept : size_(other.size_), data_(other.data_) {
        other.size_ = 0;
        other.data_ = nullptr;
    }

    // The temporary takes other's array, and frees our old one when it dies.
    IntBuffer& operator=(IntBuffer&& other) noexcept {
        if (this != &other) {
            IntBuffer taken(std::move(other));
            swap(taken);
        }
        return *this;
    }

    std::size_t size() const { return size_; }
    int* data() { return data_; }
    const int* data() const { return data_; }
    int& operator[](std::size_t i) { return data_[i]; }
    const int& operator[](std::size_t i) const { return data_[i]; }

private:
    void swap(IntBuffer& other) noexcept {
        std::swap(size_, other.size_);
        std::swap(data_, other.data_);
    }

    std::size_t size_;
    int* data_;
};
