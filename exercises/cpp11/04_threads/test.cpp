#include <queue.hpp>

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <numeric>
#include <thread>
#include <vector>

TEST_CASE("parallel_sum matches a plain sum") {
    std::vector<int> values(1000);
    std::iota(values.begin(), values.end(), 1);
    CHECK(parallel_sum(values, 1) == 500500);
    CHECK(parallel_sum(values, 4) == 500500);
    CHECK(parallel_sum(values, 7) == 500500);
    CHECK(parallel_sum({5, 6}, 8) == 11);
    CHECK(parallel_sum({}, 3) == 0);
}

TEST_CASE("the queue returns values in order") {
    BlockingQueue<int> queue;
    queue.push(1);
    queue.push(2);
    queue.close();
    int value = 0;
    REQUIRE(queue.pop(value));
    CHECK(value == 1);
    REQUIRE(queue.pop(value));
    CHECK(value == 2);
    CHECK_FALSE(queue.pop(value));
}

TEST_CASE("pop waits for a value") {
    BlockingQueue<int> queue;
    int value = 0;
    bool received = false;
    std::thread consumer([&] { received = queue.pop(value); });
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    queue.push(42);
    consumer.join();
    CHECK(received);
    CHECK(value == 42);
}

TEST_CASE("several producers and consumers lose nothing") {
    BlockingQueue<int> queue;
    std::atomic<long long> total{0};
    std::atomic<int> count{0};

    std::vector<std::thread> consumers;
    for (int i = 0; i < 3; ++i) {
        consumers.emplace_back([&] {
            int value = 0;
            while (queue.pop(value)) {
                total += value;
                ++count;
            }
        });
    }
    std::vector<std::thread> producers;
    for (int i = 0; i < 2; ++i) {
        producers.emplace_back([&] {
            for (int value = 1; value <= 500; ++value) queue.push(value);
        });
    }
    for (auto& producer : producers) producer.join();
    queue.close();
    for (auto& consumer : consumers) consumer.join();

    CHECK(count == 1000);
    CHECK(total == 250500);
}
