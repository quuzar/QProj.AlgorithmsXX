#pragma once
#include <functional>
#include <iterator>

namespace QProj::Algorithms {
    template<typename Iter>
    void for_each(
        Iter begin,
        Iter end,
        const std::function<void(std::iter_value_t<Iter>&)>& action
    ) {
        while (begin != end) {
            action(*begin);
            ++begin;
        }
    }
}