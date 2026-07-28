#pragma once

#include <concepts>

#include <stl/attributes.hpp>
#include <arch/config.hpp>

namespace arch::atm {

enum Sematic {
    RELAXED   = __ATOMIC_RELAXED,
    ACQUIRED = __ATOMIC_ACQUIRE,
    RELEASE   = __ATOMIC_RELEASE,
    ACQ_REL   = __ATOMIC_ACQ_REL, 
};

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto load(std::integral auto& variable) {
    return __atomic_load_n(&variable, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE void store(std::integral auto& variable, std::integral auto value) {
    __atomic_store_n(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto exchange(std::integral auto& variable, std::integral auto value) {
    return __atomic_exchange_n(&variable, value, sem);
}

template <Sematic success_sem = RELAXED, Sematic failure_sem = RELAXED>
SUGGEST_INLINE bool compare_exchange(std::integral auto& variable, std::integral auto& expected, std::integral auto desired) {
    return __atomic_compare_exchange_n(&variable, &expected, desired, success_sem, failure_sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_add(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_add(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_sub(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_sub(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_and(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_and(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_or(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_or(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_xor(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_xor(&variable, value, sem);
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_nand(std::integral auto& variable, std::integral auto value) {
    return __atomic_fetch_nand(&variable, value, sem);
}

#define DETAIL_ATOMIC_TEMPLATE(op, size, sem)           \
    asm volatile(                                       \
        "amo" op size sem" %[ret], (%[var]), %[val]" \
        : [ret] "=r"(ret)                               \
        : [var] "r"(&variable), [val] "r"(value)        \
        : "memory"                                      \
    )

#define DETAIL_ATOMIC_SEM_SELECTION(op, size)       \
    if constexpr (sem == RELAXED) {                 \
        DETAIL_ATOMIC_TEMPLATE(op, size, "");       \
    } else if constexpr (sem == ACQUIRED) {        \
        DETAIL_ATOMIC_TEMPLATE(op, size, ".aq");    \
    } else if constexpr (sem == RELEASE) {          \
        DETAIL_ATOMIC_TEMPLATE(op, size, ".rl");    \
    } else if constexpr (sem == ACQ_REL) {          \
        DETAIL_ATOMIC_TEMPLATE(op, size, ".aqrl");  \
    }

namespace detail {

template <Sematic sem = RELAXED>
u64 impl_fetch_min(u64& variable, u64 value) {
    u64 ret;
    DETAIL_ATOMIC_SEM_SELECTION("minu", ".d");
    return ret;
}

template <Sematic sem = RELAXED>
u32 impl_fetch_min(u32& variable, u32 value) {
    u32 ret;
    DETAIL_ATOMIC_SEM_SELECTION("minu", ".w");
    return ret;
}

template <Sematic sem = RELAXED>
i64 impl_fetch_min(i64& variable, i64 value) {
    i64 ret;
    DETAIL_ATOMIC_SEM_SELECTION("min", ".d");
    return ret;
}

template <Sematic sem = RELAXED>
i32 impl_fetch_min(i32& variable, i32 value) {
    i32 ret;
    DETAIL_ATOMIC_SEM_SELECTION("min", ".w");
    return ret;
}

template <Sematic sem = RELAXED>
u64 impl_fetch_max(u64& variable, u64 value) {
    u64 ret;
    DETAIL_ATOMIC_SEM_SELECTION("maxu", ".d");
    return ret;
}

template <Sematic sem = RELAXED>
u32 impl_fetch_max(u32& variable, u32 value) {
    u32 ret;
    DETAIL_ATOMIC_SEM_SELECTION("maxu", ".w");
    return ret;
}

template <Sematic sem = RELAXED>
i64 impl_fetch_max(i64& variable, i64 value) {
    i64 ret;
    DETAIL_ATOMIC_SEM_SELECTION("max", ".d");
    return ret;
}

template <Sematic sem = RELAXED>
i32 impl_fetch_max(i32& variable, i32 value) {
    i32 ret;
    DETAIL_ATOMIC_SEM_SELECTION("max", ".w");
    return ret;
}

}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_min(std::integral auto& variable, std::integral auto value) {
    using T = std::decay_t<decltype(variable)>;
    using U = std::decay_t<decltype(value)>;

    static_assert(sizeof(T) == 4 || sizeof(T) == 8, "Atomic operations only support word or double word!");
    static_assert(std::is_signed_v<T> == std::is_signed_v<U>);

    return detail::impl_fetch_min<sem>(variable, static_cast<T>(value));
}

template <Sematic sem = RELAXED>
SUGGEST_INLINE auto fetch_max(std::integral auto& variable, std::integral auto value) {
    using T = std::decay_t<decltype(variable)>;
    using U = std::decay_t<decltype(value)>;

    static_assert(sizeof(T) == 4 || sizeof(T) == 8, "Atomic operations only support word or double word!");
    static_assert(std::is_signed_v<T> == std::is_signed_v<U>);

    return detail::impl_fetch_max<sem>(variable, static_cast<T>(value));
}

} // namespace arch::atm