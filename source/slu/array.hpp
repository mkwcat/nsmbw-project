//
//  slu/array.hpp
//  supplemental-language-utilities
//

#pragma once

#include "slu/base_types.hpp"
#include "slu/concepts.hpp"
#include <type_traits>
#include <utility>

namespace slu {

template <class T, std::size_t N, class S = std::size_t>
class array {
public:
    // Nested Types
    // ^^^^^^

    class ref;

public:
    // Type Aliases
    // ^^^^^^

    using value_type      = T;
    using size_type       = S;
    using difference_type = ptrdiff_type;
    using reference       = T&;
    using const_reference = const T&;
    using pointer         = T*;
    using const_pointer   = const T*;

public:
    // Instance Variables
    // ^^^^^^

    value_type m_data[N];

public:
    // Instance Methods
    // ^^^^^^

    constexpr reference at(
        size_type index
    ) noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr const_reference at(
        size_type index
    ) const noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr reference operator[](
        size_type index
    ) noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr const_reference operator[](
        size_type index
    ) const noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr pointer data() noexcept { return m_data; }

    constexpr const_pointer data() const noexcept { return m_data; }

    constexpr pointer begin() noexcept { return m_data; }

    constexpr const_pointer begin() const noexcept { return m_data; }

    constexpr pointer end() noexcept { return m_data + N; }

    constexpr const_pointer end() const noexcept { return m_data + N; }

    constexpr size_type index(
        const_pointer ptr
    ) const noexcept {
        return static_cast<size_type>(ptr - m_data);
    }

    constexpr size_type index(
        const_reference ref
    ) const noexcept {
        return static_cast<size_type>(&ref - m_data);
    }

    constexpr ref operator&() noexcept { return ref{m_data}; }

public:
    // Static Methods
    // ^^^^^^

    constexpr static size_type size() noexcept { return static_cast<size_type>(N); }

    constexpr static array of(
        const value_type& value
    ) noexcept {
        array array = {};
        for (std::size_t i = 0; i < N; i++) {
            array.m_data[i] = value;
        }
        return array;
    }
};

template <class T, std::size_t N, class S>
class array<T, N, S>::ref {
    friend class array<T, N, S>;

public:
    // Type Aliases
    // ^^^^^^

    using value_type      = T;
    using size_type       = S;
    using difference_type = ptrdiff_type;
    using reference       = T&;
    using const_reference = const T&;
    using pointer         = T*;
    using const_pointer   = const T*;

private:
    // Instance Variables
    // ^^^^^^

    pointer m_data;

public:
    // Structors
    // ^^^^^^

    constexpr ref(
        pointer data
    ) noexcept
        : m_data(data) {}

    constexpr ref(const ref&) noexcept = default;

public:
    // Instance Methods
    // ^^^^^^

    constexpr reference at(
        size_type index
    ) noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr const_reference at(
        size_type index
    ) const noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr reference operator[](
        size_type index
    ) noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr const_reference operator[](
        size_type index
    ) const noexcept {
        return m_data[static_cast<std::size_t>(index)];
    }

    constexpr ref& operator=(const ref& other) noexcept = default;

    constexpr ref& operator*() noexcept { return *this; }

    constexpr pointer data() noexcept { return m_data; }

    constexpr const_pointer data() const noexcept { return m_data; }

    constexpr pointer begin() noexcept { return m_data; }

    constexpr const_pointer begin() const noexcept { return m_data; }

    constexpr pointer end() noexcept { return m_data + N; }

    constexpr const_pointer end() const noexcept { return m_data + N; }

    constexpr size_type index(
        const_pointer ptr
    ) const noexcept {
        return static_cast<size_type>(ptr - m_data);
    }

    constexpr size_type index(
        const_reference ref
    ) const noexcept {
        return static_cast<size_type>(&ref - m_data);
    }

public:
    // Static Methods
    // ^^^^^^

    constexpr static size_type size() noexcept { return static_cast<size_type>(N); }
};

template <class T, concepts::enumerator S>
using enum_array = array<T, static_cast<std::size_t>(S::COUNT), S>;

namespace detail {
template <class T, class U, std::size_t N, std::size_t... I>
constexpr array<std::remove_cv_t<T>, N> to_array(
    U (&a)[N], std::index_sequence<I...>
) {
    return {{a[I]...}};
}

template <class T, class U, size_t N, size_t... I>
constexpr array<std::remove_cv_t<T>, N> to_array(
    U (&&a)[N], std::index_sequence<I...>
) {
    return {{std::move(a[I])...}};
}
} // namespace detail

template <class T, size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(
    T (&a)[N]
) {
    if constexpr (std::is_trivially_default_constructible_v<T>) {
        array<std::remove_cv_t<T>, N> ret;
        for (size_t i = 0; i < N; i++) {
            ret[i] = a[i];
        }
        return ret;
    } else {
        return detail::to_array<T, N>(a, std::make_index_sequence<N>{});
    }
}

template <class T, size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(
    T (&&a)[N]
) {
    if constexpr (std::is_trivially_default_constructible_v<T>) {
        array<std::remove_cv_t<T>, N> ret;
        for (size_t i = 0; i < N; i++) {
            ret[i] = move(a[i]);
        }
        return ret;
    } else {
        return detail::to_array<T, N>(move(a), std::make_index_sequence<N>{});
    }
}

template <class T, class U, size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(
    U (&a)[N]
) {
    if constexpr (std::is_trivially_default_constructible_v<T>) {
        array<std::remove_cv_t<T>, N> ret;
        for (size_t i = 0; i < N; i++) {
            ret[i] = a[i];
        }
        return ret;
    } else {
        return detail::to_array<T, N>(a, std::make_index_sequence<N>{});
    }
}

template <class T, class U, size_t N>
constexpr array<std::remove_cv_t<T>, N> to_array(
    U (&&a)[N]
) {
    if constexpr (std::is_trivially_default_constructible_v<T>) {
        array<std::remove_cv_t<T>, N> ret;
        for (size_t i = 0; i < N; i++) {
            ret[i] = move(a[i]);
        }
        return ret;
    } else {
        return detail::to_array<T, N>(move(a), std::make_index_sequence<N>{});
    }
}

template <class T, std::size_t N>
constexpr bool valid_index(
    std::size_t n, const T (&a)[N]
) {
    return n < N;
}

} // namespace slu
