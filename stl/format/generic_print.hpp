#pragma once

#include <type_traits>

#include <stl/format/formatter.hpp>
#include <stl/format/print_source.hpp>
#include <stl/format/compile_time_format.hpp>
#include <stl/format/output_source.hpp>

namespace stl {

namespace detail {

template <typename PrintSource, typename ...Args>
void unsafe_generic_print(PrintSource source, string_view format,typename formatter<Args>::reference_t ...args) {
    output_source<PrintSource> output = {.print_source = source, .size = 0};
    const char* last;
    u32 i = 0;
    bool in_brace = false;
    auto do_format = [&]<typename T>(typename formatter<T>::reference_t val) {
        for (; i < format.size; i++) {
            if (format.str[i] == '{') {
                last = &format.str[i];
                in_brace = true;
            } else if (format.str[i] == '}') {
                formatter<T>::make_format(val, {last + 1, static_cast<u64>(&format.str[i] - last - 1)}, output);
                i++;
                in_brace = false;
                return;
            } else if (!in_brace) {
                output.put_char(format.str[i]);
            }
        }
    };
    (... , do_format.template operator()<Args>(args));
    do_format.template operator()<int>(0);
    output.flush();
}

} // namespace stl::detail

template <typename PrintSource, typename ...Args>
SUGGEST_INLINE void generic_print(PrintSource source, detail::compile_time_format<Args...> format, const Args& ...args) {
    detail::unsafe_generic_print<PrintSource, std::decay_t<Args>...>(source, format.format, args...);
}

} // namespace stl