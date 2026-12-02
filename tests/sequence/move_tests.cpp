#include <catch2/catch_test_macros.hpp>
#include <sequence/Move.hpp>
#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <forward_list>
#include <iterator>
#include <list>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

namespace {
    namespace A = QProj::Algorithms;

    struct Tracked {
        int value{};
        size_t moves{};

        Tracked() = default;
        Tracked(const Tracked&) = delete;
        Tracked& operator=(const Tracked&) = delete;

        Tracked& operator=(Tracked&& other) noexcept {
            value = other.value;
            other.value = -1;
            ++moves;
            return *this;
        }
    };
}

TEST_CASE("Move: empty and singleton ranges", "[move]") {
    std::vector<std::unique_ptr<int>> input;
    std::array<std::unique_ptr<int>, 3> output{};
    REQUIRE(A::move(input.begin(), input.end(), output.begin() + 1) == output.begin() + 1);
    REQUIRE(output[1] == nullptr);
    input.push_back(std::make_unique<int>(42));
    auto ptr = input[0].get();
    REQUIRE(A::move(input.begin(), input.end(), output.begin() + 1) == output.begin() + 2);
    REQUIRE(input[0] == nullptr);
    REQUIRE(output[1].get() == ptr);
    REQUIRE(*output[1] == 42);
    REQUIRE(output.front() == nullptr);
    REQUIRE(output.back() == nullptr);
}

TEST_CASE("Move: raw pointers and scalar values", "[move]") {
    int input[]{1, 2, 3, 4, 5};
    long output[]{-1, -1, -1, -1, -1, -1};
    REQUIRE(A::move(input + 1, input + 4, output + 2) == output + 5);
    REQUIRE((std::vector<long>(output, output + 6) == std::vector<long>{-1, -1, 2, 3, 4, -1}));
    REQUIRE((std::vector<int>(input, input + 5) == std::vector<int>{1, 2, 3, 4, 5}));
}

TEST_CASE("Move: ownership and identity across a complete range", "[move]") {
    std::vector<std::unique_ptr<int>> input(64);
    std::vector<std::unique_ptr<int>> output(64);
    std::vector<int*> addresses;
    for (size_t i = 0; i < input.size(); ++i) {
        input[i] = std::make_unique<int>(static_cast<int>(i));
        output[i] = std::make_unique<int>(-1);
        addresses.push_back(input[i].get());
    }
    REQUIRE(A::move(input.begin(), input.end(), output.begin()) == output.end());
    for (size_t i = 0; i < input.size(); ++i) {
        REQUIRE(input[i] == nullptr);
        REQUIRE(output[i].get() == addresses[i]);
        REQUIRE(*output[i] == static_cast<int>(i));
    }
    REQUIRE(A::move(output.begin(), output.end(), input.begin()) == input.end());
    for (size_t i = 0; i < input.size(); ++i) {
        REQUIRE(output[i] == nullptr);
        REQUIRE(input[i].get() == addresses[i]);
    }
}

TEST_CASE("Move: move-only objects and exact assignment counts", "[move]") {
    std::array<Tracked, 8> input{};
    std::array<Tracked, 10> output{};
    for (size_t i = 0; i < input.size(); ++i)
        input[i].value = static_cast<int>(i + 10);
    REQUIRE(A::move(input.begin() + 1, input.end() - 1, output.begin() + 2) == output.begin() + 8);
    for (size_t i = 0; i < input.size(); ++i) {
        const bool selected = i >= 1 && i < 7;
        REQUIRE(input[i].value == (selected ? -1 : static_cast<int>(i + 10)));
        REQUIRE(input[i].moves == 0);
    }
    for (size_t i = 0; i < output.size(); ++i) {
        const bool selected = i >= 2 && i < 8;
        REQUIRE(output[i].value == (selected ? static_cast<int>(i + 9) : 0));
        REQUIRE(output[i].moves == (selected ? 1u : 0u));
    }
}

TEST_CASE("Move: forward and bidirectional iterators", "[move]") {
    std::forward_list<std::unique_ptr<int>> input;
    for (int i = 4; i >= 1; --i)
        input.push_front(std::make_unique<int>(i));
    std::list<std::unique_ptr<int>> output(4);
    REQUIRE(A::move(input.begin(), input.end(), output.begin()) == output.end());
    int expected = 1;
    for (const auto& ptr : output) {
        REQUIRE(ptr != nullptr);
        REQUIRE(*ptr == expected++);
    }
    REQUIRE(std::all_of(input.begin(), input.end(), [](const auto& ptr) { return ptr == nullptr; }));
}

TEST_CASE("Move: insertion iterator and move-only values", "[move]") {
    std::deque<std::unique_ptr<int>> input;
    input.push_back(std::make_unique<int>(7));
    input.push_back(std::make_unique<int>(9));
    auto first = input.front().get();
    auto second = input.back().get();
    std::vector<std::unique_ptr<int>> output;
    auto result = A::move(input.begin(), input.end(), std::back_inserter(output));
    *result = std::make_unique<int>(11);
    REQUIRE(output.size() == 3);
    REQUIRE(output[0].get() == first);
    REQUIRE(output[1].get() == second);
    REQUIRE(*output[2] == 11);
    REQUIRE(input.front() == nullptr);
    REQUIRE(input.back() == nullptr);
}

TEST_CASE("Move: strings and reusable moved-from objects", "[move]") {
    std::vector<std::string> input{"short", std::string(1024, 'x'), ""};
    const auto original = input;
    std::vector<std::string> output(input.size(), "old");
    REQUIRE(A::move(input.begin(), input.end(), output.begin()) == output.end());
    REQUIRE(output == original);
    for (auto& value : input)
        value = "reused";
    REQUIRE(input == std::vector<std::string>(3, "reused"));
    REQUIRE(output == original);
}

TEST_CASE("Move: exhaustive small ownership subranges", "[move][stress]") {
    for (size_t n = 0; n <= 24; ++n) {
        for (size_t first = 0; first <= n; ++first) {
            for (size_t last = first; last <= n; ++last) {
                std::vector<std::unique_ptr<int>> input(n);
                std::vector<std::unique_ptr<int>> output(n + 2);
                std::vector<int*> addresses(n);
                for (size_t i = 0; i < n; ++i) {
                    input[i] = std::make_unique<int>(static_cast<int>(i));
                    addresses[i] = input[i].get();
                }
                REQUIRE(A::move(input.begin() + first, input.begin() + last, output.begin() + 1) == output.begin() + 1 + (last - first));
                for (size_t i = 0; i < n; ++i) {
                    if (i >= first && i < last) {
                        REQUIRE(input[i] == nullptr);
                        REQUIRE(output[i - first + 1].get() == addresses[i]);
                    } else {
                        REQUIRE(input[i].get() == addresses[i]);
                    }
                }
                REQUIRE(output.front() == nullptr);
                REQUIRE(std::all_of(output.begin() + 1 + (last - first), output.end(), [](const auto& ptr) { return ptr == nullptr; }));
            }
        }
    }
}

TEST_CASE("Move: randomized string subranges", "[move][stress]") {
    std::mt19937 rng(0xB0AEu);
    for (size_t round = 0; round < 4096; ++round) {
        const size_t n = rng() % 129;
        std::vector<std::string> input(n);
        for (auto& value : input)
            value.assign(rng() % 100, static_cast<char>('a' + rng() % 26));
        const auto original = input;
        auto reference_input = input;
        const size_t first = rng() % (n + 1);
        const size_t last = first + rng() % (n - first + 1);
        const size_t offset = rng() % 9;
        std::vector<std::string> actual(offset + last - first + 3, "sentinel");
        auto expected = actual;
        const auto result = A::move(input.begin() + first, input.begin() + last, actual.begin() + offset);
        const auto reference = std::move(reference_input.begin() + first, reference_input.begin() + last, expected.begin() + offset);
        REQUIRE(result - actual.begin() == reference - expected.begin());
        REQUIRE(actual == expected);
        REQUIRE(std::equal(input.begin(), input.begin() + first, original.begin()));
        REQUIRE(std::equal(input.begin() + last, input.end(), original.begin() + last));
    }
}

TEST_CASE("Move: large sequence and ownership stress", "[move][stress]") {
    std::vector<int> input(1048576);
    std::iota(input.begin(), input.end(), -524288);
    std::vector<int> output(input.size());
    REQUIRE(A::move(input.begin(), input.end(), output.begin()) == output.end());
    REQUIRE(output == input);
    std::vector<std::unique_ptr<int>> owners(65536);
    std::vector<std::unique_ptr<int>> dest(owners.size());
    std::vector<int*> addresses;
    for (size_t i = 0; i < owners.size(); ++i) {
        owners[i] = std::make_unique<int>(static_cast<int>(i));
        addresses.push_back(owners[i].get());
    }
    for (size_t round = 0; round < 4; ++round) {
        REQUIRE(A::move(owners.begin(), owners.end(), dest.begin()) == dest.end());
        for (size_t i = 0; i < owners.size(); ++i) {
            REQUIRE(owners[i] == nullptr);
            REQUIRE(dest[i].get() == addresses[i]);
            REQUIRE(*dest[i] == static_cast<int>(i));
        }
        REQUIRE(A::move(dest.begin(), dest.end(), owners.begin()) == owners.end());
        REQUIRE(std::all_of(dest.begin(), dest.end(), [](const auto& ptr) { return ptr == nullptr; }));
    }
}
