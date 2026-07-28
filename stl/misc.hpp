#pragma once

#include <concepts>
#include <type_traits>
#include <stl/attributes.hpp>
#include <stl/types.hpp>

namespace stl {

[[noreturn]] inline static void compilation_abort() {
    __builtin_abort();
}

// Make GCC happy
template <typename T>
constexpr static inline bool late_false = false;

template <typename T>
requires (std::is_unsigned_v<T> || (std::is_enum_v<T> && std::is_unsigned_v<std::underlying_type_t<T>>))
SUGGEST_INLINE constexpr T revert_endian(T val) {
    T ret {};
    const char* src = reinterpret_cast<char*>(&val);
    char* dst = reinterpret_cast<char*>(&ret);
    for (int i = 0; i < sizeof(T); i++) {
        dst[sizeof(T) - i - 1] = src[i];
    }
    return ret;
}

template <typename T>
requires (std::integral<T> || std::is_enum_v<T>)
SUGGEST_INLINE constexpr T round_up_to(T val, T round) {
    return (val + round - 1) / round * round;
}

template <typename T>
requires (std::is_pointer_v<T>)
SUGGEST_INLINE constexpr T aligns(T val, stl::u64 align) {
    return reinterpret_cast<T>((reinterpret_cast<stl::u64>(val) + align - 1) / align * align);
}

};