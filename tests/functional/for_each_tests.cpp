#include <catch2/catch_test_macros.hpp>
#include <functional/ForEach.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <forward_list>
#include <list>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    namespace Algorithms = QProj::Algorithms;

    void increment(int& value) {
        ++value;
    }

    struct Scale {
        int factor;

        void operator()(int& value) const {
            value *= factor;
        }
    };
}

TEST_CASE("ForEach: empty and singleton ranges", "[for_each]") {
    std::vector<int> data;
    size_t calls{};
    auto action = [&](int& value) {
        ++calls;
        value += 3;
    };
    Algorithms::for_each(data.begin(), data.end(), action);
    REQUIRE(calls == 0);
    data.push_back(7);
    Algorithms::for_each(data.begin(), data.end(), action);
    REQUIRE(calls == 1);
    REQUIRE(data.front() == 10);
}

TEST_CASE("ForEach: visits each original object in order", "[for_each]") {
    std::vector<int> data{4, 1, 4, -2, 0, 9};
    const auto original = data;
    size_t calls{};
    Algorithms::for_each(data.begin(), data.end(), [&](int& value) {
        REQUIRE(calls < data.size());
        REQUIRE(&value == &data[calls]);
        REQUIRE(value == original[calls]);
        value += static_cast<int>(calls);
        ++calls;
    });
    REQUIRE(calls == data.size());
    REQUIRE((data == std::vector<int>{4, 2, 6, 1, 4, 14}));
}

TEST_CASE("ForEach: subrange boundaries", "[for_each]") {
    std::array<int, 7> data{0, 1, 2, 3, 4, 5, 6};
    Algorithms::for_each(data.begin() + 2, data.end() - 2, [](int& value) { value *= -1; });
    REQUIRE((data == std::array<int, 7>{0, 1, -2, -3, -4, 5, 6}));
    Algorithms::for_each(data.begin() + 3, data.begin() + 3, increment);
    REQUIRE(data[3] == -3);
}

TEST_CASE("ForEach: function pointers and function objects", "[for_each]") {
    int data[]{1, 2, 3, 4};
    Algorithms::for_each(data, data + 4, increment);
    Algorithms::for_each(data, data + 4, Scale{3});
    REQUIRE((std::vector<int>(data, data + 4) == std::vector<int>{6, 9, 12, 15}));
    int sum{};
    Algorithms::for_each(data, data + 4, [&](const int& value) { sum += value; });
    REQUIRE(sum == 42);
}

TEST_CASE("ForEach: forward and non-contiguous iterators", "[for_each]") {
    std::forward_list<int> forward{1, 2, 3};
    std::list<int> list{1, 2, 3};
    std::deque<int> deque{1, 2, 3};
    Algorithms::for_each(forward.begin(), forward.end(), increment);
    Algorithms::for_each(list.begin(), list.end(), increment);
    Algorithms::for_each(deque.begin(), deque.end(), increment);
    const std::vector<int> expected{2, 3, 4};
    REQUIRE(std::vector<int>(forward.begin(), forward.end()) == expected);
    REQUIRE(std::vector<int>(list.begin(), list.end()) == expected);
    REQUIRE(std::vector<int>(deque.begin(), deque.end()) == expected);
}

TEST_CASE("ForEach: strings and move-only objects", "[for_each]") {
    std::vector<std::string> words{"a", "", "xyz"};
    Algorithms::for_each(words.begin(), words.end(), [](std::string& value) { value += "!"; });
    REQUIRE((words == std::vector<std::string>{"a!", "!", "xyz!"}));
    std::vector<std::unique_ptr<int>> data;
    std::vector<int*> addresses;
    for (int i = 0; i < 16; ++i) {
        data.push_back(std::make_unique<int>(i));
        addresses.push_back(data.back().get());
    }
    Algorithms::for_each(data.begin(), data.end(), [](std::unique_ptr<int>& value) { *value *= 2; });
    for (size_t i = 0; i < data.size(); ++i) {
        REQUIRE(data[i].get() == addresses[i]);
        REQUIRE(*data[i] == static_cast<int>(i * 2));
    }
}

TEST_CASE("ForEach: randomized subranges", "[for_each][stress]") {
    std::mt19937 rng(0xF012);
    for (size_t trial = 0; trial < 4096; ++trial) {
        std::vector<int> data(rng() % 1025);
        for (auto& value : data)
            value = static_cast<int>(rng() % 2001) - 1000;
        auto expected = data;
        size_t first = rng() % (data.size() + 1);
        size_t last = first + rng() % (data.size() - first + 1);
        size_t calls{};
        std::for_each(expected.begin() + first, expected.begin() + last, [](int& value) { value = value * 3 + 7; });
        Algorithms::for_each(data.begin() + first, data.begin() + last, [&](int& value) {
            value = value * 3 + 7;
            ++calls;
        });
        REQUIRE(calls == last - first);
        REQUIRE(data == expected);
    }
}

TEST_CASE("ForEach: exhaustive small subranges", "[for_each][stress]") {
    for (size_t n = 0; n <= 32; ++n) {
        for (size_t first = 0; first <= n; ++first) {
            for (size_t last = first; last <= n; ++last) {
                std::vector<int> data(n, 0);
                size_t calls{};
                Algorithms::for_each(data.begin() + first, data.begin() + last, [&](int& value) {
                    value = static_cast<int>(++calls);
                });
                REQUIRE(calls == last - first);
                for (size_t i = 0; i < n; ++i)
                    REQUIRE(data[i] == (i >= first && i < last ? static_cast<int>(i - first + 1) : 0));
            }
        }
    }
}

TEST_CASE("ForEach: large sequence", "[for_each][stress]") {
    constexpr size_t n = 1u << 20;
    std::vector<uint64_t> data(n);
    std::iota(data.begin(), data.end(), uint64_t{0});
    size_t calls{};
    Algorithms::for_each(data.begin(), data.end(), [&](uint64_t& value) {
        value = value * 2 + 1;
        ++calls;
    });
    REQUIRE(calls == n);
    for (size_t i = 0; i < n; ++i)
        REQUIRE(data[i] == i * 2 + 1);
}
