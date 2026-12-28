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

// TODO: return the fee in cents.
inline int fee(const Payment& payment) { return -1; }

// TODO: describe the payment.
inline std::string describe(const Payment& payment) { return "TODO"; }

// TODO: add up the card payments.
inline int card_total(const std::vector<Payment>& payments) { return -1; }
