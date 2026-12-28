#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

struct Circle : Shape {
    explicit Circle(double r) : radius(r) {}
    double area() const override { return 3.14159265358979 * radius * radius; }
    double radius;
};

struct Square : Shape {
    explicit Square(double s) : side(s) {}
    double area() const override { return side * side; }
    double side;
};

// TODO: create the shape that kind names.
inline std::unique_ptr<Shape> make_shape(const std::string& kind, double size) { return nullptr; }

class Drawing {
public:
    // TODO: take ownership of the shape, unless the pointer is empty.
    void add(std::unique_ptr<Shape> shape) {}

    std::size_t size() const { return shapes_.size(); }

    // TODO: add up the areas of all shapes.
    double total_area() const { return -1.0; }

    // TODO: remove the last shape and give it to the caller.
    std::unique_ptr<Shape> take_last() { return nullptr; }

private:
    std::vector<std::unique_ptr<Shape>> shapes_;
};
