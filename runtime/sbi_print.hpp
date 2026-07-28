#pragma once

#include <runtime/sbi_binding.hpp>
#include <stl/format/print_source.hpp>
#include <stl/format/generic_print.hpp>
#include <stl/format/compile_time_format.hpp>
#include <stl/cast.hpp>
#include <stl/math.hpp>

namespace stl {

namespace sbi::detail {
struct sbi_print_source { };
} // namespace stl::sbi::detail

template <>
struct print_source<sbi::detail::sbi_print_source> {
    constexpr inline static u32 preferred_buffer_size = 64;
    void flush(string_view str) {
        ptr_t address = stl::bit_cast<ptr_t>(str.str);
        ::sbi::console_write(str.size, low(address),high(address));
    }
};

namespace sbi::detail {
constexpr inline static print_source<sbi_print_source> sbi_print_source_;
}

};

namespace sbi {

template <typename ...Args>
SUGGEST_INLINE void debug_console_print(stl::detail::compile_time_format<std::type_identity_t<Args>...> format, const Args& ...args) {
    stl::detail::unsafe_generic_print<stl::print_source<stl::sbi::detail::sbi_print_source>, typename stl::formatter<Args>::reference_t...>(stl::sbi::detail::sbi_print_source_, format.format, args...);
}

} // namespace_sbi