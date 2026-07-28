#pragma once

#include <stl/types.hpp>
#include <stl/string_view.hpp>

namespace stl {

template <typename T>
struct print_source {
    constexpr static u32 preferred_buffer_size = 64;
    void flush(string_view str) { }
};

};