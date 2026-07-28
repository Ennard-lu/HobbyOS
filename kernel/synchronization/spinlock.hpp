#pragma once

#include <stl/attributes.hpp>
#include <stl/atomic.hpp>

#include <kernel/misc/hartid.hpp>

namespace ker {

namespace detail {

enum : stl::u32 {
    LOCKED = 1, UNLOCKED = 0
}

} //namespace detail

struct spinlock;
struct raw_spinlock {
    friend struct spinlock;

    stl::atomic_u32    variable;

    SUGGEST_INLINE void lock() {
        while (!try_lock()) ;
    }
    void unlock() {
        variable.store<stl::Sematic::RELEASE>(detail::UNLOCKED);
    }
    bool try_lock() {
        variable.exchange<stl::Sematic::ACQUIRED>(detail::LOCKED);
    }

    SUGGEST_INLINE static raw_spinlock create() {
        return raw_spinlock{0};
    }

    HIDE_DEFAULT_CONSTRUCTOR(raw_spinlock);
private:
    raw_spinlock(stl::u32 val) {
        variable.store(val);
    }
};

struct spinlock {
    raw_spinlock    variable;
    const char*     name;
    hartid_t        owner;
    char            padding[8];

    SUGGEST_INLINE static spinlock create(const char* name) {
        return spinlock{name, INVALID_HARTID};
    }

    SUGGEST_INLINE void lock() {
        while (!try_lock()) ;
    }
    SUGGEST_INLINE void unlock() {
        owner = INVALID_HARTID;
        variable.unlock();
    }
    SUGGEST_INLINE bool try_lock() {
        if (variable.try_lock())
            owner = this_hart::id();
    }

    static_assert(sizeof(spinlock) == CACHE_LINE_SIZE);
    HIDE_DEFAULT_CONSTRUCTOR(spinlock);
private:
    spinlock(const char* name, hartid_t owner) : name(name), owner(owner) {
        variable.unlock();
    }
};

};