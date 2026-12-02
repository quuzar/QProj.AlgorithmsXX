#include <catch2/catch_test_macros.hpp>
#include <search/BinarySearch.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace {
    int ascending_compare(const int& a, const int& b) {
        return (a > b) - (a < b);
    }

    struct BinaryRecord {
        int key;
        int payload;
    };

    template<typename Iter>
    void check_binary_result(Iter begin, Iter end, Iter result, int value, bool expected) {
        REQUIRE((result == end) == !expected);
        if (expected) {
            REQUIRE(result >= begin);
            REQUIRE(result < end);
            REQUIRE(*result == value);
        }
    }
}

TEST_CASE("BinarySearch handles empty and singleton ranges", "[binary_search]") {
    int data[]{42};

    REQUIRE(QProj::Algorithms::binary_search(data, data, 42) == data);
    REQUIRE(QProj::Algorithms::binary_search(data, data, 42, ascending_compare) == data);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 42) == data);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 41) == data + 1);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 43) == data + 1);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 42, ascending_compare) == data);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 41, ascending_compare) == data + 1);
    REQUIRE(QProj::Algorithms::binary_search(data, data + 1, 43, ascending_compare) == data + 1);
}

TEST_CASE("BinarySearch finds every element in odd and even ranges", "[binary_search]") {
    const std::array data{-10, -5, 0, 3, 7, 11, 18, 30};

    for (size_t size = 1; size <= data.size(); ++size) {
        auto end = data.begin() + static_cast<std::ptrdiff_t>(size);
        for (size_t i = 0; i < size; ++i) {
            REQUIRE(QProj::Algorithms::binary_search(data.begin(), end, data[i]) == data.begin() + i);
            REQUIRE(QProj::Algorithms::binary_search(data.begin(), end, data[i], ascending_compare) == data.begin() + i);
        }
    }
}

TEST_CASE("BinarySearch returns the original end for absent values", "[binary_search]") {
    const std::array data{-8, -4, 0, 4, 8};
    const std::array absent{-100, -7, -3, 1, 5, 100};

    for (auto value : absent) {
        REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), value) == data.end());
        REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), value, ascending_compare) == data.end());
    }
}

TEST_CASE("BinarySearch accepts any matching duplicate", "[binary_search]") {
    const std::array data{1, 1, 2, 2, 2, 3, 3, 3};
    for (int value = 0; value <= 4; ++value) {
        bool expected = std::binary_search(data.begin(), data.end(), value);
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value), value, expected);
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value, ascending_compare), value, expected);
    }

    const std::array identical{9, 9, 9, 9, 9};
    check_binary_result(identical.begin(), identical.end(), QProj::Algorithms::binary_search(identical.begin(), identical.end(), 9), 9, true);
    check_binary_result(identical.begin(), identical.end(), QProj::Algorithms::binary_search(identical.begin(), identical.end(), 9, ascending_compare), 9, true);
}

TEST_CASE("BinarySearch respects subrange boundaries", "[binary_search]") {
    const std::array data{0, 1, 2, 3, 4, 5};
    auto begin = data.begin() + 1;
    auto end = data.end() - 1;

    for (auto value : {0, 5}) {
        REQUIRE(QProj::Algorithms::binary_search(begin, end, value) == end);
        REQUIRE(QProj::Algorithms::binary_search(begin, end, value, ascending_compare) == end);
    }

    REQUIRE(QProj::Algorithms::binary_search(begin, end, 1) == begin);
    REQUIRE(QProj::Algorithms::binary_search(begin, end, 4, ascending_compare) == end - 1);
}

TEST_CASE("BinarySearch supports descending order and arbitrary comparison magnitudes", "[binary_search]") {
    const std::array data{90, 50, 20, 20, 7, 0, -4};
    auto compare = [](const int& a, const int& b) {
        if (a > b)
            return -19;
        if (a < b)
            return 37;
        return 0;
    };

    for (int value = -5; value <= 91; ++value) {
        auto expected = std::find(data.begin(), data.end(), value) != data.end();
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value, compare), value, expected);
    }
}

TEST_CASE("BinarySearch supports custom types without comparison operators", "[binary_search]") {
    const std::array data{BinaryRecord{1, 10}, BinaryRecord{3, 20}, BinaryRecord{5, 30}};
    auto compare = [](const BinaryRecord& a, const BinaryRecord& b) {
        return (a.key > b.key) - (a.key < b.key);
    };

    REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), BinaryRecord{3, 99}, compare) == data.begin() + 1);
    REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), BinaryRecord{4, 99}, compare) == data.end());
}

TEST_CASE("BinarySearch supports strings and non-contiguous random access iterators", "[binary_search]") {
    const std::deque<int> data{-5, 0, 5, 10};
    for (int value = -6; value <= 11; ++value) {
        bool expected = std::binary_search(data.begin(), data.end(), value);
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value), value, expected);
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value, ascending_compare), value, expected);
    }

    const std::vector<std::string> words{"alpha", "beta", "gamma", "omega"};
    auto compare = [](const std::string& a, const std::string& b) { return a.compare(b); };
    REQUIRE(QProj::Algorithms::binary_search(words.cbegin(), words.cend(), std::string("gamma")) == words.cbegin() + 2);
    REQUIRE(QProj::Algorithms::binary_search(words.cbegin(), words.cend(), std::string("gamma"), compare) == words.cbegin() + 2);
    REQUIRE(QProj::Algorithms::binary_search(words.cbegin(), words.cend(), std::string("delta")) == words.cend());
}

TEST_CASE("BinarySearch handles integer limits and ordered floating point values", "[binary_search]") {
    const std::array data{std::numeric_limits<int>::min(), -1, 0, 1, std::numeric_limits<int>::max()};
    for (size_t i = 0; i < data.size(); ++i) {
        REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), data[i]) == data.begin() + i);
        REQUIRE(QProj::Algorithms::binary_search(data.begin(), data.end(), data[i], ascending_compare) == data.begin() + i);
    }

    const std::array real{-std::numeric_limits<double>::infinity(), -2.5, 0.0, 1.5, std::numeric_limits<double>::infinity()};
    REQUIRE(QProj::Algorithms::binary_search(real.begin(), real.end(), -0.0) == real.begin() + 2);
    REQUIRE(QProj::Algorithms::binary_search(real.begin(), real.end(), 1.5) == real.begin() + 3);
    REQUIRE(QProj::Algorithms::binary_search(real.begin(), real.end(), 2.5) == real.end());
    REQUIRE(QProj::Algorithms::binary_search(real.begin(), real.end(), real.front()) == real.begin());
    REQUIRE(QProj::Algorithms::binary_search(real.begin(), real.end(), real.back()) == real.end() - 1);
}

TEST_CASE("BinarySearch exhaustive small sorted ranges and subranges", "[binary_search][stress]") {
    for (size_t negative = 0; negative <= 8; ++negative) {
        for (size_t zero = 0; zero <= 8 - negative; ++zero) {
            for (size_t positive = 0; positive <= 8 - negative - zero; ++positive) {
                std::vector<int> data;
                data.insert(data.end(), negative, -1);
                data.insert(data.end(), zero, 0);
                data.insert(data.end(), positive, 1);

                for (size_t a = 0; a <= data.size(); ++a) {
                    for (size_t b = a; b <= data.size(); ++b) {
                        auto begin = data.begin() + static_cast<std::ptrdiff_t>(a);
                        auto end = data.begin() + static_cast<std::ptrdiff_t>(b);
                        for (int value = -2; value <= 2; ++value) {
                            bool expected = std::binary_search(begin, end, value);
                            check_binary_result(begin, end, QProj::Algorithms::binary_search(begin, end, value), value, expected);
                            check_binary_result(begin, end, QProj::Algorithms::binary_search(begin, end, value, ascending_compare), value, expected);
                        }
                    }
                }
            }
        }
    }
}

TEST_CASE("BinarySearch random sorted subranges match std::binary_search", "[binary_search][stress]") {
    std::mt19937 rng(0x27182818u);
    std::uniform_int_distribution<int> lengths(0, 2048);
    std::uniform_int_distribution<int> values(-4096, 4096);

    for (size_t trial = 0; trial < 4096; ++trial) {
        std::vector<int> data(static_cast<size_t>(lengths(rng)));
        for (auto& element : data)
            element = values(rng);
        std::sort(data.begin(), data.end());
        const auto original = data;

        std::uniform_int_distribution<size_t> positions(0, data.size());
        auto a = positions(rng);
        auto b = positions(rng);
        if (a > b)
            std::swap(a, b);

        auto begin = data.begin() + static_cast<std::ptrdiff_t>(a);
        auto end = data.begin() + static_cast<std::ptrdiff_t>(b);

        for (size_t query = 0; query < 16; ++query) {
            auto value = a != b && query % 2 == 0 ? data[std::uniform_int_distribution<size_t>(a, b - 1)(rng)] : values(rng);
            bool expected = std::binary_search(begin, end, value);
            check_binary_result(begin, end, QProj::Algorithms::binary_search(begin, end, value), value, expected);
            check_binary_result(begin, end, QProj::Algorithms::binary_search(begin, end, value, ascending_compare), value, expected);
        }

        REQUIRE(data == original);
    }
}

TEST_CASE("BinarySearch large range and logarithmic comparison bound", "[binary_search][stress]") {
    std::vector<int> data(1u << 20);
    for (size_t i = 0; i < data.size(); ++i)
        data[i] = static_cast<int>(i * 2);
    const auto original = data;
    size_t calls = 0;
    auto compare = [&](const int& a, const int& b) {
        ++calls;
        return ascending_compare(a, b);
    };

    std::mt19937 rng(0x12345678u);
    std::uniform_int_distribution<int> values(-2, static_cast<int>(data.size() * 2 + 2));
    const auto max_calls = static_cast<size_t>(std::bit_width(data.size()));

    for (size_t query = 0; query < 65536; ++query) {
        auto value = values(rng);
        bool expected = std::binary_search(data.begin(), data.end(), value);
        calls = 0;
        auto result = QProj::Algorithms::binary_search(data.begin(), data.end(), value, compare);
        check_binary_result(data.begin(), data.end(), result, value, expected);
        REQUIRE(calls <= max_calls);
        REQUIRE(calls > 0);
        check_binary_result(data.begin(), data.end(), QProj::Algorithms::binary_search(data.begin(), data.end(), value), value, expected);
    }

    REQUIRE(data == original);
}
