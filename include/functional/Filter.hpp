#pragma once
#include <functional>
#include <iterator>

namespace QProj::Algorithms {
    template<typename Iter, typename DestIter>
    DestIter filter(
        Iter begin,
        Iter end,
        DestIter dest,
        const std::function<bool(const std::iter_value_t<Iter>&)>& predicate
    ) {
        while (begin != end) {
            if (predicate(*begin)) {
                *dest = *begin;
                ++dest;
            }

            ++begin;
        }

        return dest;
    }
}