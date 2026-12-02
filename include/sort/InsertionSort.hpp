#pragma once
#include <functional>
#include <iterator>
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter>
    void insertion_sort(
        Iter begin,
        Iter end
    ) {
        if (begin == end)
            return;

        auto start = begin;

        for (++start; start != end; ++start) {
            auto prev = start;
            --prev;

            if (!(*start < *prev))
                continue;

            auto value = std::move(*start);
            auto pos = start;

            while (pos != begin) {
                prev = pos;
                --prev;

                if (!(value < *prev))
                    break;

                *pos = std::move(*prev);
                --pos;
            }

            *pos = std::move(value);
        }
    }

    template<typename Iter>
    void insertion_sort(
        Iter begin,
        Iter end,
        const std::function<int(const std::iter_value_t<Iter>&, const std::iter_value_t<Iter>&)>& compare
    ) {
        if (begin == end)
            return;

        auto start = begin;

        for (++start; start != end; ++start) {
            auto prev = start;
            --prev;

            if (compare(*start, *prev) >= 0)
                continue;

            auto value = std::move(*start);
            auto pos = start;

            while (pos != begin) {
                prev = pos;
                --prev;

                if (compare(value, *prev) >= 0)
                    break;

                *pos = std::move(*prev);
                --pos;
            }

            *pos = std::move(value);
        }
    }
}