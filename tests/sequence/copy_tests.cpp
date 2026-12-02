#include <catch2/catch_test_macros.hpp>
#include <sequence/Copy.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <forward_list>
#include <iterator>
#include <list>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    namespace A = QProj::Algorithms;

    struct Record {
        int key;
        std::string text;
        bool operator==(const Record&) const = default;
    };

    struct Tracked {
        int value{};
        size_t copies{};
        size_t moves{};

        Tracked& operator=(const Tracked& other) {
            value = other.value;
            ++copies;
            return *this;
        }

        Tracked& operator=(Tracked&& other) {
            value = other.value;
            other.value = -1;
            ++moves;
            return *this;
        }
    };
}

TEST_CASE("Copy: empty and singleton ranges", "[copy]") {
    std::vector<int> input;
    std::array<int, 3> output{-1, -1, -1};
    REQUIRE(A::copy(input.begin(), input.end(), output.begin() + 1) == output.begin() + 1);
    REQUIRE((output == std::array<int, 3>{-1, -1, -1}));
    input.push_back(7);
    REQUIRE(A::copy(input.begin(), input.end(), output.begin() + 1) == output.begin() + 2);
    REQUIRE((output == std::array<int, 3>{-1, 7, -1}));
}

TEST_CASE("Copy: const input and distinct destination", "[copy]") {
    const std::vector<int> input{1, -2, 3, 3, 0};
    std::vector<int> output(input.size(), -1);
    REQUIRE(A::copy(input.begin(), input.end(), output.begin()) == output.end());
    REQUIRE(output == input);
    output[0] = 99;
    REQUIRE(input[0] == 1);
}

TEST_CASE("Copy: raw pointers and subrange boundaries", "[copy]") {
    const int input[]{91, 1, 2, 3, 92};
    int output[]{-1, -1, -1, -1, -1, -1};
    REQUIRE(A::copy(input + 1, input + 4, output + 2) == output + 5);
    REQUIRE((std::vector<int>(output, output + 6) == std::vector<int>{-1, -1, 1, 2, 3, -1}));
}

TEST_CASE("Copy: different iterator and value types", "[copy]") {
    const std::forward_list<int> input{1, -2, 3, 4};
    std::list<double> output(4);
    REQUIRE(A::copy(input.begin(), input.end(), output.begin()) == output.end());
    REQUIRE((output == std::list<double>{1.0, -2.0, 3.0, 4.0}));
    std::deque<int> deque(4);
    REQUIRE(A::copy(input.begin(), input.end(), deque.begin()) == deque.end());
    REQUIRE((deque == std::deque<int>{1, -2, 3, 4}));
}

TEST_CASE("Copy: insertion iterator", "[copy]") {
    const std::array<int, 4> input{1, 2, 3, 4};
    std::vector<int> output{99};
    auto result = A::copy(input.begin(), input.end(), std::back_inserter(output));
    *result = 100;
    REQUIRE((output == std::vector<int>{99, 1, 2, 3, 4, 100}));
}

TEST_CASE("Copy: strings and independent records", "[copy]") {
    std::vector<Record> input{{1, "alpha"}, {2, "beta"}, {3, "gamma"}};
    const auto original = input;
    std::vector<Record> output(input.size());
    REQUIRE(A::copy(input.begin(), input.end(), output.begin()) == output.end());
    REQUIRE(output == original);
    REQUIRE(input == original);
    output[0].text = "changed";
    REQUIRE(input == original);
}

TEST_CASE("Copy: exactly one copy assignment per element", "[copy]") {
    std::array<Tracked, 8> input{};
    std::array<Tracked, 10> output{};
    for (size_t i = 0; i < input.size(); ++i)
        input[i].value = static_cast<int>(i + 1);
    REQUIRE(A::copy(input.begin(), input.end(), output.begin() + 1) == output.end() - 1);
    for (size_t i = 0; i < input.size(); ++i) {
        REQUIRE(input[i].value == static_cast<int>(i + 1));
        REQUIRE(output[i + 1].value == input[i].value);
        REQUIRE(output[i + 1].copies == 1);
        REQUIRE(output[i + 1].moves == 0);
    }
    REQUIRE(output.front().copies == 0);
    REQUIRE(output.back().copies == 0);
}

TEST_CASE("Copy: exhaustive small subranges", "[copy][stress]") {
    for (size_t n = 0; n <= 32; ++n) {
        std::vector<int> input(n);
        std::iota(input.begin(), input.end(), 1);
        for (size_t first = 0; first <= n; ++first) {
            for (size_t last = first; last <= n; ++last) {
                std::vector<int> actual(n + 4, -1);
                auto expected = actual;
                const auto result = A::copy(input.cbegin() + first, input.cbegin() + last, actual.begin() + 2);
                const auto reference = std::copy(input.cbegin() + first, input.cbegin() + last, expected.begin() + 2);
                REQUIRE(result - actual.begin() == reference - expected.begin());
                REQUIRE(actual == expected);
            }
        }
    }
}

TEST_CASE("Copy: randomized subranges", "[copy][stress]") {
    std::mt19937 rng(0xC0F1u);
    std::uniform_int_distribution<int> values(-10000, 10000);
    for (size_t round = 0; round < 4096; ++round) {
        const size_t n = rng() % 257;
        std::vector<int> input(n);
        for (auto& value : input)
            value = values(rng);
        const auto original = input;
        const size_t first = rng() % (n + 1);
        const size_t last = first + rng() % (n - first + 1);
        const size_t offset = rng() % 17;
        std::vector<int> actual(offset + last - first + 7, -12345);
        auto expected = actual;
        auto result = A::copy(input.begin() + first, input.begin() + last, actual.begin() + offset);
        auto reference = std::copy(input.begin() + first, input.begin() + last, expected.begin() + offset);
        REQUIRE(result - actual.begin() == reference - expected.begin());
        REQUIRE(actual == expected);
        REQUIRE(input == original);
    }
}

TEST_CASE("Copy: large sequence", "[copy][stress]") {
    std::vector<int> input(1048576);
    std::iota(input.begin(), input.end(), -524288);
    const auto original = input;
    std::vector<int> output(input.size() + 2, -1);
    REQUIRE(A::copy(input.cbegin(), input.cend(), output.begin() + 1) == output.end() - 1);
    REQUIRE(std::equal(input.begin(), input.end(), output.begin() + 1));
    REQUIRE(input == original);
    REQUIRE(output.front() == -1);
    REQUIRE(output.back() == -1);
}
