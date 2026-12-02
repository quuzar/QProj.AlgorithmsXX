#include <catch2/catch_test_macros.hpp>
#include <functional/Map.hpp>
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
    using QProj::Algorithms::map;

    struct Record {
        int key;
        std::string text;
    };

    int square(const int& value) {
        return value * value;
    }
}

TEST_CASE("Map: empty and singleton ranges", "[map]") {
    std::vector<int> input;
    std::array<int, 3> output{-1, -1, -1};
    size_t calls{};
    auto transform = [&](int& value) {
        ++calls;
        return value * 2;
    };
    REQUIRE(map(input.begin(), input.end(), output.begin() + 1, transform) == output.begin() + 1);
    REQUIRE(calls == 0);
    REQUIRE((output == std::array<int, 3>{-1, -1, -1}));
    input.push_back(5);
    REQUIRE(map(input.begin(), input.end(), output.begin() + 1, transform) == output.begin() + 2);
    REQUIRE(calls == 1);
    REQUIRE((output == std::array<int, 3>{-1, 10, -1}));
}

TEST_CASE("Map: type conversion and returned iterator", "[map]") {
    std::vector<int> input{-3, 0, 2, 7};
    const auto original = input;
    std::vector<double> output(input.size());
    auto result = map(input.begin(), input.end(), output.begin(), [](const int& value) { return value * 0.5; });
    REQUIRE(result == output.end());
    REQUIRE((output == std::vector<double>{-1.5, 0.0, 1.0, 3.5}));
    REQUIRE(input == original);
    std::vector<std::string> strings(input.size());
    REQUIRE(map(input.begin(), input.end(), strings.begin(), [](int& value) { return std::to_string(value); }) == strings.end());
    REQUIRE((strings == std::vector<std::string>{"-3", "0", "2", "7"}));
}

TEST_CASE("Map: input and output subrange boundaries", "[map]") {
    std::array<int, 6> input{9, 1, 2, 3, 4, 8};
    std::array<int, 8> output{-1, -1, -1, -1, -1, -1, -1, -1};
    auto result = map(input.begin() + 1, input.end() - 1, output.begin() + 2, square);
    REQUIRE(result == output.begin() + 6);
    REQUIRE((output == std::array<int, 8>{-1, -1, 1, 4, 9, 16, -1, -1}));
    REQUIRE((input == std::array<int, 6>{9, 1, 2, 3, 4, 8}));
}

TEST_CASE("Map: in-place transformation", "[map]") {
    std::vector<int> data{1, 2, 3, 4, 5};
    auto result = map(data.begin() + 1, data.end() - 1, data.begin() + 1, [](int& value) { return value * 10; });
    REQUIRE(result == data.end() - 1);
    REQUIRE((data == std::vector<int>{1, 20, 30, 40, 5}));
}

TEST_CASE("Map: mutable input and ordered invocations", "[map]") {
    std::vector<int> input{3, 1, 3, -1};
    std::vector<int> output(input.size());
    size_t calls{};
    auto result = map(input.begin(), input.end(), output.begin(), [&](int& value) {
        REQUIRE(calls < input.size());
        REQUIRE(&value == &input[calls]);
        ++calls;
        value += 10;
        return value * 2;
    });
    REQUIRE(result == output.end());
    REQUIRE(calls == input.size());
    REQUIRE((input == std::vector<int>{13, 11, 13, 9}));
    REQUIRE((output == std::vector<int>{26, 22, 26, 18}));
}

TEST_CASE("Map: raw pointers and non-contiguous iterators", "[map]") {
    int input[]{1, 2, 3, 4};
    int output[4]{};
    REQUIRE(map(input, input + 4, output, square) == output + 4);
    REQUIRE((std::vector<int>(output, output + 4) == std::vector<int>{1, 4, 9, 16}));
    std::forward_list<int> forward{1, 2, 3, 4};
    std::list<int> list(4);
    std::deque<int> deque(4);
    REQUIRE(map(forward.begin(), forward.end(), list.begin(), square) == list.end());
    REQUIRE(map(list.begin(), list.end(), deque.begin(), [](int& value) { return value + 1; }) == deque.end());
    REQUIRE((std::vector<int>(deque.begin(), deque.end()) == std::vector<int>{2, 5, 10, 17}));
}

TEST_CASE("Map: custom records and move-only results", "[map]") {
    std::vector<Record> input{{1, "one"}, {2, "two"}, {3, "three"}};
    std::vector<std::string> output(input.size());
    REQUIRE(map(input.begin(), input.end(), output.begin(), [](const Record& value) { return value.text; }) == output.end());
    REQUIRE((output == std::vector<std::string>{"one", "two", "three"}));
    std::vector<std::unique_ptr<int>> pointers(input.size());
    REQUIRE(map(input.begin(), input.end(), pointers.begin(), [](Record& value) { return std::make_unique<int>(value.key); }) == pointers.end());
    for (size_t i = 0; i < pointers.size(); ++i) {
        REQUIRE(pointers[i] != nullptr);
        REQUIRE(*pointers[i] == input[i].key);
    }
    std::vector<std::unique_ptr<int>> moved(pointers.size());
    std::vector<int*> addresses;
    for (auto& ptr : pointers)
        addresses.push_back(ptr.get());
    REQUIRE(map(pointers.begin(), pointers.end(), moved.begin(), [](std::unique_ptr<int>& value) { return std::move(value); }) == moved.end());
    for (size_t i = 0; i < moved.size(); ++i) {
        REQUIRE(pointers[i] == nullptr);
        REQUIRE(moved[i].get() == addresses[i]);
    }
}

TEST_CASE("Map: exhaustive small subranges", "[map][stress]") {
    for (size_t n = 0; n <= 32; ++n) {
        std::vector<int> input(n);
        std::iota(input.begin(), input.end(), 0);
        for (size_t first = 0; first <= n; ++first) {
            for (size_t last = first; last <= n; ++last) {
                std::vector<int> output(n + 4, -1);
                auto expected = output;
                std::transform(input.begin() + first, input.begin() + last, expected.begin() + 2, square);
                REQUIRE(map(input.begin() + first, input.begin() + last, output.begin() + 2, square) == output.begin() + 2 + (last - first));
                REQUIRE(output == expected);
            }
        }
    }
}

TEST_CASE("Map: randomized ranges and output offsets", "[map][stress]") {
    std::mt19937 rng(0xA012);
    for (size_t trial = 0; trial < 4096; ++trial) {
        std::vector<int> input(rng() % 1025);
        for (auto& value : input)
            value = static_cast<int>(rng() % 2001) - 1000;
        auto original = input;
        size_t first = rng() % (input.size() + 1);
        size_t last = first + rng() % (input.size() - first + 1);
        size_t offset = rng() % 17;
        std::vector<int64_t> output(offset + last - first + 8, -1);
        auto expected = output;
        auto transform = [](const int& value) { return int64_t{value} * value + 17; };
        std::transform(input.begin() + first, input.begin() + last, expected.begin() + offset, transform);
        size_t calls{};
        auto result = map(input.begin() + first, input.begin() + last, output.begin() + offset, [&](int& value) {
            ++calls;
            return transform(value);
        });
        REQUIRE(result == output.begin() + offset + (last - first));
        REQUIRE(calls == last - first);
        REQUIRE(output == expected);
        REQUIRE(input == original);
    }
}

TEST_CASE("Map: large sequence", "[map][stress]") {
    constexpr size_t n = 1u << 20;
    std::vector<uint32_t> input(n);
    std::vector<uint64_t> output(n);
    std::iota(input.begin(), input.end(), uint32_t{0});
    size_t calls{};
    REQUIRE(map(input.begin(), input.end(), output.begin(), [&](const uint32_t& value) {
        ++calls;
        return uint64_t{value} * value;
    }) == output.end());
    REQUIRE(calls == n);
    for (size_t i = 0; i < n; ++i) {
        REQUIRE(input[i] == i);
        REQUIRE(output[i] == uint64_t{i} * i);
    }
}
