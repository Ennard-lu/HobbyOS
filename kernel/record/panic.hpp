#pragma once

#include <stl/attributes.hpp>

namespace ker {

using pfun_panic_trackler_t = void(*)(const char *); 

ASM_LINKAGE stl::atomic_u64 current_panic_trackler;

void panic(const char* msg) {
    auto pfun = reinterpret_cast<pfun_panic_trackler_t>(current_panic_trackler.load());
    if (pfun != nullptr) [[likely]] {
        pfun(msg);
    } else {
        for(;;) ;
    }
}

} // namespace ker