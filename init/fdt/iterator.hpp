#pragma once

#include <stl/string.hpp>
#include <stl/string_view.hpp>
#include <stl/attributes.hpp>
#include <init/fdt/structs.hpp>

namespace early {

struct fdt_iterator {
    fdt32_t*    current_position;
    int         current_depth;

    fdt_iterator next_token()         const;
};

struct fdt_property_entry_t {
    stl::string_view proprty;
    stl::string_view value;
};

} //namespace early