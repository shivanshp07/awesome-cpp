# Threads and a blocking queue

**You will practise:** `std::thread`, `std::mutex`, lock guards, `std::condition_variable`.

## Task

In `queue.hpp`:

1. `parallel_sum` splits the values between `thread_count` threads and returns the total. It must work when there are fewer values than threads.
2. `BlockingQueue::push` adds a value and wakes one waiting thread.
3. `BlockingQueue::pop` waits until there is a value or the queue is closed. It stores the oldest value in `out` and returns `true`. Once the queue is both closed and empty, it returns `false`.
4. `BlockingQueue::close` wakes every waiting thread.

A mistake here can make the tests hang. CTest stops them after 30 seconds.

Passing tests do not prove that there is no data race, so also run them with ThreadSanitizer:

```sh
cmake -B build-tsan -DCMAKE_CXX_FLAGS=-fsanitize=thread
cmake --build build-tsan --target cpp11_04_threads
ctest --test-dir build-tsan -R '^cpp11.04' --output-on-failure
```

## Think about it

Why must `pop` check its condition again after it wakes up?
