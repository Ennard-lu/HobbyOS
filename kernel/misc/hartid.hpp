#pragma once

#include <stl/types.hpp>

namespace ker {

using hartid_t = stl::u64;
inline constexpr static hartid_t INVALID_HARTID = -1;

namespace this_hart {

namespace detail {
register hartid_t hartid asm("tp"); 
} // namespace ker::this_hart::detail


inline hartid_t id() {
    return detail::hartid;
}

}; // namespace ker::this_hart

} // namespace ker