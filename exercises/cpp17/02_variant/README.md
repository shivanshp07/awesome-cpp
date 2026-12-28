# Closed sets of types with `std::variant`

A payment is cash, a card payment or a bank transfer. Handle each case without inheritance.

**You will practise:** `std::variant`, `std::visit`, `std::get_if`, the "overloaded" helper.

## Task

In `payment.hpp`:

1. `fee` returns the fee in cents: nothing for cash, 2% of the amount for a card (rounded down), and 25 for a transfer.
2. `describe` returns `"cash"`, `"card ending 1234"` or `"transfer to <account>"`.
3. `card_total` adds up the amounts of the card payments only.

Use `std::visit` for the first two. The `Overloaded` helper is provided.

## Think about it

Add a fourth payment type to the variant. What does the compiler tell you, and what would it have said about a chain of `if` statements?
