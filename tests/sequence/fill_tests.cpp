#include <catch2/catch_test_macros.hpp>
#include <sequence/Fill.hpp>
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
        size_t assignments{};

        Tracked& operator=(int other) {
            value = other;
            ++assignments;
            return *this;
        }
    };
}

TEST_CASE("Fill: empty and singleton ranges", "[fill]") {
    std::vector<int> empty;
    A::fill(empty.begin(), empty.end(), 7);
    REQUIRE(empty.empty());
    std::array<int, 1> data{0};
    A::fill(data.begin(), data.end(), -7);
    REQUIRE(data[0] == -7);
}

TEST_CASE("Fill: complete range and repeated filling", "[fill]") {
    std::vector<int> data{1, 2, 3, 4, 5};
    A::fill(data.begin(), data.end(), 0);
    REQUIRE((data == std::vector<int>{0, 0, 0, 0, 0}));
    A::fill(data.begin(), data.end(), -5);
    REQUIRE((data == std::vector<int>{-5, -5, -5, -5, -5}));
}

TEST_CASE("Fill: raw pointers and subrange boundaries", "[fill]") {
    int data[]{1, 2, 3, 4, 5, 6};
    A::fill(data + 1, data + 5, 42);
    REQUIRE((std::vector<int>(data, data + 6) == std::vector<int>{1, 42, 42, 42, 42, 6}));
    A::fill(data + 3, data + 3, -1);
    REQUIRE(data[3] == 42);
}

TEST_CASE("Fill: forward and bidirectional iterators", "[fill]") {
    std::forward_list<int> forward{1, 2, 3, 4};
    A::fill(forward.begin(), forward.end(), 9);
    REQUIRE((forward == std::forward_list<int>{9, 9, 9, 9}));
    std::list<int> list{1, 2, 3, 4};
    A::fill(std::next(list.begin()), std::prev(list.end()), -1);
    REQUIRE((list == std::list<int>{1, -1, -1, 4}));
    std::deque<int> deque(4097, 0);
    A::fill(deque.begin(), deque.end(), 13);
    REQUIRE(std::all_of(deque.begin(), deque.end(), [](int value) { return value == 13; }));
}

TEST_CASE("Fill: strings records and convertible values", "[fill]") {
    std::vector<std::string> strings(4, "old");
    A::fill(strings.begin(), strings.end(), "new");
    REQUIRE(strings == std::vector<std::string>(4, "new"));
    const Record value{7, "record"};
    std::vector<Record> records(8, Record{0, ""});
    A::fill(records.begin(), records.end(), value);
    REQUIRE(records == std::vector<Record>(8, value));
    std::array<double, 3> numbers{};
    A::fill(numbers.begin(), numbers.end(), 9);
    REQUIRE((numbers == std::array<double, 3>{9.0, 9.0, 9.0}));
}

TEST_CASE("Fill: exactly one assignment per selected object", "[fill]") {
    std::array<Tracked, 10> data{};
    A::fill(data.begin() + 2, data.end() - 2, 42);
    for (size_t i = 0; i < data.size(); ++i) {
        const bool selected = i >= 2 && i < 8;
        REQUIRE(data[i].value == (selected ? 42 : 0));
        REQUIRE(data[i].assignments == (selected ? 1u : 0u));
    }
    A::fill(data.begin(), data.end(), -1);
    for (size_t i = 0; i < data.size(); ++i) {
        REQUIRE(data[i].value == -1);
        REQUIRE(data[i].assignments == (i >= 2 && i < 8 ? 2u : 1u));
    }
}

TEST_CASE("Fill: exhaustive small subranges", "[fill][stress]") {
    for (size_t n = 0; n <= 32; ++n) {
        std::vector<int> original(n);
        std::iota(original.begin(), original.end(), 1);
        for (size_t first = 0; first <= n; ++first) {
            for (size_t last = first; last <= n; ++last) {
                auto actual = original;
                auto expected = original;
                A::fill(actual.begin() + first, actual.begin() + last, -7);
                std::fill(expected.begin() + first, expected.begin() + last, -7);
                REQUIRE(actual == expected);
            }
        }
    }
}

TEST_CASE("Fill: randomized subranges", "[fill][stress]") {
    std::mt19937 rng(0xF111u);
    std::uniform_int_distribution<int> values(-10000, 10000);
    for (size_t round = 0; round < 4096; ++round) {
        const size_t n = rng() % 257;
        std::vector<int> actual(n);
        for (auto& value : actual)
            value = values(rng);
        auto expected = actual;
        const size_t first = rng() % (n + 1);
        const size_t last = first + rng() % (n - first + 1);
        const int value = values(rng);
        A::fill(actual.begin() + first, actual.begin() + last, value);
        std::fill(expected.begin() + first, expected.begin() + last, value);
        REQUIRE(actual == expected);
    }
}

TEST_CASE("Fill: large sequence", "[fill][stress]") {
    std::vector<int> data(1048576, -1);
    A::fill(data.begin(), data.end(), 42);
    REQUIRE(std::all_of(data.begin(), data.end(), [](int value) { return value == 42; }));
    A::fill(data.begin() + 1, data.end() - 1, -42);
    REQUIRE(data.front() == 42);
    REQUIRE(data.back() == 42);
    REQUIRE(std::all_of(data.begin() + 1, data.end() - 1, [](int value) { return value == -42; }));
}
