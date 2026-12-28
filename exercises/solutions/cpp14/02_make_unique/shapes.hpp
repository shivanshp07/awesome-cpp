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

inline std::unique_ptr<Shape> make_shape(const std::string& kind, double size) {
    if (kind == "circle") return std::make_unique<Circle>(size);
    if (kind == "square") return std::make_unique<Square>(size);
    return nullptr;
}

class Drawing {
public:
    void add(std::unique_ptr<Shape> shape) {
        if (shape) shapes_.push_back(std::move(shape));
    }

    std::size_t size() const { return shapes_.size(); }

    double total_area() const {
        double total = 0.0;
        for (const auto& shape : shapes_) total += shape->area();
        return total;
    }

    std::unique_ptr<Shape> take_last() {
        if (shapes_.empty()) return nullptr;
        auto last = std::move(shapes_.back());
        shapes_.pop_back();
        return last;
    }

private:
    std::vector<std::unique_ptr<Shape>> shapes_;
};
