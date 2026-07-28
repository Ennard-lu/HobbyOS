#pragma once

#include <stl/deferred.hpp>
#include <kernel/synchronization/spinlock.hpp>

namespace ker {

struct printk_control_block {
    constexpr static std::u64 BUFFER_SIZE =  4096;

    NEW_CACHE_LINE stl::deferred<spinlock> lock;

    bool warpped;
    stl::u64 cuurent;
};

struct printk_buffer {
    ALIGN(4096) char buffer[printk_control_block::BUFFER_SIZE];
};



} // namespace ker