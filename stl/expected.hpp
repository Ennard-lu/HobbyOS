#pragma once

#include <type_traits>

namespace stl {

template <typename Info>
struct generic_expected {
    Info::common_t val;

    using value_t = Info::value_t;
    using error_t = Info::error_t;
    using common_t = Info::common_t;

    static generic_expected from_value(Info::value_t value) {
        return {.val = Info::value_to_common(value)};
    }

    static generic_expected from_error(Info::error_t error) {
        return {.val = Info::error_to_common(error)};
    }

    bool has_value() const {
        return Info::is_value(val);
    }

    operator bool() const {
        return has_value();
    }

    value_t value() const {
        return Info::common_to_value(val);
    }

    error_t error() const {
        return Info::common_to_error(val);
    }

    value_t value_or(value_t v) const {
        if (has_value) return value();
        return v;
    }
};

template <typename Enum>
requires (std::is_signed_v<std::underlying_type_t<Enum>>)
struct generic_info {
    using value_t = std::underlying_type_t<Enum>;
    using common_t = value_t;
    using error_t = Enum;

    static value_t common_to_value(common_t val) {
        return val;
    }

    static error_t common_to_error(common_t val) {
        return static_cast<error_t>(-val);
    }

    static common_t value_to_common(value_t val) {
        return val;
    }

    static common_t error_to_common(error_t val) {
        return -static_cast<common_t>(val);
    }

    static bool is_value(common_t val) {
        return val >= 0;
    }
};

template <typename Enum>
using expected = generic_expected<generic_info<Enum>>;

};