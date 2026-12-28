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

    // TODO: store the child, and make this node its parent.
    void add_child(std::shared_ptr<Node> child) {}

    // TODO: return the parent if it still exists.
    std::shared_ptr<Node> parent() const { return nullptr; }

    // TODO: return the names from the root to this node, separated by '/'.
    std::string path() const { return ""; }

private:
    std::string name_;
    std::vector<std::shared_ptr<Node>> children_;
    // TODO: add a member that refers to the parent without owning it.
};
