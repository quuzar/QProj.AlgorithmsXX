#pragma once
#include <compare>
#include <functional>
#include <type_traits>

namespace QProj::Algorithms {
    template<typename Iter, typename T>
    Iter binary_search (
        Iter begin,
        Iter end,
        const T& value
    ) {
        auto last = end;

        while (begin != end) {
            auto mid = begin + (end - begin) / 2;
            auto result = *mid <=> value;

            if (result == 0)
                return mid;

            if (result < 0)
                begin = mid + 1;
            else
                end = mid;
        }

        return last;
    }

    template<typename Iter, typename T>
    Iter binary_search (
        Iter begin,
        Iter end,
        const T& value,
        const std::type_identity_t<std::function<int(const T&, const T&)>>& compare
    ) {
        auto last = end;

        while (begin != end) {
            auto mid = begin + (end - begin) / 2;
            auto result = compare(*mid, value);

            if (result == 0)
                return mid;

            if (result < 0)
                begin = mid + 1;
            else
                end = mid;
        }

        return last;
    }
}