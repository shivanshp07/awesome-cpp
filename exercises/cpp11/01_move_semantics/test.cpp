#include <int_buffer.hpp>

#include <catch2/catch_test_macros.hpp>

#include <type_traits>
#include <utility>

namespace {
IntBuffer make_buffer() {
    IntBuffer buffer(3);
    buffer[0] = 10;
    buffer[1] = 20;
    buffer[2] = 30;
    return buffer;
}

// Hides self-assignment from compiler warnings.
IntBuffer& same(IntBuffer& buffer) { return buffer; }
}  // namespace

TEST_CASE("copy construction makes an independent copy") {
    IntBuffer a(2);
    a[0] = 1;
    a[1] = 2;
    IntBuffer b(a);
    REQUIRE(b.size() == 2);
    REQUIRE(b.data() != a.data());
    b[0] = 99;
    CHECK(a[0] == 1);
    CHECK(b[1] == 2);
}

TEST_CASE("copy assignment replaces the contents") {
    IntBuffer a(2);
    a[1] = 7;
    IntBuffer b(5);
    b = a;
    REQUIRE(b.size() == 2);
    REQUIRE(b.data() != a.data());
    CHECK(b[1] == 7);
}

TEST_CASE("self-assignment keeps the contents") {
    IntBuffer a(2);
    a[0] = 5;
    a = same(a);
    REQUIRE(a.size() == 2);
    CHECK(a[0] == 5);
    a = std::move(same(a));
    REQUIRE(a.size() == 2);
    CHECK(a[0] == 5);
}

TEST_CASE("move construction takes over the array") {
    IntBuffer a(2);
    a[0] = 5;
    const int* original = a.data();
    IntBuffer b(std::move(a));
    REQUIRE(b.data() == original);
    CHECK(b.size() == 2);
    CHECK(b[0] == 5);
    CHECK(a.data() == nullptr);
    CHECK(a.size() == 0);
}

TEST_CASE("move assignment takes over the array") {
    IntBuffer a(2);
    const int* original = a.data();
    IntBuffer b(4);
    b = std::move(a);
    REQUIRE(b.data() == original);
    CHECK(b.size() == 2);
    CHECK(a.data() == nullptr);
    CHECK(a.size() == 0);
}

TEST_CASE("a moved-from buffer can be copied and reused") {
    IntBuffer a(2);
    IntBuffer b(std::move(a));
    IntBuffer empty(a);
    CHECK(empty.size() == 0);
    a = make_buffer();
    REQUIRE(a.size() == 3);
    CHECK(a[2] == 30);
}

TEST_CASE("move operations are noexcept") {
    CHECK(std::is_nothrow_move_constructible<IntBuffer>::value);
    CHECK(std::is_nothrow_move_assignable<IntBuffer>::value);
}
