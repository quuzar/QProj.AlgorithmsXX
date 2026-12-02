#pragma once
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter, typename DestIter>
    DestIter move(Iter begin, Iter end, DestIter dest) {
        while (begin != end) {
            *dest = std::move(*begin);

            ++begin;
            ++dest;
        }

        return dest;
    }
}