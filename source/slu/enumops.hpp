//
//  slu/enumops.hpp
//  supplemental-language-utilities
//

#pragma once

#include <type_traits>
#include <utility>

namespace slu {

#define ENUM_ALLOW_BITWISE(X_TYPE) \
    constexpr X_TYPE operator~(X_TYPE a) { \
        return static_cast<X_TYPE>(~std::to_underlying(a)); \
    } \
    constexpr X_TYPE operator&(X_TYPE a, X_TYPE b) { \
        return static_cast<X_TYPE>(std::to_underlying(a) & std::to_underlying(b)); \
    } \
    constexpr X_TYPE operator|(X_TYPE a, X_TYPE b) { \
        return static_cast<X_TYPE>(std::to_underlying(a) | std::to_underlying(b)); \
    } \
    constexpr X_TYPE operator^(X_TYPE a, X_TYPE b) { \
        return static_cast<X_TYPE>(std::to_underlying(a) ^ std::to_underlying(b)); \
    } \
    constexpr X_TYPE& operator&=(X_TYPE& a, X_TYPE b) { \
        return a = a & b; \
    } \
    constexpr X_TYPE& operator|=(X_TYPE& a, X_TYPE b) { \
        return a = a | b; \
    } \
    constexpr X_TYPE& operator^=(X_TYPE& a, X_TYPE b) { \
        return a = a ^ b; \
    } \
    constexpr bool operator!(const X_TYPE& a) { \
        return !std::to_underlying(a); \
    }

#define ENUM_ALLOW_PROMOTION(X_TYPE) \
    constexpr std::underlying_type_t<X_TYPE> operator+(X_TYPE a) { \
        return std::to_underlying(a); \
    }
} // namespace slu
