#pragma once

#include <stl/types.hpp>
#include <stl/attributes.hpp>

namespace stl {

template <typename PrintSource>
struct output_source {
    char buffer[PrintSource::preferred_buffer_size];
    PrintSource& print_source;
    u64 size{};

    SUGGEST_INLINE void flush() {
        print_source.flush({&buffer[0], size});
        size = 0;
    }
    SUGGEST_INLINE void put_char(char c) {
        buffer[size++] = c;
        if (size == PrintSource::preferred_buffer_size) {
            flush();
        }
    }
};

};