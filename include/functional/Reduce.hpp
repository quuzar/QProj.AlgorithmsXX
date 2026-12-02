#pragma once
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>

namespace QProj::Algorithms {
    template<typename Iter, typename T>
    T reduce(
        Iter begin,
        Iter end,
        T initial
    ) {
        while (begin != end) {
            initial = std::move(initial) + *begin;
            ++begin;
        }

        return initial;
    }

    template<typename Iter, typename T>
    T reduce(
        Iter begin,
        Iter end,
        T initial,
        const std::type_identity_t<std::function<T(T, const std::iter_value_t<Iter>&)>>& operation
    ) {
        while (begin != end) {
            initial = operation(std::move(initial), *begin);
            ++begin;
        }

        return initial;
    }
}