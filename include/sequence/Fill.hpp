#pragma once

namespace QProj::Algorithms {
    template<typename Iter, typename T>
    void fill(Iter begin, Iter end, const T& value) {
        while (begin != end) {
            *begin = value;
            ++begin;
        }
    }
}