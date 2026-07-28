#include <init/fdt/parser.hpp>
#include <stl/misc.hpp>
#include <runtime/sbi_print.hpp>

namespace early {

fdt_properties fdt_parser::property_current(stl::string_view property) const {
    return {};
}

fdt_subnodes    fdt_parser::subnodes() const {
    return {header, current};
}

fdt_properties  fdt_parser::properties() const {
    return {header, current};
}

stl::string_view fdt_parser::name() const {
    if (*current.current_position != stl::revert_endian(FDT_NODE_BEGIN)) {

        sbi::debug_console_print("[ERROR] is not a node. [val = {x}]\n", stl::revert_endian(*current.current_position));
    }
    return {(const char*)(current.current_position + 1)};
}

fdt_parser      fdt_parser::find_subnode(stl::string_view name) const {
    return {};
}

fdt_parser fdt_subnode_iterator::operator*() const {
    return {header, current};
}

fdt_subnode_iterator fdt_subnode_iterator::operator++() {
    auto it = *this;
    do {
        current = current.next_token();
    } while(current.current_depth != it.current.current_depth ||
        (*current.current_position != stl::revert_endian(FDT_NODE_BEGIN) &&
         *current.current_position != stl::revert_endian(FDT_END_NODE)));
    return *this;;
}

bool fdt_subnode_iterator::operator!=(fdt_subnode_iterator_guard_t) const {
    return *current.current_position != stl::revert_endian(FDT_END_NODE);
}

fdt_property_entry_t fdt_property_iterator::operator*() const {
    const char* proprty_str = (const char*)((stl::u64)header + stl::revert_endian(*(current.current_position + 2)) + stl::revert_endian(header->off_dt_strings));
    const char* value_str = (const char*)(current.current_position + 3);
    return {stl::string_view{proprty_str}, stl::string_view{value_str, stl::revert_endian(*(current.current_position + 1))}};
}

fdt_property_iterator fdt_property_iterator::operator++() {
    auto it = *this;
    do {
        current = current.next_token();
    } while(current.current_depth != it.current.current_depth || 
        (*current.current_position != stl::revert_endian(FDT_PROP) &&
         *current.current_position != stl::revert_endian(FDT_END_NODE)));
    return *this;
}

bool fdt_property_iterator::operator!=(fdt_property_iterator_guard_t) const {
    return *current.current_position != stl::revert_endian(FDT_END_NODE);
}

fdt_property_iterator fdt_properties::begin() const {
    fdt_property_iterator it {header, current};
    do {
        it.current = it.current.next_token();
    } while(current.current_depth + 1 != it.current.current_depth ||
        (*it.current.current_position != stl::revert_endian(FDT_PROP) &&
         *it.current.current_position != stl::revert_endian(FDT_END_NODE)));
    return it;
}
fdt_property_iterator_guard_t fdt_properties::end() const {
    return {};
}

fdt_subnode_iterator fdt_subnodes::begin() const {
    fdt_subnode_iterator it {header, current};
    do {
        it.current = it.current.next_token();
    } while(*it.current.current_position != stl::revert_endian(FDT_NODE_BEGIN) && *it.current.current_position != stl::revert_endian(FDT_END_NODE));
    return it;
}
fdt_subnode_iterator_guard_t fdt_subnodes::end()   const {
    return {};
}

} // nmaespace early