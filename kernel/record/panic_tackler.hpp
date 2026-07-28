#pragma once

#include <runtime/sbi_print.hpp>

namespace ker::detail {

[[noreturn]] inline void boot_early_panic(const char* msg) {
    sbi::debug_console_print("[ERROR] {}\n", msg);
    for(;;);
}

} // namespace ker