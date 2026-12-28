#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Node : public std::enable_shared_from_this<Node> {
public:
    explicit Node(std::string name) : name_(std::move(name)) {}

    const std::string& name() const { return name_; }
    std::size_t child_count() const { return children_.size(); }

    void add_child(std::shared_ptr<Node> child) {
        child->parent_ = shared_from_this();
        children_.push_back(std::move(child));
    }

    std::shared_ptr<Node> parent() const { return parent_.lock(); }

    std::string path() const {
        const auto up = parent();
        return up ? up->path() + "/" + name_ : name_;
    }

private:
    std::string name_;
    std::vector<std::shared_ptr<Node>> children_;
    std::weak_ptr<Node> parent_;
};
