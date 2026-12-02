#pragma once
#include <functional>
#include <iterator>
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter>
    Iter partition(
        Iter begin,
        Iter end,
        const std::function<bool(const std::iter_value_t<Iter>&)> predicate
    ) {
        if (begin == end)
            return end;

        auto start = begin;
        auto last = --end;

        while (start != last) {
            if (predicate(*start))
                ++start;
            else {
                std::swap(*start, *last);
                --last;
            }
        }

        return predicate(*start) ? ++start : start;
    }
}