#pragma once
#include <functional>
#include <iterator>
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter>
    void quick_sort(
        Iter begin,
        Iter end
    ) {
        while (end - begin > 1) {
            auto pivot = end - 1;
            auto middle = begin + (end - begin) / 2;

            if (middle != pivot)
                std::swap(*middle, *pivot);

            auto lower = begin;
            auto current = begin;
            auto upper = pivot;

            while (current != upper) {
                if (*current < *pivot) {
                    if (lower != current)
                        std::swap(*lower, *current);

                    ++lower;
                    ++current;
                } else if (*pivot < *current) {
                    --upper;

                    if (current != upper)
                        std::swap(*current, *upper);
                } else {
                    ++current;
                }
            }

            if (upper != pivot)
                std::swap(*upper, *pivot);

            ++upper;

            if (lower - begin < end - upper) {
                Algorithms::quick_sort(begin, lower);
                begin = upper;
            } else {
                Algorithms::quick_sort(upper, end);
                end = lower;
            }
        }
    }

    template<typename Iter>
    void quick_sort(
        Iter begin,
        Iter end,
        const std::function<int(const std::iter_value_t<Iter>&, const std::iter_value_t<Iter>&)>& compare
    ) {
        while (end - begin > 1) {
            auto pivot = end - 1;
            auto middle = begin + (end - begin) / 2;

            if (middle != pivot)
                std::swap(*middle, *pivot);

            auto lower = begin;
            auto current = begin;
            auto upper = pivot;

            while (current != upper) {
                auto result = compare(*current, *pivot);

                if (result < 0) {
                    if (lower != current)
                        std::swap(*lower, *current);

                    ++lower;
                    ++current;
                } else if (result > 0) {
                    --upper;

                    if (current != upper)
                        std::swap(*current, *upper);
                } else {
                    ++current;
                }
            }

            if (upper != pivot)
                std::swap(*upper, *pivot);

            ++upper;

            if (lower - begin < end - upper) {
                Algorithms::quick_sort(begin, lower, compare);
                begin = upper;
            } else {
                Algorithms::quick_sort(upper, end, compare);
                end = lower;
            }
        }
    }
}