#pragma once

#include <coroutine>
#include <exception>
#include <utility>

class Generator {
public:
    struct promise_type {
        int current = 0;

        Generator get_return_object() {
            return Generator(std::coroutine_handle<promise_type>::from_promise(*this));
        }
        // Start suspended, so that nothing runs before the first next().
        std::suspend_always initial_suspend() noexcept { return {}; }
        // Stay suspended at the end, so that done() can still be called.
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }

        std::suspend_always yield_value(int value) {
            current = value;
            return {};
        }
    };

    Generator(Generator&& other) noexcept : handle_(std::exchange(other.handle_, nullptr)) {}
    Generator& operator=(Generator&&) = delete;

    ~Generator() {
        if (handle_) handle_.destroy();
    }

    bool next() {
        // Resuming a finished coroutine is undefined behaviour.
        if (!handle_ || handle_.done()) return false;
        handle_.resume();
        return !handle_.done();
    }

    // The most recent value. Call it only after next() has returned true.
    int value() const { return handle_.promise().current; }

private:
    explicit Generator(std::coroutine_handle<promise_type> handle) : handle_(handle) {}

    std::coroutine_handle<promise_type> handle_;
};

inline Generator countdown(int n) {
    for (; n > 0; --n) co_yield n;
}

inline Generator fibonacci() {
    // Unsigned, because the sum eventually wraps around.
    unsigned current = 0;
    unsigned next = 1;
    while (true) {
        co_yield static_cast<int>(current);
        current = std::exchange(next, current + next);
    }
}
