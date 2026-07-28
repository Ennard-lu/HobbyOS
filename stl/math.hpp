#pragma once

#include <stl/attributes.hpp>
#include <stl/types.hpp>

namespace stl {

template <typename T>
struct bits_of { };

template <>
struct bits_of<u8> {
    constexpr inline static u64 value = 8;
};

template <>
struct bits_of<u16> {
    constexpr inline static u64 value = 16;
};

template <>
struct bits_of<u32> {
    constexpr inline static u64 value = 32;
};

template <>
struct bits_of<u64> {
    constexpr inline static u64 value = 64;
};

template <typename T>
inline constexpr static u64 bits_of_v = bits_of<T>::value;

template <typename T>
SUGGEST_INLINE constexpr static T abs(T val) {
    if (val < 0) return -val;
    else return val;
}

template <typename T>
SUGGEST_INLINE constexpr static T min(T val1, T val2) {
    if (val1 < val2) return val1;
    else return val2;
}

template <typename T>
SUGGEST_INLINE constexpr static T max(T val1, T val2) {
    if (val1 > val2) return val1;
    else return val2;
}

template <typename T>
SUGGEST_INLINE constexpr static T high(T val) {
    constexpr auto bit_mask = ((1ull << (bits_of_v<T> / 2)) - 1) << (bits_of_v<T> / 2);
    return val & bit_mask;
}

template <typename T>
SUGGEST_INLINE constexpr static T low(T val) {
    constexpr auto bit_mask = ((1ull << (bits_of_v<T> / 2)) - 1);
    return val & bit_mask;
}

} // namespace stl