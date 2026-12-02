#pragma once
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

namespace QProj::Algorithms {
    template<typename Iter>
    void merge_sort(
        Iter begin,
        Iter end
    ) {
        if (end - begin <= 1)
            return;

        std::vector<std::iter_value_t<Iter>> buffer;
        buffer.reserve(end - begin);

        auto sort = [&](auto&& self, Iter first, Iter last) -> void {
            if (last - first <= 1)
                return;

            auto middle = first + (last - first) / 2;

            self(self, first, middle);
            self(self, middle, last);

            buffer.clear();

            auto left = first;
            auto right = middle;

            while (left != middle && right != last) {
                if (*right < *left) {
                    buffer.emplace_back(std::move(*right));
                    ++right;
                } else {
                    buffer.emplace_back(std::move(*left));
                    ++left;
                }
            }

            while (left != middle) {
                buffer.emplace_back(std::move(*left));
                ++left;
            }

            while (right != last) {
                buffer.emplace_back(std::move(*right));
                ++right;
            }

            for (auto& value : buffer) {
                *first = std::move(value);
                ++first;
            }
        };

        sort(sort, begin, end);
    }

    template<typename Iter>
    void merge_sort(
        Iter begin,
        Iter end,
        const std::function<int(const std::iter_value_t<Iter>&, const std::iter_value_t<Iter>&)>& compare
    ) {
        if (end - begin <= 1)
            return;

        std::vector<std::iter_value_t<Iter>> buffer;
        buffer.reserve(end - begin);

        auto sort = [&](auto&& self, Iter first, Iter last) -> void {
            if (last - first <= 1)
                return;

            auto middle = first + (last - first) / 2;

            self(self, first, middle);
            self(self, middle, last);

            buffer.clear();

            auto left = first;
            auto right = middle;

            while (left != middle && right != last) {
                if (compare(*right, *left) < 0) {
                    buffer.emplace_back(std::move(*right));
                    ++right;
                } else {
                    buffer.emplace_back(std::move(*left));
                    ++left;
                }
            }

            while (left != middle) {
                buffer.emplace_back(std::move(*left));
                ++left;
            }

            while (right != last) {
                buffer.emplace_back(std::move(*right));
                ++right;
            }

            for (auto& value : buffer) {
                *first = std::move(value);
                ++first;
            }
        };

        sort(sort, begin, end);
    }
}