#pragma once

namespace QProj::Algorithms {
    template<typename Iter, typename DestIter>
    DestIter copy(Iter begin, Iter end, DestIter dest) {
        while (begin != end) {
            *dest = *begin;

            ++begin;
            ++dest;
        }

        return dest;
    }
}