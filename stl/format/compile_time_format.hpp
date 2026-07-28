#pragma once

#include <stl/format/formatter.hpp>
#include <stl/misc.hpp>

namespace stl::detail {

consteval inline bool check_braces(string_view format) {
    bool in_brace = false;

    for (u32 i = 0; i < format.size; i++) {
        if (format.str[i] == '{') {
            if (in_brace) return false;
            else in_brace = true;
        } else if (format.str[i] == '}') {
            if (in_brace) in_brace = false;
            else return false;
        }
    }
    return !in_brace;
}

consteval inline u64 get_brace_count(string_view format) {
    u64 count = 0;
    for (u32 i = 0; i < format.size; i++) {
        if (*format.str++ == '{') count++;
    }
    return count;
}

template <typename ...Args>
consteval inline bool for_each_check(string_view format) {
    auto checker = [format]<typename T> (u64 count){
        const char* last = &format.str[0];
        for (u32 i = 0; i < format.size; i++) {
            if (format.str[i] == '{') {
                if (count == 0)
                    last = &format.str[i];
            } else if (format.str[i] == '}') {
                if (count > 0) 
                    count--;
                else if (count == 0) {
                    string_view sv = {last + 1, static_cast<u64>(&format.str[i] - last - 1)};
                    return formatter<T>::valid(sv);
                }
            }
        }
        return false;
    };

    u64 count{};
    return ((... && checker.template operator()<Args>(count++)));
}

template <typename ...Args>
consteval inline bool check_format_string(string_view format) {
    if (!check_braces(format)) return false;
    if (get_brace_count(format) != sizeof...(Args)) return false;
    if (!for_each_check<Args...>(format)) return false;
    return true;
};

[[noreturn]] inline void fail_to_parse_format_string() {
    compilation_abort();
}

template <typename ...Args>
struct compile_time_format {
    string_view format;
    consteval compile_time_format(const char* str) : format(str) {
        if (!check_format_string<Args...>(str)) {
            fail_to_parse_format_string();
        }
    }
};

};