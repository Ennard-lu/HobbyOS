#pragma once

#include <stl/misc.hpp>
#include <stl/attributes.hpp>

namespace stl {

template <typename Lock>
struct lock_guard {
    Lock& lock;
    lock_guard(Lock& lock): lock(lock) {
        if constexpr (requires{ lock.lock(); }) {
            lock.lock();
        } else if constexpr (requires { lock->lock(); }) {
            lock->lock();
        } else {
            static_assert(late_false<Lock>);
        }
    }

    ~lock_guard() {
        if constexpr (requires{ lock.unlock(); }) {
            lock.unlock();
        } else if constexpr (requires { lock->unlock(); }) {
            lock->unlock();
        } else {
            static_assert(late_false<Lock>);
        }
    }

    AUX_TYPE(lock_guard);
};

} //namespace stl