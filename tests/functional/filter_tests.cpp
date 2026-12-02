#include <catch2/catch_test_macros.hpp>
#include <functional/Filter.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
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

    bool even(const int& value) {
        return value % 2 == 0;
    }
}

TEST_CASE("Filter: empty and singleton ranges", "[filter]") {
    std::vector<int> input;
    std::array<int, 3> output{-1, -1, -1};
    size_t calls{};
    auto predicate = [&](const int& value) {
        ++calls;
        return even(value);
    };
    REQUIRE(A::filter(input.begin(), input.end(), output.begin() + 1, predicate) == output.begin() + 1);
    REQUIRE(calls == 0);
    input.push_back(3);
    REQUIRE(A::filter(input.begin(), input.end(), output.begin() + 1, predicate) == output.begin() + 1);
    REQUIRE(calls == 1);
    REQUIRE((output == std::array<int, 3>{-1, -1, -1}));
    input[0] = 4;
    REQUIRE(A::filter(input.begin(), input.end(), output.begin() + 1, predicate) == output.begin() + 2);
    REQUIRE(calls == 2);
    REQUIRE((output == std::array<int, 3>{-1, 4, -1}));
}

TEST_CASE("Filter: all true and all false", "[filter]") {
    const std::vector<int> input{1, 2, 3, 4, 5};
    std::vector<int> output(input.size(), -1);
    REQUIRE(A::filter(input.begin(), input.end(), output.begin(), [](const int&) { return false; }) == output.begin());
    REQUIRE(output == std::vector<int>(5, -1));
    REQUIRE(A::filter(input.begin(), input.end(), output.begin(), [](const int&) { return true; }) == output.end());
    REQUIRE(output == input);
}

TEST_CASE("Filter: order duplicates and negative values", "[filter]") {
    const std::vector<int> input{4, -3, 2, 4, 1, -6, 0, 2, 5};
    std::vector<int> output(input.size(), -99);
    auto result = A::filter(input.begin(), input.end(), output.begin(), even);
    REQUIRE(result == output.begin() + 6);
    REQUIRE((output == std::vector<int>{4, 2, 4, -6, 0, 2, -99, -99, -99}));
}

TEST_CASE("Filter: subrange boundaries and output offset", "[filter]") {
    const int input[]{100, 1, 2, 3, 4, 5, 200};
    int output[]{-1, -1, -1, -1, -1, -1};
    auto result = A::filter(input + 1, input + 6, output + 2, even);
    REQUIRE(result == output + 4);
    REQUIRE((std::vector<int>(output, output + 6) == std::vector<int>{-1, -1, 2, 4, -1, -1}));
}

TEST_CASE("Filter: different iterators and convertible values", "[filter]") {
    const std::forward_list<int> input{1, 2, 3, 4, 6, 7};
    std::list<long> output(5, -1);
    auto result = A::filter(input.begin(), input.end(), output.begin(), even);
    REQUIRE(std::distance(output.begin(), result) == 3);
    REQUIRE((output == std::list<long>{2, 4, 6, -1, -1}));
    std::deque<int> deque(3);
    REQUIRE(A::filter(input.begin(), input.end(), deque.begin(), even) == deque.end());
    REQUIRE((deque == std::deque<int>{2, 4, 6}));
}

TEST_CASE("Filter: insertion iterator", "[filter]") {
    const std::array<int, 5> input{1, 2, 3, 4, 5};
    std::vector<int> output{99};
    auto result = A::filter(input.begin(), input.end(), std::back_inserter(output), even);
    *result = 100;
    REQUIRE((output == std::vector<int>{99, 2, 4, 100}));
}

TEST_CASE("Filter: records strings and capturing predicates", "[filter]") {
    const std::vector<Record> input{{1, "one"}, {5, "five"}, {3, "three"}, {5, "second five"}};
    std::vector<Record> output(input.size(), Record{-1, "sentinel"});
    const int threshold = 4;
    auto result = A::filter(input.begin(), input.end(), output.begin(), [&](const Record& value) { return value.key >= threshold; });
    REQUIRE(result == output.begin() + 2);
    REQUIRE((output == std::vector<Record>{{5, "five"}, {5, "second five"}, {-1, "sentinel"}, {-1, "sentinel"}}));
    const std::vector<std::string> strings{"a", "abcd", "", "xyz"};
    std::vector<std::string> selected(2);
    REQUIRE(A::filter(strings.begin(), strings.end(), selected.begin(), [](const std::string& value) { return value.size() >= 3; }) == selected.end());
    REQUIRE((selected == std::vector<std::string>{"abcd", "xyz"}));
}

TEST_CASE("Filter: exactly one predicate invocation per element in order", "[filter]") {
    const std::vector<int> input{9, 4, 7, 2, 6, 1};
    std::vector<int> visited;
    std::vector<int> output(input.size(), -1);
    auto result = A::filter(input.begin(), input.end(), output.begin(), [&](const int& value) {
        visited.push_back(value);
        return even(value);
    });
    REQUIRE(visited == input);
    REQUIRE(result == output.begin() + 3);
    REQUIRE((output == std::vector<int>{4, 2, 6, -1, -1, -1}));
}

TEST_CASE("Filter: exhaustive small predicate patterns", "[filter][stress]") {
    for (size_t n = 0; n <= 12; ++n) {
        std::vector<int> input(n);
        std::iota(input.begin(), input.end(), 0);
        for (uint64_t mask = 0; mask < (uint64_t{1} << n); ++mask) {
            std::vector<int> actual(n + 2, -1);
            auto expected = actual;
            auto predicate = [mask](const int& value) { return ((mask >> value) & uint64_t{1}) != 0; };
            size_t calls{};
            auto result = A::filter(input.cbegin(), input.cend(), actual.begin() + 1, [&](const int& value) {
                ++calls;
                return predicate(value);
            });
            auto reference = std::copy_if(input.cbegin(), input.cend(), expected.begin() + 1, predicate);
            REQUIRE(result - actual.begin() == reference - expected.begin());
            REQUIRE(actual == expected);
            REQUIRE(calls == n);
        }
    }
}

TEST_CASE("Filter: randomized subranges", "[filter][stress]") {
    std::mt19937 rng(0xF17Eu);
    std::uniform_int_distribution<int> values(-1000, 1000);
    for (size_t round = 0; round < 4096; ++round) {
        const size_t n = rng() % 257;
        std::vector<int> input(n);
        for (auto& value : input)
            value = values(rng);
        const auto original = input;
        const size_t first = rng() % (n + 1);
        const size_t last = first + rng() % (n - first + 1);
        const size_t offset = rng() % 9;
        const int threshold = values(rng);
        auto predicate = [threshold](const int& value) { return value >= threshold; };
        std::vector<int> actual(offset + last - first + 3, -9999);
        auto expected = actual;
        auto result = A::filter(input.begin() + first, input.begin() + last, actual.begin() + offset, predicate);
        auto reference = std::copy_if(input.begin() + first, input.begin() + last, expected.begin() + offset, predicate);
        REQUIRE(result - actual.begin() == reference - expected.begin());
        REQUIRE(actual == expected);
        REQUIRE(input == original);
    }
}

TEST_CASE("Filter: large sequence and exact output capacity", "[filter][stress]") {
    std::vector<int> input(1048576);
    std::iota(input.begin(), input.end(), 0);
    std::vector<int> output(input.size() / 2);
    size_t calls{};
    auto result = A::filter(input.cbegin(), input.cend(), output.begin(), [&](const int& value) {
        ++calls;
        return even(value);
    });
    REQUIRE(result == output.end());
    REQUIRE(calls == input.size());
    for (size_t i = 0; i < output.size(); ++i)
        REQUIRE(output[i] == static_cast<int>(2 * i));
}
