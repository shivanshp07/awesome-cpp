# Shared and weak ownership

Build a tree in which parents own their children, and children can find their parent without keeping it alive.

**You will practise:** `std::shared_ptr`, `std::weak_ptr`, `std::enable_shared_from_this`, reference cycles.

## Task

In `tree.hpp`:

1. `add_child` stores the child and records this node as its parent.
2. `parent` returns the parent, or an empty pointer if there is none or it has been destroyed.
3. `path` returns the names from the root down to this node, such as `"root/usr/bin"`.

You may change the private members. Nodes are always created with `std::make_shared`.

## Think about it

One test checks that every node is destroyed. What happens if `parent_` is a `std::shared_ptr`?
