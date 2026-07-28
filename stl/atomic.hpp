#pragma once

#include <type_traits>

#include <arch/asm/atomic_ops.hpp>
#include <stl/attributes.hpp>

namespace stl {

using Sematic = arch::atm::Sematic;

template <typename Type>
struct atomic {

    using T = std::decay_t<Type>;
    static_assert(std::is_same_v<T, u64> || std::is_same_v<T, u32> ||
                  std::is_same_v<T, i64> || std::is_same_v<T, i32>);

    T variable;

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE T load() const {
        return arch::atm::load<sem>(variable);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void store(T val) const {
        arch::atm::store<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE T exchange(T val) const {
        return arch::atm::exchange<sem>(variable, val);
    }

    template <Sematic success_sem = Sematic::RELAXED, Sematic failure_sem = Sematic::RELAXED>
    SUGGEST_INLINE bool compare_exchange(T& expected, T desired) const {
        return arch::atm::exchange<success_sem, failure_sem>(variable, expected, desired);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_add(T val) const {
        return arch::atm::fetch_add<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_sub(T val) const {
        return arch::atm::fetch_sub<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_and(T val) const {
        return arch::atm::fetch_and<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_or(T val) const {
        return arch::atm::fetch_or<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_xor(T val) const {
        return arch::atm::fetch_xor<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_nand(T val) const {
        return arch::atm::fetch_nand<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_min(T val) const {
        return arch::atm::fetch_min<sem>(variable, val);
    }

    template <Sematic sem = Sematic::RELAXED>
    SUGGEST_INLINE void fetch_max(T val) const {
        return arch::atm::fetch_max<sem>(variable, val);
    }
};

using atomic_u64 = atomic<u64>;
using atomic_u32 = atomic<u32>;
using atomic_i64 = atomic<i64>;
using atomic_i32 = atomic<i32>;

};