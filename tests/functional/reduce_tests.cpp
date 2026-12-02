#include <catch2/catch_test_macros.hpp>
#include <functional/Reduce.hpp>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <forward_list>
#include <limits>
#include <list>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {
    namespace Algorithms = QProj::Algorithms;

    struct Record {
        int value;
    };

    struct Sum {
        int64_t operator()(int64_t acc, const int& value) const {
            return acc + value;
        }
    };

    int64_t add(int64_t acc, const int& value) {
        return acc + value;
    }
}

TEST_CASE("Reduce: empty and singleton ranges", "[reduce]") {
    std::vector<int> data;
    size_t calls{};
    auto operation = [&](int acc, const int& value) {
        ++calls;
        return acc + value;
    };
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 17) == 17);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 17, operation) == 17);
    REQUIRE(calls == 0);
    data.push_back(5);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 17) == 22);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 17, operation) == 22);
    REQUIRE(calls == 1);
}

TEST_CASE("Reduce: sum product and initial value", "[reduce]") {
    std::array<int, 4> data{1, 2, 3, 4};
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 0) == 10);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 10) == 20);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 1, [](int acc, const int& value) { return acc * value; }) == 24);
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 2, [](int acc, const int& value) { return acc * value; }) == 48);
    REQUIRE((data == std::array<int, 4>{1, 2, 3, 4}));
}

TEST_CASE("Reduce: strictly left-to-right evaluation", "[reduce]") {
    const std::vector<int> data{8, 3, 2, 4};
    std::vector<int> visited;
    std::vector<int> accumulators;
    auto result = Algorithms::reduce(data.begin(), data.end(), 20, [&](int acc, const int& value) {
        visited.push_back(value);
        accumulators.push_back(acc);
        return acc - value;
    });
    REQUIRE(result == 3);
    REQUIRE(visited == data);
    REQUIRE((accumulators == std::vector<int>{20, 12, 9, 7}));
    REQUIRE(Algorithms::reduce(data.begin(), data.end(), 0, [](int acc, const int& value) { return acc * 10 + value; }) == 8324);
}

TEST_CASE("Reduce: subranges and different accumulator types", "[reduce]") {
    const std::array<int, 5> data{99, 1, 2, 3, 88};
    REQUIRE(Algorithms::reduce(data.begin() + 1, data.end() - 1, int64_t{10}) == 16);
    REQUIRE(Algorithms::reduce(data.begin() + 1, data.end() - 1, int64_t{10}, add) == 16);
    REQUIRE(Algorithms::reduce(data.begin() + 1, data.end() - 1, int64_t{10}, Sum{}) == 16);
    REQUIRE(Algorithms::reduce(data.begin() + 1, data.end() - 1, 0.5) == 6.5);
    const int maximum = std::numeric_limits<int>::max();
    const int values[]{maximum, maximum, maximum};
    REQUIRE(Algorithms::reduce(values, values + 3, int64_t{0}) == int64_t{maximum} * 3);
}

TEST_CASE("Reduce: forward and non-contiguous const iterators", "[reduce]") {
    const std::forward_list<int> forward{1, 2, 3};
    const std::list<int> list{1, 2, 3};
    const std::deque<int> deque{1, 2, 3};
    REQUIRE(Algorithms::reduce(forward.begin(), forward.end(), 0) == 6);
    REQUIRE(Algorithms::reduce(list.begin(), list.end(), 0) == 6);
    REQUIRE(Algorithms::reduce(deque.begin(), deque.end(), 0) == 6);
    REQUIRE(Algorithms::reduce(forward.begin(), forward.end(), int64_t{0}, add) == 6);
    REQUIRE(Algorithms::reduce(list.begin(), list.end(), int64_t{0}, add) == 6);
    REQUIRE(Algorithms::reduce(deque.begin(), deque.end(), int64_t{0}, add) == 6);
}

TEST_CASE("Reduce: strings and custom input records", "[reduce]") {
    const std::vector<std::string> words{"one", "", "two", "three"};
    REQUIRE(Algorithms::reduce(words.begin(), words.end(), std::string{"start:"}) == "start:onetwothree");
    REQUIRE(Algorithms::reduce(words.begin(), words.end(), std::string{"start"}, [](std::string acc, const std::string& value) {
        return acc + "/" + value;
    }) == "start/one//two/three");
    const std::vector<Record> records{{7}, {-2}, {9}};
    REQUIRE(Algorithms::reduce(records.begin(), records.end(), 0, [](int acc, const Record& value) { return acc + value.value; }) == 14);
}

TEST_CASE("Reduce: move-only accumulator and input objects", "[reduce]") {
    std::vector<std::unique_ptr<int>> data;
    std::vector<int*> addresses;
    for (int i = 1; i <= 16; ++i) {
        data.push_back(std::make_unique<int>(i));
        addresses.push_back(data.back().get());
    }
    auto initial = std::make_unique<int>(5);
    auto original = initial.get();
    auto result = Algorithms::reduce(data.cbegin(), data.cend(), std::move(initial), [](std::unique_ptr<int> acc, const std::unique_ptr<int>& value) {
        *acc += *value;
        return acc;
    });
    REQUIRE(initial == nullptr);
    REQUIRE(result.get() == original);
    REQUIRE(*result == 141);
    for (size_t i = 0; i < data.size(); ++i) {
        REQUIRE(data[i].get() == addresses[i]);
        REQUIRE(*data[i] == static_cast<int>(i + 1));
    }
}

TEST_CASE("Reduce: exhaustive small sequences", "[reduce][stress]") {
    size_t combinations = 1;
    for (size_t n = 0; n <= 8; ++n) {
        for (size_t pattern = 0; pattern < combinations; ++pattern) {
            std::vector<int> data(n);
            auto code = pattern;
            for (auto& value : data) {
                value = static_cast<int>(code % 3) - 1;
                code /= 3;
            }
            auto expected = std::accumulate(data.begin(), data.end(), int64_t{7});
            REQUIRE(Algorithms::reduce(data.begin(), data.end(), int64_t{7}) == expected);
            REQUIRE(Algorithms::reduce(data.begin(), data.end(), int64_t{7}, add) == expected);
            auto fold = [](int64_t acc, const int& value) { return acc * 3 + value; };
            REQUIRE(Algorithms::reduce(data.begin(), data.end(), int64_t{2}, fold) == std::accumulate(data.begin(), data.end(), int64_t{2}, fold));
        }
        combinations *= 3;
    }
}

TEST_CASE("Reduce: randomized subranges", "[reduce][stress]") {
    std::mt19937 rng(0xB012);
    for (size_t trial = 0; trial < 4096; ++trial) {
        std::vector<int> data(rng() % 1025);
        for (auto& value : data)
            value = static_cast<int>(rng() % 2001) - 1000;
        auto original = data;
        size_t first = rng() % (data.size() + 1);
        size_t last = first + rng() % (data.size() - first + 1);
        int64_t initial = static_cast<int>(rng() % 2001) - 1000;
        auto expected = std::accumulate(data.begin() + first, data.begin() + last, initial);
        REQUIRE(Algorithms::reduce(data.begin() + first, data.begin() + last, initial) == expected);
        size_t calls{};
        auto operation = [](uint64_t acc, const int& value) { return acc * 31 + static_cast<uint64_t>(value); };
        auto hash = Algorithms::reduce(data.begin() + first, data.begin() + last, uint64_t{17}, [&](uint64_t acc, const int& value) {
            ++calls;
            return operation(acc, value);
        });
        REQUIRE(hash == std::accumulate(data.begin() + first, data.begin() + last, uint64_t{17}, operation));
        REQUIRE(calls == last - first);
        REQUIRE(data == original);
    }
}

TEST_CASE("Reduce: large sequence and exact call count", "[reduce][stress]") {
    constexpr size_t n = 1u << 20;
    std::vector<uint64_t> data(n);
    std::iota(data.begin(), data.end(), uint64_t{1});
    const uint64_t expected = uint64_t{n} * (n + 1) / 2;
    REQUIRE(Algorithms::reduce(data.cbegin(), data.cend(), uint64_t{0}) == expected);
    size_t calls{};
    auto result = Algorithms::reduce(data.cbegin(), data.cend(), uint64_t{0}, [&](uint64_t acc, const uint64_t& value) {
        ++calls;
        return acc + value;
    });
    REQUIRE(result == expected);
    REQUIRE(calls == n);
    for (size_t i = 0; i < n; ++i)
        REQUIRE(data[i] == i + 1);
}
