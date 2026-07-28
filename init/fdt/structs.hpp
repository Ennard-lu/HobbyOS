#pragma once

#include <stl/types.hpp>

namespace early {

using fdt32_t = stl::u32;

constexpr static inline fdt32_t FDT_MAGIC_BIG_EDIAN     = 0xd00dfeed;
constexpr static inline fdt32_t FDT_MAGIC_LITTLE_EDIAN  = 0xedfe0dd0;

struct fdt_header_t {
    fdt32_t magic;
    fdt32_t totalsize;
    fdt32_t off_dt_struct;
    fdt32_t off_dt_strings;
    fdt32_t off_mem_rsvmap;
    fdt32_t version;
    fdt32_t last_comp_version;
    
    fdt32_t boot_cpuid_phys;
    fdt32_t size_dt_strings;
    fdt32_t size_dt_struct;
};

struct fdt_property_t {
    fdt32_t size;
    fdt32_t nameoff;
};

enum FdtToken : fdt32_t {
    FDT_NODE_BEGIN = 0x00000001ul,
    FDT_END_NODE = 0x00000002ul,
    FDT_PROP = 0x00000003ul,
    FDT_NOP = 0x00000004ul,
    FDT_END = 0x00000009ul,
    FDT_HEADER = 0xd00dfeedul,
};


} // namespace fdt