#pragma once
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter>
    void reverse(Iter begin, Iter end) {
        auto count = (end - begin) / 2;

        if (count == 0)
            return;

        Iter start = begin;
        Iter last = --end;

        while (count != 0) {
            std::swap(*start, *last);

            ++start;
            --last;
            --count;
        }
    }
}