#include <kernel/record/panic.hpp>

namespace ker {

ASM_LINKAGE stl::atomic_u64 current_panic_trackler;

} // namespace ker