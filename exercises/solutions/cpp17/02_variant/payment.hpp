#pragma once

#include <string>
#include <variant>
#include <vector>

struct Cash {
    int cents;
};
struct Card {
    int cents;
    std::string last_digits;
};
struct Transfer {
    int cents;
    std::string account;
};

using Payment = std::variant<Cash, Card, Transfer>;

// Combines several lambdas into one object, for use with std::visit:
//   std::visit(Overloaded{[](const Cash&) {...}, [](const Card&) {...}, ...}, payment)
template <typename... Fs>
struct Overloaded : Fs... {
    using Fs::operator()...;
};
template <typename... Fs>
Overloaded(Fs...) -> Overloaded<Fs...>;

inline int fee(const Payment& payment) {
    return std::visit(Overloaded{
                          [](const Cash&) { return 0; },
                          [](const Card& card) { return card.cents / 50; },
                          [](const Transfer&) { return 25; },
                      },
                      payment);
}

inline std::string describe(const Payment& payment) {
    return std::visit(
        Overloaded{
            [](const Cash&) { return std::string("cash"); },
            [](const Card& card) { return "card ending " + card.last_digits; },
            [](const Transfer& transfer) { return "transfer to " + transfer.account; },
        },
        payment);
}

inline int card_total(const std::vector<Payment>& payments) {
    int total = 0;
    for (const auto& payment : payments) {
        if (const auto* card = std::get_if<Card>(&payment)) total += card->cents;
    }
    return total;
}
