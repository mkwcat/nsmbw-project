//
//  slu/to_string.hpp
//  supplemental-language-utilities
//

#pragma once

#include "concepts.hpp"
#include <array>
#include <magic_enum/magic_enum.hpp>
#include <string_view>

namespace slu {

template <concepts::enumerator E>
constexpr std::string_view to_string_view(
    E e
) {
    return magic_enum::enum_name(e);
}

template <concepts::enumerator E>
constexpr const char* to_string(
    E e
) {
    return to_string_view<E>(e).data();
}

namespace detail {
template <concepts::enumerator E>
struct enum_to_string_array {
    static constexpr auto names   = magic_enum::enum_names<E>();
    static constexpr auto c_names = [] {
        std::array<const char*, names.size()> c_names;
        std::transform(
            names.begin(), names.end(), c_names.begin(), [](const std::string_view& view) {
                return view.data();
            }
        );
        return c_names;
    }();
};
} // namespace detail

template <concepts::enumerator E>
consteval const auto& to_string_view_array() {
    return detail::enum_to_string_array<E>::names;
}

template <concepts::enumerator E>
consteval const auto& to_string_array() {
    return detail::enum_to_string_array<E>::c_names;
}

constexpr std::string_view to_string_view(
    bool i
) {
    return i ? "true" : "false";
}

constexpr const char* to_string(
    bool i
) {
    return i ? "true" : "false";
}

} // namespace slu
