#include <stl/misc.hpp>
#include <stl/string.hpp>
#include <init/fdt/iterator.hpp>
#include <runtime/sbi_print.hpp>

namespace early {

fdt_iterator fdt_iterator::next_token()         const {
    switch(stl::revert_endian(*current_position)) {

    case FDT_NODE_BEGIN: {
        const char* str = (const char*)(current_position + 1);
        auto len = stl::round_up_to(stl::size(str) + 1, sizeof(fdt32_t));
        return {(fdt32_t*) ((stl::u64)current_position + sizeof(fdt32_t) + len), current_depth + 1};
    }

    case FDT_END_NODE:
        return {current_position + 1, current_depth - 1};

    case FDT_PROP:{
        auto size = stl::revert_endian(*(current_position + 1));
        auto ptr = reinterpret_cast<stl::u64>(current_position + 3) + stl::round_up_to((stl::u64)size, sizeof(fdt32_t));
        return {reinterpret_cast<fdt32_t*>(ptr), current_depth};
    }

    case FDT_NOP:
        return {current_position + 1, current_depth};

    case FDT_HEADER:
        return {(fdt32_t*)((stl::ptr_t)current_position + stl::revert_endian(((fdt_header_t*)(current_position))->off_dt_struct)), 0};

    default:
        sbi::debug_console_print("[ERROR] fdt struct is corrupted!\n");
    case FDT_END:
        return {nullptr, -1};
    }
}

} // namespace early