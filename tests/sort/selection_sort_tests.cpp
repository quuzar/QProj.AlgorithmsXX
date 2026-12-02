#include <catch2/catch_test_macros.hpp>
#include <sort/SelectionSort.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <forward_list>
#include <functional>
#include <limits>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {
    using QProj::Algorithms::selection_sort;

    int ascending(const int& a, const int& b) {
        return a < b ? -17 : a > b ? 29 : 0;
    }

    int descending(const int& a, const int& b) {
        return ascending(b, a);
    }

    void check_range(const std::vector<int>& source, size_t first, size_t last) {
        auto expected = source;
        auto actual = source;
        std::sort(expected.begin() + first, expected.begin() + last);
        selection_sort(actual.begin() + first, actual.begin() + last);
        REQUIRE(actual == expected);

        actual = source;
        selection_sort(actual.begin() + first, actual.begin() + last, ascending);
        REQUIRE(actual == expected);

        actual = source;
        expected = source;
        std::sort(expected.begin() + first, expected.begin() + last, std::greater<int>{});
        selection_sort(actual.begin() + first, actual.begin() + last, descending);
        REQUIRE(actual == expected);
    }

    struct Record {
        int key;
        int id;
    };

    struct MoveOnly {
        int key;
        std::unique_ptr<int> identity;

        explicit MoveOnly(int value, int id) {
            key = value;
            identity = std::make_unique<int>(id);
        }

        MoveOnly(const MoveOnly&) = delete;
        MoveOnly& operator=(const MoveOnly&) = delete;
        MoveOnly(MoveOnly&&) noexcept = default;
        MoveOnly& operator=(MoveOnly&&) noexcept = default;

        bool operator<(const MoveOnly& other) const {
            return key < other.key;
        }
    };
}

TEST_CASE("SelectionSort: empty and singleton ranges", "[selection_sort]") {
    std::vector<int> empty;
    check_range(empty, 0, 0);
    check_range({42}, 0, 1);
    check_range({42}, 0, 0);
    check_range({42}, 1, 1);
    size_t calls{};
    std::array<int, 1> value{42};
    auto compare = [&](const int& a, const int& b) {
        ++calls;
        return ascending(a, b);
    };
    selection_sort(value.begin(), value.begin(), compare);
    selection_sort(value.begin(), value.end(), compare);
    REQUIRE(calls == 0);
    REQUIRE(value.front() == 42);
}

TEST_CASE("SelectionSort: ordered reversed mixed and duplicate values", "[selection_sort]") {
    const std::vector<std::vector<int>> cases{
        {1, 2}, {2, 1}, {1, 1}, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1},
        {4, -1, 8, 0, -9, 4, 3}, {7, 7, 7, 7, 7}, {1, 0, 1, 0, 1, 0},
        {2, 2, -1, -1, 3, 0, 3, 2}, {3, 1, 4, 1, 5, 9, 2, 6},
        {std::numeric_limits<int>::max(), 0, std::numeric_limits<int>::min(), -1, 1}
    };
    for (const auto& values : cases)
        check_range(values, 0, values.size());
}

TEST_CASE("SelectionSort: subrange boundaries", "[selection_sort]") {
    const std::vector<int> values{100, -100, 7, 1, 9, 0, -2, 8, 100, -100};
    for (size_t first = 0; first <= values.size(); ++first)
        for (size_t last = first; last <= values.size(); ++last)
            check_range(values, first, last);
}

TEST_CASE("SelectionSort: raw pointers and supported container iterators", "[selection_sort]") {
    int values[]{7, 1, 6, 2, 5, 3, 4};
    const std::array<int, 7> expected{1, 2, 3, 4, 5, 6, 7};
    selection_sort(values, values + 7);
    REQUIRE(std::equal(values, values + 7, expected.begin()));
    selection_sort(values, values + 7, descending);
    REQUIRE(std::equal(values, values + 7, expected.rbegin()));

    std::deque<int> deque(2049);
    std::iota(deque.rbegin(), deque.rend(), 0);
    selection_sort(deque.begin(), deque.end());
    REQUIRE(std::is_sorted(deque.begin(), deque.end()));
    selection_sort(deque.begin(), deque.end(), descending);
    REQUIRE(std::is_sorted(deque.begin(), deque.end(), std::greater<int>{}));

    std::forward_list<int> linked{7, 1, 6, 2, 5, 3, 4};
    selection_sort(linked.begin(), linked.end());
    REQUIRE(std::equal(linked.begin(), linked.end(), expected.begin()));
    selection_sort(linked.begin(), linked.end(), descending);
    REQUIRE(std::equal(linked.begin(), linked.end(), expected.rbegin()));
}

TEST_CASE("SelectionSort: strings and floating point values", "[selection_sort]") {
    std::vector<std::string> strings{"z", "", "abc", "ab", "abc", "x", "a"};
    auto expected = strings;
    std::sort(expected.begin(), expected.end());
    selection_sort(strings.begin(), strings.end());
    REQUIRE(strings == expected);
    std::reverse(expected.begin(), expected.end());
    selection_sort(strings.begin(), strings.end(), [](const std::string& a, const std::string& b) {
        return a > b ? -11 : a < b ? 23 : 0;
    });
    REQUIRE(strings == expected);

    std::vector<double> numbers{1.5, -0.5, 0.0, -1.5, 1.5, -0.0, 100.0, -100.0};
    auto sorted = numbers;
    std::sort(sorted.begin(), sorted.end());
    selection_sort(numbers.begin(), numbers.end());
    REQUIRE(numbers == sorted);
    std::reverse(sorted.begin(), sorted.end());
    selection_sort(numbers.begin(), numbers.end(), [](const double& a, const double& b) {
        return a > b ? -1 : a < b ? 1 : 0;
    });
    REQUIRE(numbers == sorted);
}

TEST_CASE("SelectionSort: custom records and capturing comparators", "[selection_sort]") {
    const std::vector<Record> source{{2, 0}, {1, 1}, {2, 2}, {-3, 3}, {1, 4}, {0, 5}, {2, 6}};
    for (bool reverse : {false, true}) {
        auto values = source;
        size_t calls{};
        selection_sort(values.begin(), values.end(), [&](const Record& a, const Record& b) {
            ++calls;
            return reverse ? descending(a.key, b.key) : ascending(a.key, b.key);
        });
        REQUIRE(calls > 0);
        REQUIRE(std::is_sorted(values.begin(), values.end(), [reverse](const Record& a, const Record& b) {
            return reverse ? a.key > b.key : a.key < b.key;
        }));
        std::vector<int> ids;
        for (const auto& value : values) {
            REQUIRE(value.id >= 0);
            REQUIRE(static_cast<size_t>(value.id) < source.size());
            REQUIRE(value.key == source[value.id].key);
            ids.push_back(value.id);
        }
        std::sort(ids.begin(), ids.end());
        const std::vector<int> expected{0, 1, 2, 3, 4, 5, 6};
        REQUIRE(ids == expected);
    }
}

TEST_CASE("SelectionSort: move-only objects retain identity", "[selection_sort]") {
    for (bool custom : {false, true}) {
        std::vector<MoveOnly> values;
        std::vector<const int*> addresses;
        for (int i = 0; i < 257; ++i) {
            values.emplace_back((i * 17) % 13 - 6, i);
            addresses.push_back(values.back().identity.get());
        }
        if (custom)
            selection_sort(values.begin(), values.end(), [](const MoveOnly& a, const MoveOnly& b) {
                return descending(a.key, b.key);
            });
        else
            selection_sort(values.begin(), values.end());

        REQUIRE(std::is_sorted(values.begin(), values.end(), [custom](const MoveOnly& a, const MoveOnly& b) {
            return custom ? a.key > b.key : a.key < b.key;
        }));
        std::vector<int> ids;
        for (const auto& value : values) {
            REQUIRE(value.identity != nullptr);
            auto id = *value.identity;
            REQUIRE(id >= 0);
            REQUIRE(static_cast<size_t>(id) < addresses.size());
            REQUIRE(value.identity.get() == addresses[id]);
            REQUIRE(value.key == (id * 17) % 13 - 6);
            ids.push_back(id);
        }
        std::sort(ids.begin(), ids.end());
        for (size_t i = 0; i < ids.size(); ++i)
            REQUIRE(ids[i] == static_cast<int>(i));
    }
}

TEST_CASE("SelectionSort: exhaustive ternary sequences", "[selection_sort][stress]") {
    size_t combinations = 1;
    for (size_t size = 0; size <= 8; ++size) {
        for (size_t pattern = 0; pattern < combinations; ++pattern) {
            std::vector<int> values(size);
            auto code = pattern;
            for (auto& value : values) {
                value = static_cast<int>(code % 3) - 1;
                code /= 3;
            }
            check_range(values, 0, size);
        }
        combinations *= 3;
    }
}

TEST_CASE("SelectionSort: exhaustive permutations", "[selection_sort][stress]") {
    std::vector<int> values{0, 1, 2, 3, 4, 5, 6};
    do {
        check_range(values, 0, values.size());
    } while (std::next_permutation(values.begin(), values.end()));
}

TEST_CASE("SelectionSort: randomized ranges and subranges", "[selection_sort][stress]") {
    std::mt19937 random(0xA1701234u);
    for (size_t trial = 0; trial < 4096; ++trial) {
        size_t size = random() % 129;
        std::vector<int> values(size);
        for (auto& value : values)
            value = static_cast<int>(random() % (trial % 2 ? 17 : 65537)) - 8;
        if (trial % 3 == 0) {
            check_range(values, 0, size);
        } else {
            size_t first = random() % (size + 1);
            size_t last = first + random() % (size - first + 1);
            check_range(values, first, last);
        }
    }
}

TEST_CASE("SelectionSort: large structured and random sequences", "[selection_sort][stress]") {
    constexpr size_t size = 2048;
    std::vector<int> values(size);
    std::mt19937 random(0x5837A2u);
    std::iota(values.begin(), values.end(), 0);
    check_range(values, 0, size);
    std::reverse(values.begin(), values.end());
    check_range(values, 0, size);
    std::fill(values.begin(), values.end(), 5);
    check_range(values, 0, size);
    for (size_t i = 0; i < size; ++i)
        values[i] = static_cast<int>(std::min(i, size - 1 - i));
    check_range(values, 0, size);
    for (auto& value : values)
        value = static_cast<int>(random() % 17);
    check_range(values, 0, size);
    for (auto& value : values)
        value = static_cast<int>(random() % 1000001) - 500000;
    check_range(values, 0, size);
}

TEST_CASE("SelectionSort: exact comparison count", "[selection_sort]") {
    std::mt19937 random(123u);
    for (size_t size = 0; size <= 128; ++size) {
        std::vector<int> values(size);
        for (auto& value : values)
            value = static_cast<int>(random() % 17);
        size_t calls{};
        selection_sort(values.begin(), values.end(), [&](const int& a, const int& b) {
            ++calls;
            return ascending(a, b);
        });
        REQUIRE(calls == (size == 0 ? 0 : size * (size - 1) / 2));
        REQUIRE(std::is_sorted(values.begin(), values.end()));
    }
}
