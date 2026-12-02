#include <catch2/catch_test_macros.hpp>
#include <sequence/Reverse.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    struct ReverseValue {
        int id;
    };
}

TEST_CASE("Reverse: empty and single element", "[reverse]") {
    std::vector<int> empty;
    QProj::Algorithms::reverse(empty.begin(), empty.end());
    REQUIRE(empty.empty());

    std::array<int, 1> single{42};
    QProj::Algorithms::reverse(single.begin(), single.end());
    REQUIRE(single[0] == 42);
}

TEST_CASE("Reverse: even and odd lengths", "[reverse]") {
    std::array<int, 4> even{1, 2, 3, 4};
    std::array<int, 5> odd{1, 2, 3, 4, 5};
    QProj::Algorithms::reverse(even.begin(), even.end());
    QProj::Algorithms::reverse(odd.begin(), odd.end());
    REQUIRE((even == std::array<int, 4>{4, 3, 2, 1}));
    REQUIRE((odd == std::array<int, 5>{5, 4, 3, 2, 1}));
}

TEST_CASE("Reverse: duplicates and subrange boundaries", "[reverse]") {
    std::vector<int> values{99, 2, 2, -3, 4, 2, 88};
    QProj::Algorithms::reverse(values.begin() + 1, values.end() - 1);
    REQUIRE((values == std::vector<int>{99, 2, 4, -3, 2, 2, 88}));
    QProj::Algorithms::reverse(values.begin() + 1, values.end() - 1);
    REQUIRE((values == std::vector<int>{99, 2, 2, -3, 4, 2, 88}));
    const auto expected = values;
    QProj::Algorithms::reverse(values.begin() + 3, values.begin() + 3);
    REQUIRE(values == expected);
}

TEST_CASE("Reverse: raw pointers and deque iterators", "[reverse]") {
    int values[]{1, 2, 3, 4, 5};
    QProj::Algorithms::reverse(values + 1, values + 5);
    REQUIRE((std::vector<int>(values, values + 5) == std::vector<int>{1, 5, 4, 3, 2}));

    std::deque<int> deque(4097);
    std::iota(deque.begin(), deque.end(), 0);
    auto expected = deque;
    std::reverse(expected.begin() + 7, expected.end() - 11);
    QProj::Algorithms::reverse(deque.begin() + 7, deque.end() - 11);
    REQUIRE(deque == expected);
}

TEST_CASE("Reverse: strings and objects without comparisons", "[reverse]") {
    std::vector<std::string> strings{"alpha", "beta", "gamma"};
    QProj::Algorithms::reverse(strings.begin(), strings.end());
    REQUIRE((strings == std::vector<std::string>{"gamma", "beta", "alpha"}));

    std::array<ReverseValue, 3> values{{{1}, {2}, {3}}};
    QProj::Algorithms::reverse(values.begin(), values.end());
    REQUIRE(values[0].id == 3);
    REQUIRE(values[1].id == 2);
    REQUIRE(values[2].id == 1);
}

TEST_CASE("Reverse: move-only elements retain identity", "[reverse]") {
    std::vector<std::unique_ptr<int>> values;
    std::vector<int*> addresses;
    for (int i = 0; i < 17; ++i) {
        values.push_back(std::make_unique<int>(i));
        addresses.push_back(values.back().get());
    }
    QProj::Algorithms::reverse(values.begin(), values.end());
    for (size_t i = 0; i < values.size(); ++i) {
        REQUIRE(values[i].get() == addresses[values.size() - 1 - i]);
        REQUIRE(*values[i] == static_cast<int>(values.size() - 1 - i));
    }
}

TEST_CASE("Reverse: exhaustive small subranges", "[reverse][stress]") {
    for (int n = 0; n <= 64; ++n) {
        std::vector<int> original(n);
        std::iota(original.begin(), original.end(), 0);
        for (int first = 0; first <= n; ++first) {
            for (int last = first; last <= n; ++last) {
                auto values = original;
                auto expected = original;
                std::reverse(expected.begin() + first, expected.begin() + last);
                QProj::Algorithms::reverse(values.begin() + first, values.begin() + last);
                REQUIRE(values == expected);
                QProj::Algorithms::reverse(values.begin() + first, values.begin() + last);
                REQUIRE(values == original);
            }
        }
    }
}

TEST_CASE("Reverse: randomized subranges", "[reverse][stress]") {
    std::mt19937 rng(0x5EED1234);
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
        auto expected = values;
        std::reverse(expected.begin() + first, expected.begin() + last);
        QProj::Algorithms::reverse(values.begin() + first, values.begin() + last);
        REQUIRE(values == expected);
    }
}

TEST_CASE("Reverse: large sequence", "[reverse][stress]") {
    constexpr size_t n = 1u << 20;
    std::vector<size_t> values(n);
    std::iota(values.begin(), values.end(), size_t{0});
    QProj::Algorithms::reverse(values.begin(), values.end());
    for (size_t i = 0; i < n; ++i)
        REQUIRE(values[i] == n - 1 - i);
    QProj::Algorithms::reverse(values.begin(), values.end());
    for (size_t i = 0; i < n; ++i)
        REQUIRE(values[i] == i);
}
