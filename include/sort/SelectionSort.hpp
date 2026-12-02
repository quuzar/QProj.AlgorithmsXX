#pragma once
#include <functional>
#include <iterator>
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter>
    void selection_sort(
        Iter begin,
        Iter end
    ) {
        auto start = begin;

        while (start != end) {
            auto min = start;
            auto i = start;

            for (++i; i != end; ++i) {
                if (*i < *min)
                    min = i;
            }

            if (min != start)
                std::swap(*start, *min);

            ++start;
        }
    }

    template<typename Iter>
    void selection_sort(
        Iter begin,
        Iter end,
        const std::function<int(const std::iter_value_t<Iter>&, const std::iter_value_t<Iter>&)>& compare
    ) {
        auto start = begin;

        while (start != end) {
            auto min = start;
            auto i = start;

            for (++i; i != end; ++i) {
                if (compare(*i, *min) < 0)
                    min = i;
            }

            if (min != start)
                std::swap(*start, *min);

            ++start;
        }
    }
}