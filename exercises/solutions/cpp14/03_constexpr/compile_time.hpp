#pragma once

#include <cstddef>

constexpr unsigned long long fibonacci(unsigned n) {
    unsigned long long current = 0;
    unsigned long long next = 1;
    for (unsigned i = 0; i < n; ++i) {
        const unsigned long long sum = current + next;
        current = next;
        next = sum;
    }
    return current;
}

constexpr bool is_prime(unsigned n) {
    if (n < 2) return false;
    // Dividing avoids the overflow that d * d <= n risks for large n.
    for (unsigned d = 2; d <= n / d; ++d) {
        if (n % d == 0) return false;
    }
    return true;
}

constexpr std::size_t count_char(const char* text, char wanted) {
    std::size_t count = 0;
    for (; *text != '\0'; ++text) {
        if (*text == wanted) ++count;
    }
    return count;
}
