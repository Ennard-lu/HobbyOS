#include <stl/attributes.hpp>
#include <stl/types.hpp>
#include <stl/misc.hpp>
#include <runtime/sbi_binding.hpp>
#include <runtime/sbi_print.hpp>
#include <init/fdt/parser.hpp>

ASM_LINKAGE char SECTION_BSS_START[];
ASM_LINKAGE char SECTION_BSS_END[];

namespace early {

void print_tabs(int cnt) {
    for (int i = 0; i < cnt; i++) {
        sbi::debug_console_print("\t");
    }
}

void parse_each_nodes(fdt_parser parser) {
    print_tabs(parser.current.current_depth);
    sbi::debug_console_print("Node: {}\n", parser.name());

    for (auto prop : parser.properties()) {
        print_tabs(parser.current.current_depth + 1);
        sbi::debug_console_print("{}: {}\n", prop.proprty, prop.value);
    }

    sbi::debug_console_print("end of prop\n");

    for (auto node : parser.subnodes()) {
        parse_each_nodes(node);
    }
}

ASM_LINKAGE init_code void start_kernel(stl::u64 hartid, stl::ptr_t dtb) {
    sbi::debug_console_print(" HobbyOS is booting ...\n");
    sbi::debug_console_print(" Hardid: {} is booting with dtb [{x}].\n", hartid, dtb);
    auto pfdt = reinterpret_cast<fdt_header_t*>(dtb);

    sbi::debug_console_print(" SECTION_BSS_START: {x}\n", (stl::u64)&SECTION_BSS_START);
    sbi::debug_console_print(" SECTION_BSS_END: {x}\n", (stl::u64)&SECTION_BSS_END);

    sbi::debug_console_print(" dtb info:\n");
    sbi::debug_console_print(" \traw magic number: {x}\n", pfdt->magic);
    sbi::debug_console_print(" \tmagic number: {x}\n", stl::revert_endian(pfdt->magic));
    sbi::debug_console_print(" \ttotal size: {x}\n", stl::revert_endian(pfdt->totalsize));
    sbi::debug_console_print(" \toff_dt_struct size: {x}\n", stl::revert_endian(pfdt->off_dt_struct));
    sbi::debug_console_print(" \tfirst token: {x}\n", stl::revert_endian(*(fdt32_t*)(dtb + stl::revert_endian(pfdt->off_dt_struct))));

    sbi::debug_console_print(" \tversion : {}\n", stl::revert_endian(pfdt->version));

    sbi::debug_console_print("-----------------------------------\n");
    fdt_parser parser = fdt_parser::create(pfdt);
    parse_each_nodes(*parser.subnodes().begin());

    for (;;);
}

} // namespace ker

ASM_LINKAGE void abort() { }