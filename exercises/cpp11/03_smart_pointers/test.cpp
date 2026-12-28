#include <tree.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("add_child stores the child and sets its parent") {
    auto root = std::make_shared<Node>("root");
    auto child = std::make_shared<Node>("usr");
    root->add_child(child);
    CHECK(root->child_count() == 1);
    CHECK(child->parent() == root);
    CHECK(root->parent() == nullptr);
}

TEST_CASE("a parent keeps its children alive") {
    auto root = std::make_shared<Node>("root");
    std::weak_ptr<Node> watch;
    {
        auto child = std::make_shared<Node>("usr");
        watch = child;
        root->add_child(child);
    }
    CHECK_FALSE(watch.expired());
}

TEST_CASE("path lists the names from the root") {
    auto root = std::make_shared<Node>("root");
    auto usr = std::make_shared<Node>("usr");
    auto bin = std::make_shared<Node>("bin");
    root->add_child(usr);
    usr->add_child(bin);
    CHECK(root->path() == "root");
    CHECK(bin->path() == "root/usr/bin");
}

TEST_CASE("nodes do not keep each other alive in a cycle") {
    auto root = std::make_shared<Node>("root");
    auto child = std::make_shared<Node>("usr");
    root->add_child(child);
    REQUIRE(child->parent() == root);

    std::weak_ptr<Node> watch_root = root;
    std::weak_ptr<Node> watch_child = child;
    root.reset();
    CHECK(watch_root.expired());
    CHECK(child->parent() == nullptr);
    child.reset();
    CHECK(watch_child.expired());
}
