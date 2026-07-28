#pragma once

#include <stl/attributes.hpp>
#include <stl/types.hpp>

namespace stl {

SUGGEST_INLINE constexpr static u64 size(const char* str) {
    u64 i{};
    while (*str++ != '\0') i++;
    return i;
}

SUGGEST_INLINE constexpr static u64 is_number(char c) {
    return c >= '0' && c <= '9';
}

}