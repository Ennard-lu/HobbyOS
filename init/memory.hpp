#pragma once

#include <stl/attributes.hpp>
#include <stl/types.hpp>

namespace early {

using physical_memory_t = stl::ptr_t;
using virtual_memory_t  = void*;

namespace mem {

enum Protect : stl::u64 {
    READ, WRITE, EXECUTE
};

struct resources {
    virtual_memory_t    next;
    stl::u64            size;
};

init_code void  resources_init();
init_code ptr_t map(virtual_memory_t, physical_memory_t, stl::u64 size, );

} // namespace mem 

} // namespace early