#pragma once

#include <stl/types.hpp>
#include <stl/string.hpp>

namespace stl {

struct string_view {
    const char* str;
    u64 size;

    constexpr string_view(const char* s) {
        str  = s;
        size = ::stl::size(s);
    }

    constexpr string_view(const char* s, u64 size) {
        str = s;
        this->size = size;
    }
};

} // namespace stl