#pragma once
#include "Reverse.hpp"

namespace QProj::Algorithms {
    template<typename Iter>
    void rotate(Iter begin, Iter middle, Iter end) {
        if (begin == middle || middle == end)
            return;

        Algorithms::reverse(begin, middle);
        Algorithms::reverse(middle, end);
        Algorithms::reverse(begin, end);
    }
}