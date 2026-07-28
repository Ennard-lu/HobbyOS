#pragma once

#include <type_traits>
#include <new>

#include <stl/attributes.hpp>

namespace stl {

template <typename T>
requires (std::is_trivially_destructible<T>)
struct deferred {
    union {
        T value;
    };

    SUGGEST_INLINE T& constexpr operator->() {
        return &value;
    }
    SUGGEST_INLINE const T& constexpr operator->() const {
        return &value;
    }

    constexpr deferred() = default;

    template <typename ...Args>
    deferred& emplace(Args&& rhs) {
        new(&value) T {T::create(std::forward<Args>(rhs)...)};
        return *this;
    }
}

}