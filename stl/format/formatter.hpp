#pragma once

#include <type_traits>
#include <numeric>

#include <stl/types.hpp>
#include <stl/attributes.hpp>
#include <stl/string_view.hpp>
#include <stl/misc.hpp>

namespace stl {

template <typename T>
struct formatter {
    using refernce_t = T;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        return true;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(T, string_view format_string, OutputSource& output) {
        output.put_char('<');
        output.put_char('?');
        output.put_char('>');
    }
};

template <typename T>
requires (std::is_unsigned_v<T>)
struct formatter<T> {
    using reference_t = T;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        if (format_string.size == 0) return true;
        if (format_string.str[0] == 'x' || format_string.str[0] == 'd' || format_string.str[0] == 'b') return true;\
        return false;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(T val, string_view format_string, OutputSource& output) {
        char tmp[32];
        u64 i = 0;

        if (format_string.size == 0 || format_string.str[0] == 'd') {
            if (val == 0) {
                output.put_char('0');
                return;
            }
            for (;;) {
                tmp[i++] = val % 10;
                val /= 10;
                if (val == 0) break;
            }
            while (i--) {
                output.put_char(tmp[i] + '0');
            }
            return;
        }
        if (format_string.str[0] == 'x') {
            output.put_char('0');
            output.put_char('x');
            if (val == 0) {
                output.put_char('0');
                return;
            }
            for (;;) {
                tmp[i++] = val % 16;
                val /= 16;
                if (val == 0) break;
            }
            while (i--) {
                if (tmp[i] < 10) 
                    output.put_char(tmp[i] + '0');
                else
                    output.put_char(tmp[i] - 10 + 'A');
            }
            return;
        }
        if (format_string.str[0] == 'b') {
            output.put_char('0');
            output.put_char('b');
            if (val == 0) {
                output.put_char('0');
                return;
            }
            
            bool found = false;
            for (u64 bit = 1ull << 63; bit > 0; bit >>= 1) {
                if (val & bit) {
                    found = true;
                    output.put_char('1');
                } else if (found){
                    output.put_char('0');
                }
            }
        }
    }
};


template <typename T>
requires (std::is_signed_v<T>)
struct formatter<T> {
    using reference_t = T;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        if (format_string.size == 0) return true;
        if (format_string.str[0] == 'x' || format_string.str[0] == 'd' || format_string.str[0] == 'b') return true;
        return false;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(T val, string_view format_string, OutputSource& output) {
        if (val < 0) {
            output.put_char('-');
            val = -val;
        }
        formatter<std::make_unsigned_t<T>>::make_format(val, format_string, output);
    }    
};

template <>
struct formatter<const char*> {
    using reference_t = const char*;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        if (format_string.size == 0) return true;
        return false;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(const char* val, string_view format_string, OutputSource& output) {
        for (u64 i = 0; val[i] != '\0'; i++) {
            output.put_char(val[i]);
        }
    }      
};

template <u64 N>
struct formatter<char[N]> {
    using reference_t = const char*;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        if (format_string.size == 0) return true;
        return false;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(const char* val, string_view format_string, OutputSource& output) {
        for (u64 i = 0; val[i] != '\0'; i++) {
            output.put_char(val[i]);
        }
    }      
};

template <>
struct formatter<string_view> {
    using reference_t = string_view;
    SUGGEST_INLINE constexpr static bool valid(string_view format_string) {
        if (format_string.size == 0) return true;
        return false;
    }

    template <typename OutputSource>
    SUGGEST_INLINE static void make_format(string_view val, string_view format_string, OutputSource& output) {
        for (u64 i = 0; i < val.size; i++) {
            output.put_char(val.str[i]);
        }
    } 
};

} // namespace stl