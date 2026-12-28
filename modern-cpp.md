# Modern C++: a short, current list

For a developer with about two years of C++, mostly in the older style, who wants to write C++20 and C++23 and follow C++26. Last reviewed in December 2026.

Items marked **(judgement call)** are ones where a reasonable person could choose differently. The reason is given beside each. Books marked **(paid)** are not free.

## Start here

If you only do five things, do these, in this order:

1. Watch the smart pointers and move semantics talks below. They are the biggest change from older C++.
2. Read *Effective Modern C++*, then *A Tour of C++* for what came after C++14.
3. Turn on AddressSanitizer and UndefinedBehaviorSanitizer in your own project.
4. Watch the ranges and error handling talks.
5. Keep the C++ Core Guidelines open while you write real code.

## Books and courses

* [Effective Modern C++](https://www.oreilly.com/library/view/effective-modern-c/9781491908419/) - Scott Meyers on `auto`, smart pointers, move semantics and lambdas, for people who already know older C++. **(judgement call: it is from 2014 and stops at C++14, but that is the step you are taking first)** (paid)
* [A Tour of C++, 3rd edition](https://www.stroustrup.com/tour3.html) - Stroustrup's overview of C++20 for people who can already program, so it skips the basics. (paid)
* [Professional C++, 6th edition](https://www.oreilly.com/library/view/professional-c-6th/9781394193172/) - Marc Gregoire's 2024 reference, and the one large book here that covers C++23. (paid)
* [C++ Software Design](https://www.oreilly.com/library/view/c-software-design/9781098113155/) - Klaus Iglberger on managing dependencies and on design patterns such as type erasure, which language tutorials leave out. (paid)
* [100 C++ Mistakes and How to Avoid Them](https://www.manning.com/books/100-c-plus-plus-mistakes-and-how-to-avoid-them) - A 2025 book on diagnosing and improving older code, from C++98 through C++23. **(judgement call: most useful if you still work in an older codebase)** (paid)
* [C++ Concurrency in Action, 2nd edition](https://www.manning.com/books/c-plus-plus-concurrency-in-action-second-edition) - Still a thorough treatment of threads, atomics and the memory model. **(judgement call: it is from 2019 and covers up to C++17, so it predates `std::jthread` and standard coroutines)** (paid)

## Reference

* [Learn C++](https://www.learncpp.com/) - Free tutorial that starts from zero, so use it to look up single topics and for its introductions to each standard up to C++23.
* [cppreference](https://cppreference.com/cpp) - The reference to check first. It returned from a long read-only period in April 2026 and now covers C++26.
* [Compiler support tables](https://cppreference.com/cpp/compiler_support) - Shows which compiler version has a feature before you rely on it.
* [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) - Rules with reasons, edited by Stroustrup and Sutter and still updated in 2026.

## Smart pointers and move semantics

* [Back to Basics: C++ Smart Pointers](https://www.youtube.com/watch?v=YokY6HzLkXs) - David Olsen's introductory talk from CppCon 2022, and the first step away from manual `new` and `delete`.
* [Back to Basics: Move Semantics](https://www.youtube.com/watch?v=szU5b972F7E) - Ben Saks at CppCon 2025 on what moves cost, how to write movable types and how this relates to return value optimization.

## Ranges

* [Back to Basics: C++ Ranges](https://www.youtube.com/watch?v=Q434UHWRzI0) - Mike Shah's introductory talk from CppCon 2025, and the place to start on ranges.
* [Range adaptors on Microsoft Learn](https://learn.microsoft.com/en-us/cpp/standard-library/range-adaptors) - A complete example program for most C++20 adaptors.
* [Ranges library on cppreference](https://cppreference.com/cpp/ranges) - Adds the C++23 and C++26 adaptors that the Microsoft page lacks, such as `zip`, `chunk` and `concat`.
* [105 STL Algorithms in Less Than an Hour](https://www.youtube.com/watch?v=2olsGf6JIkU) - Jonathan Boccara groups the algorithms so that you can remember them. **(judgement call: kept from the 2018 talks because the ranges algorithms build on the same set)**

## Error handling and `std::expected`

* [Using std::expected from C++23](https://www.cppstories.com/2024/expected-cpp23/) - Explains when to use it over exceptions, `std::optional` or `std::variant`.
* [std::expected - Monadic Extensions](https://www.cppstories.com/2024/expected-cpp23-monadic/) - The follow-up on chaining with `and_then`, `transform` and `or_else`, compared with plain if/else checks.
* [Modern C++ Error Handling](https://www.youtube.com/watch?v=n1sJtsjbkKo) - Phil Nash at CppCon 2024 compares every option, from error codes to `std::expected`.

## Sanitizers and hardening

* [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) - Finds out-of-bounds access and use-after-free at about a 2x slowdown, so turn it on first.
* [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html) - Finds signed overflow, bad shifts and misaligned or null pointer use.
* [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) - Finds data races. It costs 5x to 15x, so run it on concurrency tests.
* [Instrumenting the Stack: Strategies for End-to-end Sanitizer Adoption](https://www.youtube.com/watch?v=TSrymTXw5w8) - Damien Buhl at CppCon 2025 on using sanitizers across a full CMake build, including third-party dependencies.
* [Compiler Options Hardening Guide for C and C++](https://best.openssf.org/Compiler-Hardening-Guides/Compiler-Options-Hardening-Guide-for-C-and-C++) - Which GCC and Clang flags to ship with and why, updated in August 2026.
* [libc++ hardening modes](https://libcxx.llvm.org/Hardening.html) - Bounds checks in the standard library, with a mode cheap enough for production.

## Design for speed

* [More Speed & Simplicity: Practical Data-Oriented Design in C++](https://www.youtube.com/watch?v=SzjJfKHygaQ) - Vittorio Romeo's CppCon 2025 keynote on how data layout affects speed. **(judgement call: a next step, not a first one)**

## C++26

The committee finished technical work on C++26 in March 2026. Learn what is coming, but write C++20 and C++23 for now: at the time of review, cppreference listed reflection and contracts in GCC 16 only, and no compiler support for `std::execution`.

* [C++26 is done!](https://herbsutter.com/2026/03/29/c26-is-done-trip-report-march-2026-iso-c-standards-meeting-london-croydon-uk/) - Herb Sutter's short summary of reflection, contracts, memory safety and `std::execution`.
* [How C++26 changes the way we write code](https://cppcon.org/2026-keynote-how-c26-changes-the-way-we-write-code-timur-doumler-prerelease/) - Timur Doumler's CppCon 2026 keynote. Watch this one if you watch only one C++26 talk.
* [Reflection: C++'s Decade-Defining Rocket Engine](https://www.youtube.com/watch?v=7z9NNrRDHQU) - Herb Sutter's CppCon 2025 keynote on the largest C++26 feature.
* [The Joy of C++26 Contracts](https://www.youtube.com/watch?v=oitYvDe4nps) - Herb Sutter on why contracts improve on `assert`, with best practices and common misconceptions.

## Keeping up

* [CppCon 2026 slides](https://github.com/CppCon/CppCon2026) and [CppCon 2025 slides](https://github.com/CppCon/CppCon2025) - Skim the titles and slides before giving a talk an hour.
* [C++Now 2026 videos](https://cppnow.org/announcements/2026/07/cppnow-2026-videos-are-now-being-published-on-youtube/) - Announcement with a link to the channel. **(judgement call: C++Now talks tend to be more advanced, so come back to these later)**

## What was left out, and why

* **Beginner and Qt 3 era books** from [books.md](books.md), such as *Thinking in C++* and *C++ GUI Programming With Qt 3*. They predate modern C++.
* **The 2014 talks** in [videos.md](videos.md). *Modern C++: What You Need to Know* and *The Essence of C++* describe C++ as it was before C++17.
* **C books and tutorials.** They are useful for C, but they teach habits that modern C++ replaces.
* **Conference slide archives before 2025.** They remain in the [README](README.md#articles).
