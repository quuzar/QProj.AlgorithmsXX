#include <catch2/catch_test_macros.hpp>
#include <search/LinearSearch.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <forward_list>
#include <functional>
#include <iterator>
#include <list>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    using QProj::Algorithms::linear_search;

    struct LinearRecord {
        int key;
        int payload;
    };
}

TEST_CASE("LinearSearch handles empty and singleton ranges", "[linear_search]") {
    int data[]{42};
    auto compare = [](const int& a, const int& b) { return a == b; };

    REQUIRE(linear_search(data, data, 42) == data);
    REQUIRE(linear_search(data, data, 42, compare) == data);
    REQUIRE(linear_search(data, data + 1, 42) == data);
    REQUIRE(linear_search(data, data + 1, 0) == data + 1);
    REQUIRE(linear_search(data, data + 1, 42, compare) == data);
    REQUIRE(linear_search(data, data + 1, 0, compare) == data + 1);
}

TEST_CASE("LinearSearch finds first middle and last elements", "[linear_search]") {
    int data[]{8, -4, 17, 0, 3};
    auto compare = [](const int& a, const int& b) { return a == b; };

    for (size_t i = 0; i < std::size(data); ++i) {
        REQUIRE(linear_search(data, data + std::size(data), data[i]) == data + i);
        REQUIRE(linear_search(data, data + std::size(data), data[i], compare) == data + i);
    }

    REQUIRE(linear_search(data, data + std::size(data), 99) == data + std::size(data));
    REQUIRE(linear_search(data, data + std::size(data), 99, compare) == data + std::size(data));
}

TEST_CASE("LinearSearch returns the first matching duplicate", "[linear_search]") {
    std::array data{7, 3, 5, 3, 3, 9};
    auto compare = [](const int& a, const int& b) { return a == b; };

    REQUIRE(linear_search(data.begin(), data.end(), 3) == data.begin() + 1);
    REQUIRE(linear_search(data.begin(), data.end(), 3, compare) == data.begin() + 1);
    REQUIRE(linear_search(data.begin() + 2, data.end(), 3) == data.begin() + 3);
    REQUIRE(linear_search(data.begin() + 2, data.end(), 3, compare) == data.begin() + 3);
}

TEST_CASE("LinearSearch respects subrange boundaries", "[linear_search]") {
    const std::array data{7, 1, 2, 3, 7};
    auto compare = [](const int& a, const int& b) { return a == b; };
    auto begin = data.begin() + 1;
    auto end = data.end() - 1;

    REQUIRE(linear_search(begin, end, 7) == end);
    REQUIRE(linear_search(begin, end, 7, compare) == end);
    REQUIRE(linear_search(begin, end, 3) == end - 1);
    REQUIRE(linear_search(begin, end, 3, compare) == end - 1);
}

TEST_CASE("LinearSearch supports non-contiguous and forward iterators", "[linear_search]") {
    const std::list<int> list{5, 4, 3, 2, 1};
    const std::forward_list<int> forward{5, 4, 3, 2, 1};
    const std::deque<int> deque{5, 4, 3, 2, 1};
    auto compare = [](const int& a, const int& b) { return a == b; };

    auto verify = [&](const auto& data) {
        for (int value = 0; value <= 6; ++value) {
            auto expected = std::find(data.begin(), data.end(), value);
            REQUIRE(linear_search(data.begin(), data.end(), value) == expected);
            REQUIRE(linear_search(data.begin(), data.end(), value, compare) == expected);
        }
    };

    verify(list);
    verify(forward);
    verify(deque);
}

TEST_CASE("LinearSearch supports strings and const iterators", "[linear_search]") {
    const std::vector<std::string> data{"alpha", "beta", "gamma", "beta"};
    auto compare = [](const std::string& a, const std::string& b) { return a == b; };

    REQUIRE(linear_search(data.cbegin(), data.cend(), std::string("beta")) == data.cbegin() + 1);
    REQUIRE(linear_search(data.cbegin(), data.cend(), std::string("beta"), compare) == data.cbegin() + 1);
    REQUIRE(linear_search(data.cbegin(), data.cend(), std::string("delta")) == data.cend());
}

TEST_CASE("LinearSearch supports custom comparison without equality operators", "[linear_search]") {
    const std::array data{LinearRecord{10, 1}, LinearRecord{20, 2}, LinearRecord{20, 3}};
    auto compare = [](const LinearRecord& a, const LinearRecord& b) { return a.key == b.key; };

    REQUIRE(linear_search(data.begin(), data.end(), LinearRecord{20, 99}, compare) == data.begin() + 1);
    REQUIRE(linear_search(data.begin(), data.end(), LinearRecord{30, 99}, compare) == data.end());
}

TEST_CASE("LinearSearch accepts capturing lambdas and function objects", "[linear_search]") {
    const std::array data{10, 20, 30, 40};
    int offset = 5;
    auto compare = [offset](const int& a, const int& b) { return a == b + offset; };
    std::function<bool(const int&, const int&)> function = compare;

    REQUIRE(linear_search(data.begin(), data.end(), 25, compare) == data.begin() + 2);
    REQUIRE(linear_search(data.begin(), data.end(), 25, function) == data.begin() + 2);
    REQUIRE(linear_search(data.begin(), data.end(), 26, compare) == data.end());
}

TEST_CASE("LinearSearch stops comparing after the first match", "[linear_search]") {
    const std::array data{1, 2, 3, 4, 3, 5};
    size_t calls = 0;
    auto compare = [&](const int& a, const int& b) {
        ++calls;
        return a == b;
    };

    REQUIRE(linear_search(data.begin(), data.begin(), 3, compare) == data.begin());
    REQUIRE(calls == 0);
    REQUIRE(linear_search(data.begin(), data.end(), 3, compare) == data.begin() + 2);
    REQUIRE(calls == 3);
    calls = 0;
    REQUIRE(linear_search(data.begin(), data.end(), 99, compare) == data.end());
    REQUIRE(calls == data.size());
}

TEST_CASE("LinearSearch exhaustive small ranges", "[linear_search][stress]") {
    auto compare = [](const int& a, const int& b) { return a == b; };

    for (size_t mask = 0; mask < 6561; ++mask) {
        std::array<int, 8> data{};
        auto state = mask;
        for (auto& value : data) {
            value = static_cast<int>(state % 3) - 1;
            state /= 3;
        }

        for (int value = -2; value <= 2; ++value) {
            auto expected = std::find(data.begin(), data.end(), value);
            REQUIRE(linear_search(data.begin(), data.end(), value) == expected);
            REQUIRE(linear_search(data.begin(), data.end(), value, compare) == expected);
        }
    }
}

TEST_CASE("LinearSearch random sequences and subranges match std::find", "[linear_search][stress]") {
    std::mt19937 rng(0x31415926u);
    std::uniform_int_distribution<int> lengths(0, 2048);
    std::uniform_int_distribution<int> values(-4096, 4096);
    auto compare = [](const int& a, const int& b) { return a == b; };

    for (size_t trial = 0; trial < 4096; ++trial) {
        std::vector<int> data(static_cast<size_t>(lengths(rng)));
        for (auto& element : data)
            element = values(rng);

        const auto original = data;
        std::uniform_int_distribution<size_t> positions(0, data.size());
        auto a = positions(rng);
        auto b = positions(rng);
        if (a > b)
            std::swap(a, b);

        auto begin = data.begin() + static_cast<std::ptrdiff_t>(a);
        auto end = data.begin() + static_cast<std::ptrdiff_t>(b);

        for (size_t query = 0; query < 8; ++query) {
            auto value = a != b && query % 2 == 0 ? data[std::uniform_int_distribution<size_t>(a, b - 1)(rng)] : values(rng);
            auto expected = std::find(begin, end, value);
            REQUIRE(linear_search(begin, end, value) == expected);
            REQUIRE(linear_search(begin, end, value, compare) == expected);
        }

        REQUIRE(data == original);
    }
}

TEST_CASE("LinearSearch large range and exact comparison counts", "[linear_search][stress]") {
    std::vector<int> data(1u << 20);
    std::iota(data.begin(), data.end(), 0);
    const auto original = data;
    size_t calls = 0;
    auto compare = [&](const int& a, const int& b) {
        ++calls;
        return a == b;
    };

    const std::array<size_t, 6> positions{0, 1, 63, 65535, data.size() / 2, data.size() - 1};
    for (auto pos : positions) {
        calls = 0;
        auto expected = data.begin() + static_cast<std::ptrdiff_t>(pos);
        auto value = static_cast<int>(pos);
        REQUIRE(linear_search(data.begin(), data.end(), value) == expected);
        REQUIRE(linear_search(data.begin(), data.end(), value, compare) == expected);
        REQUIRE(calls == pos + 1);
    }

    calls = 0;
    REQUIRE(linear_search(data.begin(), data.end(), -1) == data.end());
    REQUIRE(linear_search(data.begin(), data.end(), -1, compare) == data.end());
    REQUIRE(calls == data.size());
    REQUIRE(data == original);
}
