#include <catch2/catch_test_macros.hpp>
#include <sequence/Rotate.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

TEST_CASE("Rotate: empty and single element", "[rotate]") {
    std::vector<int> empty;
    QProj::Algorithms::rotate(empty.begin(), empty.begin(), empty.end());
    REQUIRE(empty.empty());

    std::array<int, 1> single{42};
    QProj::Algorithms::rotate(single.begin(), single.begin(), single.end());
    REQUIRE(single[0] == 42);
    QProj::Algorithms::rotate(single.begin(), single.end(), single.end());
    REQUIRE(single[0] == 42);
}

TEST_CASE("Rotate: zero and full rotation", "[rotate]") {
    std::vector<int> values{1, 2, 3, 4, 5};
    const auto expected = values;
    QProj::Algorithms::rotate(values.begin(), values.begin(), values.end());
    REQUIRE(values == expected);
    QProj::Algorithms::rotate(values.begin(), values.end(), values.end());
    REQUIRE(values == expected);
}

TEST_CASE("Rotate: unequal and equal groups", "[rotate]") {
    std::array<int, 5> left{1, 2, 3, 4, 5};
    std::array<int, 5> right = left;
    std::array<int, 6> equal{1, 2, 3, 4, 5, 6};
    QProj::Algorithms::rotate(left.begin(), left.begin() + 2, left.end());
    QProj::Algorithms::rotate(right.begin(), right.begin() + 3, right.end());
    QProj::Algorithms::rotate(equal.begin(), equal.begin() + 3, equal.end());
    REQUIRE((left == std::array<int, 5>{3, 4, 5, 1, 2}));
    REQUIRE((right == std::array<int, 5>{4, 5, 1, 2, 3}));
    REQUIRE((equal == std::array<int, 6>{4, 5, 6, 1, 2, 3}));
}

TEST_CASE("Rotate: subrange and duplicates", "[rotate]") {
    std::vector<int> values{99, 1, 2, 1, 3, 2, 88};
    QProj::Algorithms::rotate(values.begin() + 1, values.begin() + 3, values.end() - 1);
    REQUIRE((values == std::vector<int>{99, 1, 3, 2, 1, 2, 88}));
    QProj::Algorithms::rotate(values.begin() + 1, values.begin() + 4, values.end() - 1);
    REQUIRE((values == std::vector<int>{99, 1, 2, 1, 3, 2, 88}));
}

TEST_CASE("Rotate: pointers, deque and strings", "[rotate]") {
    int values[]{1, 2, 3, 4, 5};
    QProj::Algorithms::rotate(values, values + 1, values + 5);
    REQUIRE((std::vector<int>(values, values + 5) == std::vector<int>{2, 3, 4, 5, 1}));
    std::deque<std::string> strings{"a", "bb", "ccc", "dddd"};
    QProj::Algorithms::rotate(strings.begin(), strings.end() - 1, strings.end());
    REQUIRE((strings == std::deque<std::string>{"dddd", "a", "bb", "ccc"}));
}

TEST_CASE("Rotate: move-only elements retain identity", "[rotate]") {
    std::vector<std::unique_ptr<int>> values;
    std::vector<int*> addresses;
    for (int i = 0; i < 17; ++i) {
        values.push_back(std::make_unique<int>(i));
        addresses.push_back(values.back().get());
    }
    QProj::Algorithms::rotate(values.begin(), values.begin() + 5, values.end());
    for (size_t i = 0; i < values.size(); ++i) {
        const auto source = (i + 5) % values.size();
        REQUIRE(values[i].get() == addresses[source]);
        REQUIRE(*values[i] == static_cast<int>(source));
    }
}

TEST_CASE("Rotate: exhaustive small subranges and pivots", "[rotate][stress]") {
    for (int n = 0; n <= 32; ++n) {
        std::vector<int> original(n);
        std::iota(original.begin(), original.end(), 0);
        for (int first = 0; first <= n; ++first) {
            for (int last = first; last <= n; ++last) {
                for (int middle = first; middle <= last; ++middle) {
                    auto values = original;
                    auto expected = original;
                    std::rotate(expected.begin() + first, expected.begin() + middle, expected.begin() + last);
                    QProj::Algorithms::rotate(values.begin() + first, values.begin() + middle, values.begin() + last);
                    REQUIRE(values == expected);
                    QProj::Algorithms::rotate(values.begin() + first, values.begin() + first + (last - middle), values.begin() + last);
                    REQUIRE(values == original);
                }
            }
        }
    }
}

TEST_CASE("Rotate: randomized subranges", "[rotate][stress]") {
    std::mt19937 rng(0x5EED5678);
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
        std::uniform_int_distribution<int> pivots(first, last);
        const auto middle = pivots(rng);
        auto expected = values;
        std::rotate(expected.begin() + first, expected.begin() + middle, expected.begin() + last);
        QProj::Algorithms::rotate(values.begin() + first, values.begin() + middle, values.begin() + last);
        REQUIRE(values == expected);
    }
}

TEST_CASE("Rotate: large sequence and inverse rotation", "[rotate][stress]") {
    constexpr size_t n = 1u << 20;
    constexpr size_t shift = 349525;
    std::vector<size_t> values(n);
    std::iota(values.begin(), values.end(), size_t{0});
    QProj::Algorithms::rotate(values.begin(), values.begin() + shift, values.end());
    for (size_t i = 0; i < n; ++i)
        REQUIRE(values[i] == (i + shift) % n);
    QProj::Algorithms::rotate(values.begin(), values.begin() + (n - shift), values.end());
    for (size_t i = 0; i < n; ++i)
        REQUIRE(values[i] == i);
}
