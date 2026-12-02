#include <catch2/catch_test_macros.hpp>
#include <sequence/Partition.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <functional>
#include <iterator>
#include <list>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    struct PartitionValue {
        int key;
        int id;
    };

    bool partition_even(const int& value) {
        return value % 2 == 0;
    }

    void check_partition(std::vector<int> values, size_t first, size_t last, const std::function<bool(const int&)>& predicate) {
        auto original = values;
        const auto begin = values.begin() + first;
        const auto end = values.begin() + last;
        const auto expected = std::count_if(begin, end, predicate);
        size_t calls{};
        const auto boundary = QProj::Algorithms::partition(begin, end, [&](const int& value) {
            ++calls;
            return predicate(value);
        });
        REQUIRE(boundary == begin + expected);
        REQUIRE(calls == last - first);
        REQUIRE(std::all_of(begin, boundary, predicate));
        REQUIRE(std::none_of(boundary, end, predicate));
        REQUIRE(std::equal(values.begin(), begin, original.begin()));
        REQUIRE(std::equal(end, values.end(), original.begin() + last));
        std::sort(begin, end);
        std::sort(original.begin() + first, original.begin() + last);
        REQUIRE(values == original);
    }
}

TEST_CASE("Partition: empty and singleton ranges", "[partition]") {
    int values[]{2, 3};
    size_t calls{};
    const auto predicate = [&](const int& value) {
        ++calls;
        return partition_even(value);
    };
    REQUIRE(QProj::Algorithms::partition(values, values, predicate) == values);
    REQUIRE(calls == 0);
    REQUIRE(QProj::Algorithms::partition(values, values + 1, predicate) == values + 1);
    REQUIRE(calls == 1);
    REQUIRE(QProj::Algorithms::partition(values + 1, values + 2, predicate) == values + 1);
    REQUIRE(calls == 2);
    REQUIRE(values[0] == 2);
    REQUIRE(values[1] == 3);
}

TEST_CASE("Partition: all true and all false", "[partition]") {
    check_partition({2, 4, 6, 8}, 0, 4, partition_even);
    check_partition({1, 3, 5, 7}, 0, 4, partition_even);
}

TEST_CASE("Partition: mixed, already partitioned and reversed groups", "[partition]") {
    check_partition({1, 4, 3, 6, 5, 8, 7, 2}, 0, 8, partition_even);
    check_partition({2, 4, 6, 1, 3, 5}, 0, 6, partition_even);
    check_partition({1, 3, 5, 2, 4, 6}, 0, 6, partition_even);
    check_partition({1, 2}, 0, 2, partition_even);
    check_partition({2, 1}, 0, 2, partition_even);
}

TEST_CASE("Partition: subranges and duplicates", "[partition]") {
    check_partition({99, 2, 2, 1, 3, 2, 1, 88}, 1, 7, partition_even);
    check_partition({99, 2, 2, 1, 3, 2, 1, 88}, 3, 3, partition_even);
    check_partition({0, -2, -3, 4, -5, 6, 0}, 1, 6, [](const int& value) { return value < 0; });
}

TEST_CASE("Partition: bidirectional and random access iterators", "[partition]") {
    std::list<int> values{1, 2, 3, 4, 5, 6, 7};
    const auto boundary = QProj::Algorithms::partition(values.begin(), values.end(), partition_even);
    REQUIRE(std::distance(values.begin(), boundary) == 3);
    REQUIRE(std::all_of(values.begin(), boundary, partition_even));
    REQUIRE(std::none_of(boundary, values.end(), partition_even));
    values.sort();
    REQUIRE((values == std::list<int>{1, 2, 3, 4, 5, 6, 7}));

    std::deque<int> deque(4097);
    std::iota(deque.begin(), deque.end(), 0);
    const auto result = QProj::Algorithms::partition(deque.begin(), deque.end(), partition_even);
    REQUIRE(std::distance(deque.begin(), result) == 2049);
    REQUIRE(std::all_of(deque.begin(), result, partition_even));
    REQUIRE(std::none_of(result, deque.end(), partition_even));
    std::sort(deque.begin(), deque.end());
    for (size_t i = 0; i < deque.size(); ++i)
        REQUIRE(deque[i] == static_cast<int>(i));
}

TEST_CASE("Partition: capturing predicates and records without comparisons", "[partition]") {
    std::array<PartitionValue, 5> values{{{3, 0}, {1, 1}, {5, 2}, {2, 3}, {3, 4}}};
    int threshold = 3;
    const auto predicate = [threshold](const PartitionValue& value) { return value.key >= threshold; };
    const auto original = values;
    const auto boundary = QProj::Algorithms::partition(values.begin(), values.end(), predicate);
    REQUIRE(boundary == values.begin() + 3);
    REQUIRE(std::all_of(values.begin(), boundary, predicate));
    REQUIRE(std::none_of(boundary, values.end(), predicate));
    std::sort(values.begin(), values.end(), [](const PartitionValue& a, const PartitionValue& b) { return a.id < b.id; });
    for (size_t i = 0; i < values.size(); ++i) {
        REQUIRE(values[i].id == original[i].id);
        REQUIRE(values[i].key == original[i].key);
    }
}

TEST_CASE("Partition: strings and move-only elements", "[partition]") {
    std::vector<std::string> strings{"a", "bbb", "cc", "dddd", "ee"};
    const auto predicate = [](const std::string& value) { return value.size() >= 2; };
    const auto boundary = QProj::Algorithms::partition(strings.begin(), strings.end(), predicate);
    REQUIRE(boundary == strings.begin() + 4);
    REQUIRE(std::all_of(strings.begin(), boundary, predicate));
    REQUIRE(std::none_of(boundary, strings.end(), predicate));
    std::sort(strings.begin(), strings.end());
    REQUIRE((strings == std::vector<std::string>{"a", "bbb", "cc", "dddd", "ee"}));

    std::vector<std::unique_ptr<int>> values;
    std::vector<int*> addresses;
    for (int i = 0; i < 17; ++i) {
        values.push_back(std::make_unique<int>(i));
        addresses.push_back(values.back().get());
    }
    const auto even = [](const std::unique_ptr<int>& value) { return *value % 2 == 0; };
    const auto result = QProj::Algorithms::partition(values.begin(), values.end(), even);
    REQUIRE(result == values.begin() + 9);
    REQUIRE(std::all_of(values.begin(), result, even));
    REQUIRE(std::none_of(result, values.end(), even));
    std::sort(values.begin(), values.end(), [](const auto& a, const auto& b) { return *a < *b; });
    for (size_t i = 0; i < values.size(); ++i) {
        REQUIRE(values[i].get() == addresses[i]);
        REQUIRE(*values[i] == static_cast<int>(i));
    }
}

TEST_CASE("Partition: exhaustive predicate patterns", "[partition][stress]") {
    for (size_t n = 0; n <= 12; ++n) {
        for (size_t mask = 0; mask < (size_t{1} << n); ++mask) {
            std::vector<int> values(n + 2);
            values.front() = -99;
            values.back() = -88;
            for (size_t i = 0; i < n; ++i)
                values[i + 1] = static_cast<int>(2 * i + ((mask >> i) & 1));
            check_partition(values, 1, n + 1, partition_even);
        }
    }
}

TEST_CASE("Partition: randomized subranges", "[partition][stress]") {
    std::mt19937 rng(0x5EED9ABC);
    std::uniform_int_distribution<int> lengths(0, 2048);
    std::uniform_int_distribution<int> elements(-1000, 1000);
    for (int trial = 0; trial < 4096; ++trial) {
        const int n = lengths(rng);
        std::vector<int> values(n);
        for (auto& value : values)
            value = elements(rng);
        std::uniform_int_distribution<int> indices(0, n);
        const auto first = indices(rng);
        std::uniform_int_distribution<int> ends(first, n);
        const auto last = ends(rng);
        const auto threshold = elements(rng);
        check_partition(values, first, last, [threshold](const int& value) { return value < threshold; });
    }
}

TEST_CASE("Partition: large sequence and repeated partitioning", "[partition][stress]") {
    constexpr size_t n = 1u << 20;
    std::vector<int> values(n);
    std::iota(values.begin(), values.end(), 0);
    std::mt19937 rng(0x5EEDDEF0);
    std::shuffle(values.begin(), values.end(), rng);
    size_t calls{};
    const auto boundary = QProj::Algorithms::partition(values.begin(), values.end(), [&](const int& value) {
        ++calls;
        return partition_even(value);
    });
    REQUIRE(boundary == values.begin() + n / 2);
    REQUIRE(calls == n);
    REQUIRE(std::all_of(values.begin(), boundary, partition_even));
    REQUIRE(std::none_of(boundary, values.end(), partition_even));

    const auto odd = [](const int& value) { return value % 2 != 0; };
    const auto reversed = QProj::Algorithms::partition(values.begin(), values.end(), odd);
    REQUIRE(reversed == values.begin() + n / 2);
    REQUIRE(std::all_of(values.begin(), reversed, odd));
    REQUIRE(std::none_of(reversed, values.end(), odd));
    std::sort(values.begin(), values.end());
    for (size_t i = 0; i < n; ++i)
        REQUIRE(values[i] == static_cast<int>(i));
}
