#pragma once
#include <functional>
#include <iterator>

namespace QProj::Algorithms {
    template<typename Iter, typename OutIter>
    OutIter map(
        Iter begin,
        Iter end,
        OutIter output,
        const std::function<std::iter_value_t<OutIter>(std::iter_value_t<Iter>&)>& transform
    ) {
        while (begin != end) {
            *output = transform(*begin);

            ++begin;
            ++output;
        }

        return output;
    }
}