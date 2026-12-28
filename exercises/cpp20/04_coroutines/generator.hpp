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

        // TODO: store the value.
        std::suspend_always yield_value(int value) { return {}; }
    };

    Generator(Generator&& other) noexcept : handle_(std::exchange(other.handle_, nullptr)) {}
    Generator& operator=(Generator&&) = delete;

    // TODO: free the coroutine frame. A moved-from generator has no frame.
    ~Generator() {}

    // TODO: resume the coroutine, and say whether it yielded a value.
    bool next() { return false; }

    // The most recent value. Call it only after next() has returned true.
    int value() const { return handle_.promise().current; }

private:
    explicit Generator(std::coroutine_handle<promise_type> handle) : handle_(handle) {}

    std::coroutine_handle<promise_type> handle_;
};

// TODO: yield n, n - 1, ..., 1.
inline Generator countdown(int n) { co_return; }

// TODO: yield the Fibonacci numbers without end.
inline Generator fibonacci() { co_return; }
