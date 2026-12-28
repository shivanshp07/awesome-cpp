#pragma once

#include <algorithm>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

// TODO: give each thread its own part of the values, and add up the results.
inline long long parallel_sum(const std::vector<int>& values, std::size_t thread_count) {
    return -1;
}

template <typename T>
class BlockingQueue {
public:
    // TODO: add the value and wake one waiting thread.
    void push(T value) {}

    // TODO: wait for a value, or for the queue to be closed.
    bool pop(T& out) { return false; }

    // TODO: wake every waiting thread.
    void close() {}

private:
    std::mutex mutex_;
    std::condition_variable ready_;
    std::deque<T> values_;
    bool closed_ = false;
};
