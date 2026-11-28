//
//  slu/enum.hpp
//  supplemental-language-utilities
//

#pragma once

#include "magic_enum/magic_enum.hpp"
#include "slu/concepts.hpp"
#include <type_traits>

namespace slu {

using namespace magic_enum;

template <class SizeType, class ValueType>
class [[gnu::packed]] sized_enum {
    static_assert(std::is_enum_v<ValueType>, "ValueType must be an enum type");
    static_assert(std::is_integral_v<SizeType>, "SizeType must be an integral type");

    SizeType m_underlying_value;

public:
    constexpr sized_enum()
        : m_underlying_value(0) {}

    constexpr sized_enum(
        ValueType value
    )
        : m_underlying_value(static_cast<SizeType>(value)) {}

    constexpr sized_enum(
        const sized_enum& other
    )
        : m_underlying_value(other.m_underlying_value) {}

    template <class OtherSizeType>
    constexpr sized_enum(
        const sized_enum<OtherSizeType, ValueType>& other
    )
        : m_underlying_value(static_cast<SizeType>(other)) {}

    constexpr operator ValueType() const { return static_cast<ValueType>(m_underlying_value); }

    constexpr sized_enum& operator=(
        ValueType value
    ) {
        m_underlying_value = static_cast<SizeType>(value);
        return *this;
    }

    template <class OtherSizeType>
    constexpr sized_enum& operator=(
        const sized_enum<OtherSizeType, ValueType>& other
    ) {
        m_underlying_value = static_cast<SizeType>(other);
        return *this;
    }

    constexpr bool operator==(
        ValueType value
    ) const {
        return static_cast<ValueType>(m_underlying_value) == value;
    }

    template <class OtherSizeType>
    constexpr bool operator==(
        const sized_enum<OtherSizeType, ValueType>& other
    ) const {
        return m_underlying_value == static_cast<SizeType>(other);
    }

    constexpr bool operator<(
        ValueType value
    ) const {
        return static_cast<ValueType>(m_underlying_value) < value;
    }

    template <class OtherSizeType>
    constexpr bool operator<(
        const sized_enum<OtherSizeType, ValueType>& other
    ) const {
        return m_underlying_value < static_cast<SizeType>(other);
    }

    constexpr bool operator<=(
        ValueType value
    ) const {
        return static_cast<ValueType>(m_underlying_value) <= value;
    }

    template <class OtherSizeType>
    constexpr bool operator<=(
        const sized_enum<OtherSizeType, ValueType>& other
    ) const {
        return m_underlying_value <= static_cast<SizeType>(other);
    }

    constexpr bool operator!() const { return m_underlying_value == 0; }

    template <class T>
        requires(slu::concepts::integral<T> || slu::concepts::enumerator<T>)
    explicit constexpr operator T() const {
        return static_cast<T>(m_underlying_value);
    }
};

} // namespace slu

namespace std {
template <class SizeType, class ValueType>
struct underlying_type<slu::sized_enum<SizeType, ValueType>> {
    using type = SizeType;
};
} // namespace std
