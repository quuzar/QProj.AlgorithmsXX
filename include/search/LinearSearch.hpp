#pragma once
#include <functional>
#include <type_traits>

namespace QProj::Algorithms {
    template<typename Iter, typename T>
    Iter linear_search(
        Iter begin,
        Iter end,
        const T &value
    ) {
        while (begin != end) {
            if ((*begin) == value)
                return begin;
            ++begin;
        }

        return end;
    }

    template<typename Iter, typename T>
    Iter linear_search(
        Iter begin,
        Iter end,
        const T& value,
        const std::type_identity_t<std::function<bool(const T&, const T&)>> compare
    ) {
        while (begin != end) {
            if (compare(*begin, value))
                return begin;
            ++begin;
        }

        return end;
    }
}
