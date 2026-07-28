#pragma once

#include <init/fdt/structs.hpp>
#include <init/fdt/iterator.hpp>

namespace early {

struct fdt_properties;
struct fdt_subnodes;

struct fdt_parser {
    fdt_header_t*   header;
    fdt_iterator    current;

    fdt_properties property_current(stl::string_view property) const;

    fdt_subnodes    subnodes() const;
    fdt_properties  properties() const;
    stl::string_view name() const;

    fdt_parser      find_subnode(stl::string_view name) const;
    static fdt_parser      create(fdt_header_t* header) {
        return {header, fdt_iterator{reinterpret_cast<fdt32_t*>(header), 0}};
    }
};

struct fdt_subnode_iterator_guard_t { };
struct fdt_property_iterator_guard_t { };

struct fdt_subnode_iterator {
    fdt_header_t*   header;
    fdt_iterator  current;

    fdt_parser operator*() const;
    fdt_subnode_iterator operator++();
    bool operator!=(fdt_subnode_iterator_guard_t) const;
};

struct fdt_property_iterator {
    fdt_header_t*   header;
    fdt_iterator  current;

    fdt_property_entry_t operator*() const;
    fdt_property_iterator operator++();
    bool operator!=(fdt_property_iterator_guard_t) const;
};

struct fdt_properties {
    fdt_header_t*   header;
    fdt_iterator  current;

    fdt_property_iterator begin() const;
    fdt_property_iterator_guard_t end() const;
};

struct fdt_subnodes {
    fdt_header_t*   header;
    fdt_iterator  current;

    fdt_subnode_iterator begin() const;
    fdt_subnode_iterator_guard_t end()   const;
};

} // namespace early