#pragma once

#include <algorithm>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

inline long long parallel_sum(const std::vector<int>& values, std::size_t thread_count) {
    // Each thread writes only its own element, so no lock is needed.
    std::vector<long long> partial(thread_count, 0);
    std::vector<std::thread> threads;
    for (std::size_t t = 0; t < thread_count; ++t) {
        threads.emplace_back([&values, &partial, t, thread_count] {
            const std::size_t begin = values.size() * t / thread_count;
            const std::size_t end = values.size() * (t + 1) / thread_count;
            long long sum = 0;
            for (std::size_t i = begin; i < end; ++i) sum += values[i];
            partial[t] = sum;
        });
    }
    for (std::thread& thread : threads) thread.join();

    long long total = 0;
    for (long long sum : partial) total += sum;
    return total;
}

template <typename T>
class BlockingQueue {
public:
    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            values_.push_back(std::move(value));
        }
        ready_.notify_one();
    }

    bool pop(T& out) {
        std::unique_lock<std::mutex> lock(mutex_);
        ready_.wait(lock, [this] { return closed_ || !values_.empty(); });
        if (values_.empty()) return false;
        out = std::move(values_.front());
        values_.pop_front();
        return true;
    }

    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }
        ready_.notify_all();
    }

private:
    std::mutex mutex_;
    std::condition_variable ready_;
    std::deque<T> values_;
    bool closed_ = false;
};
