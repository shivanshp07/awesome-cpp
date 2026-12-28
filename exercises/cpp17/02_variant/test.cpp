#include <payment.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("fee depends on the payment type") {
    CHECK(fee(Cash{1000}) == 0);
    CHECK(fee(Card{1000, "1234"}) == 20);
    CHECK(fee(Card{99, "1234"}) == 1);
    CHECK(fee(Transfer{1000, "DE01"}) == 25);
}

TEST_CASE("describe names the payment") {
    CHECK(describe(Cash{5}) == "cash");
    CHECK(describe(Card{5, "1234"}) == "card ending 1234");
    CHECK(describe(Transfer{5, "DE01"}) == "transfer to DE01");
}

TEST_CASE("card_total ignores other payments") {
    CHECK(card_total({}) == 0);
    CHECK(card_total({Cash{100}, Card{200, "1"}, Transfer{400, "x"}, Card{800, "2"}}) == 1000);
}
